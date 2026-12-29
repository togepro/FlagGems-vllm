# Copyright 2026 FlagOS Contributors
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

"""Functional, edge-case, and static-audit tests for Ascend 910C ``cake_ops``."""

from __future__ import annotations

import ast
from pathlib import Path

import pytest
import torch

import flaggems_vllm as gems
from baseline import hc_down_silu as hc_down_silu_wl
from baseline import hc_expand as hc_expand_wl
from baseline import hc_gate_mix as hc_gate_mix_wl
from flaggems_vllm.runtime.backend._ascend import cake_ops
from tests.test_hc_down_silu import (
    assert_inputs_unchanged as hc_down_assert_unchanged,
)
from tests.test_hc_down_silu import (
    assert_result as hc_down_assert_result,
)
from tests.test_hc_down_silu import (
    reference as hc_down_reference,
)
from tests.test_hc_down_silu import (
    snapshot_inputs as hc_down_snapshot,
)
from tests.test_hc_gate_mix import _reference as hc_gate_mix_reference
from tests.test_ple_fusion import _gate_norm_reference

_IS_ASCEND_NPU = (
    gems.vendor_name == "ascend" and gems.runtime.torch_device_fn.is_available()
)
_REQUIRE_NPU = pytest.mark.skipif(
    not _IS_ASCEND_NPU, reason="Requires an Ascend NPU device"
)

_CAKE_OPS_DIR = (
    Path(__file__).resolve().parent.parent
    / "src"
    / "flaggems_vllm"
    / "runtime"
    / "backend"
    / "_ascend"
    / "cake_ops"
)


# ---------------------------------------------------------------------------
# Static Policy Audit (workflow.md section 2.2: NO_TORCH_COMPUTE_FALLBACK)
# ---------------------------------------------------------------------------


def test_no_torch_compute_fallback():
    """Verify production ``cake_ops/*.py`` performs zero torch compute calls."""
    allowed_torch_calls = {"empty", "empty_like", "empty_strided", "zeros", "zeros_like"}
    forbidden_methods = {
        "to",
        "float",
        "half",
        "bfloat16",
        "double",
        "contiguous",
        "clone",
        "copy_",
        "matmul",
        "sum",
        "mean",
        "max",
        "min",
        "sigmoid",
        "silu",
        "rsqrt",
        "sqrt",
    }

    py_files = sorted(_CAKE_OPS_DIR.glob("*.py"))
    assert py_files, f"No Python files found in {_CAKE_OPS_DIR}"

    violations: list[str] = []
    for path in py_files:
        tree = ast.parse(path.read_text(encoding="utf-8"), filename=str(path))
        for node in ast.walk(tree):
            if not isinstance(node, ast.Call):
                continue
            func = node.func
            if isinstance(func, ast.Attribute):
                if isinstance(func.value, ast.Name) and func.value.id == "torch":
                    if func.attr not in allowed_torch_calls:
                        violations.append(f"{path.name}:{node.lineno} torch.{func.attr}()")
                elif func.attr in forbidden_methods:
                    violations.append(f"{path.name}:{node.lineno} .{func.attr}()")
                elif (
                    isinstance(func.value, ast.Attribute)
                    and func.value.attr in ("functional", "aten")
                ):
                    violations.append(
                        f"{path.name}:{node.lineno} {func.value.attr}.{func.attr}()"
                    )
    assert not violations, f"Prohibited torch compute/copy calls found: {violations}"


# ---------------------------------------------------------------------------
# 1. hc_down_silu
# ---------------------------------------------------------------------------


def _check_hc_down_silu(args, *, exact: bool = False):
    x, weight, rank, hc = args
    before = hc_down_snapshot(x, weight)
    expected = hc_down_reference(*args)
    actual = cake_ops.hc_down_silu(*args)
    hc_down_assert_result(actual, expected, *args, exact=exact)
    hc_down_assert_unchanged((x, weight), before)
    return actual


@_REQUIRE_NPU
@pytest.mark.parametrize(
    "binding", hc_down_silu_wl.grid(), ids=lambda b: str(hc_down_silu_wl.key_shape(b))
)
def test_cake_hc_down_silu_grid(binding):
    args, _ = hc_down_silu_wl.build_inputs(binding, torch.bfloat16, gems.device)
    args[1][args[2] + args[3] :].fill_(float("nan"))
    _check_hc_down_silu(args)


@_REQUIRE_NPU
@pytest.mark.parametrize("m", [130, 1024, 2048])
def test_cake_hc_down_silu_prefill_routes(m):
    binding = dict(m=m, k=10240, n=336, rank=320, hc=4, layout="dense")
    args, _ = hc_down_silu_wl.build_inputs(binding, torch.bfloat16, gems.device)
    args[1][args[2] + args[3] :].fill_(float("nan"))
    _check_hc_down_silu(args)


@_REQUIRE_NPU
@pytest.mark.parametrize("m", [1, 4, 5, 49])
@pytest.mark.parametrize(
    "variant",
    ["rounding", "cancel", "partial_rounding", "saturation", "zero", "nonfinite"],
)
def test_cake_hc_down_silu_numerics(m, variant):
    k, rank, hc, n = 2051, 3, 1, 9
    x = torch.zeros((m, k), dtype=torch.bfloat16)
    w = torch.zeros((n, k), dtype=torch.bfloat16)
    if variant == "rounding":
        x[:, :2] = torch.tensor([1, 2**-8])
        w[: rank + hc, :2] = 1
    elif variant == "cancel":
        x[:, [0, 1024, 2048]] = torch.tensor([256, 1, -256], dtype=x.dtype)
        w[: rank + hc, [0, 1024, 2048]] = 1
    elif variant == "partial_rounding":
        x[:, [0, 1536, 256]] = torch.tensor([256, 1, -256], dtype=x.dtype)
        w[: rank + hc, [0, 1536, 256]] = 1
    elif variant == "saturation":
        x[:, 0] = 1
        w[:4, 0] = torch.tensor([100, -100, 1, -80])
    elif variant == "nonfinite":
        x[:, 0] = 1
        w[:4, 0] = torch.tensor(
            [float("inf"), -float("inf"), float("nan"), float("inf")]
        )
    _check_hc_down_silu((x.to(gems.device), w.to(gems.device), rank, hc), exact=True)


@_REQUIRE_NPU
@pytest.mark.parametrize("m", [1, 5, 49])
def test_cake_hc_down_silu_fp32_scaling(m):
    x = torch.zeros((m, 2051), dtype=torch.bfloat16)
    w = torch.zeros((11, 2051), dtype=torch.bfloat16)
    x[:, 0] = 1
    w[:6, 0] = 0.125
    _check_hc_down_silu((x.to(gems.device), w.to(gems.device), 3, 3), exact=True)


@_REQUIRE_NPU
@pytest.mark.parametrize("row_stride", [0, 1, 47])
def test_cake_hc_down_silu_offset_overlap(row_stride):
    k, rank, hc = 33, 7, 3
    gen = torch.Generator().manual_seed(77)
    x = torch.randn((200,), generator=gen).to(torch.bfloat16).to(gems.device)
    w = torch.randn((800,), generator=gen).to(torch.bfloat16).to(gems.device)
    _check_hc_down_silu(
        (
            x.as_strided((4, k), (row_stride, 1), 7),
            w.as_strided((14, k), (row_stride, 1), 5),
            rank,
            hc,
        )
    )


@_REQUIRE_NPU
@pytest.mark.parametrize(
    "kind",
    [
        "rank0",
        "ranknegative",
        "rankbool",
        "rankfloat",
        "hc0",
        "hcnegative",
        "hcbool",
        "hcfloat",
        "n",
        "k",
        "k0",
        "xdim",
        "wdim",
        "xdtype",
        "wdtype",
        "xstride",
        "wstride",
        "device",
    ],
)
def test_cake_hc_down_silu_errors(kind):
    x = torch.empty((2, 16), dtype=torch.bfloat16, device=gems.device)
    w = torch.empty((8, 16), dtype=torch.bfloat16, device=gems.device)
    rank, hc = 4, 3
    if kind.startswith("rank"):
        rank = {"rank0": 0, "ranknegative": -1, "rankbool": True, "rankfloat": 4.0}[
            kind
        ]
    elif kind.startswith("hc"):
        hc = {"hc0": 0, "hcnegative": -1, "hcbool": True, "hcfloat": 3.0}[kind]
    elif kind == "n":
        w = w[:6]
    elif kind == "k":
        w = w[:, :15]
    elif kind == "k0":
        x, w = x[:, :0], w[:, :0]
    elif kind == "xdim":
        x = x.unsqueeze(0)
    elif kind == "wdim":
        w = w.unsqueeze(0)
    elif kind == "xdtype":
        x = x.float()
    elif kind == "wdtype":
        w = w.float()
    elif kind == "xstride":
        x, w = x[:, ::2], w[:, :8]
    elif kind == "wstride":
        x, w = x[:, :8], w[:, ::2]
    elif kind == "device":
        w = w.cpu()
    with pytest.raises((ValueError, TypeError)):
        cake_ops.hc_down_silu(x, w, rank, hc)


def test_cake_hc_down_silu_cpu_unsupported():
    with pytest.raises(NotImplementedError):
        cake_ops.hc_down_silu(
            torch.empty((1, 8), dtype=torch.bfloat16),
            torch.empty((4, 8), dtype=torch.bfloat16),
            1,
            1,
        )


# ---------------------------------------------------------------------------
# 2. ple_gate
# ---------------------------------------------------------------------------


def _ple_gate_fp64_oracle(key, query, value, kw, qw, cw, eps: float = 1e-6):
    t, hc, h = key.shape
    if t == 0:
        return torch.empty_like(key, dtype=torch.float64), torch.empty_like(
            key, dtype=torch.float64
        )
    k = key.detach().cpu().double()
    q = query.detach().cpu().double()
    v = value.detach().cpu().double().unsqueeze(1)
    k_w = kw.detach().cpu().double().view(1, hc, h)
    q_w = qw.detach().cpu().double().view(1, hc, h)
    c_w = cw.detach().cpu().double().view(1, hc, h)

    k_n = k * torch.rsqrt((k * k).mean(dim=-1, keepdim=True) + eps) * (1.0 + k_w)
    q_n = q * torch.rsqrt((q * q).mean(dim=-1, keepdim=True) + eps) * (1.0 + q_w)
    dot = (k_n * q_n).sum(dim=-1, keepdim=True)
    d = dot / (h**0.5)
    sign = torch.sign(d)
    mag = torch.sqrt(torch.clamp(d.abs(), min=1e-6))
    g = torch.sigmoid(sign * mag)
    gated = g * v
    normed = (
        gated
        * torch.rsqrt((gated * gated).mean(dim=-1, keepdim=True) + eps)
        * (1.0 + c_w)
    )
    return gated, normed


@_REQUIRE_NPU
@pytest.mark.parametrize("dtype", [torch.bfloat16, torch.float16])
@pytest.mark.parametrize("tokens", [0, 1, 64, 95, 96, 128, 129, 512])
def test_cake_ple_gate_official(dtype, tokens):
    torch.manual_seed(42 + tokens)
    key = torch.randn((tokens, 4, 2560), device=gems.device, dtype=dtype)
    query = torch.randn_like(key)
    value = torch.randn((tokens, 2560), device=gems.device, dtype=dtype)
    weights = [torch.randn(10240, device=gems.device, dtype=dtype) for _ in range(3)]

    gated, normalized = cake_ops.ple_gate(key, query, value, *weights, 4, 1e-6)
    assert gated.shape == key.shape and normalized.shape == key.shape
    assert gated.dtype == dtype and normalized.dtype == dtype

    # Verify strictly against FP64 oracle (bad == 0). Note: CakeIR keeps
    # intermediate dot/gate math in FP32, which is strictly more accurate than
    # eager BF16 when dot/sqrt(H) approaches 0 across the sign() boundary.
    ref_g64, ref_n64 = _ple_gate_fp64_oracle(key, query, value, *weights, eps=1e-6)
    atol, rtol = (2.5e-2, 2.5e-2) if dtype == torch.bfloat16 else (5.0e-3, 5.0e-3)
    for actual, ref64 in zip((gated, normalized), (ref_g64, ref_n64)):
        if actual.numel():
            diff = (actual.detach().cpu().double() - ref64).abs()
            tol = atol + rtol * ref64.abs()
            assert int((diff > tol).sum().item()) == 0


@_REQUIRE_NPU
@pytest.mark.parametrize("dtype", [torch.bfloat16, torch.float16])
@pytest.mark.parametrize("shape", [(5, 3, 33), (17, 4, 129), (3, 2, 1024), (2, 8, 513)])
def test_cake_ple_gate_generic(dtype, shape):
    tokens, hc, hidden = shape
    torch.manual_seed(123)
    key = torch.randn((tokens, hc, hidden), device=gems.device, dtype=dtype)
    query = torch.randn_like(key)
    value = torch.randn((tokens, hidden), device=gems.device, dtype=dtype)
    weights = [torch.randn(hc * hidden, device=gems.device, dtype=dtype) for _ in range(3)]

    gated, normalized = cake_ops.ple_gate(key, query, value, *weights, hc, 1e-6)
    ref_g64, ref_n64 = _ple_gate_fp64_oracle(key, query, value, *weights, eps=1e-6)
    atol, rtol = (2.5e-2, 2.5e-2) if dtype == torch.bfloat16 else (5.0e-3, 5.0e-3)
    for actual, ref64 in zip((gated, normalized), (ref_g64, ref_n64)):
        diff = (actual.detach().cpu().double() - ref64).abs()
        tol = atol + rtol * ref64.abs()
        assert int((diff > tol).sum().item()) == 0


@_REQUIRE_NPU
def test_cake_ple_gate_launch_inplace():
    key = torch.randn((8, 4, 2560), device=gems.device, dtype=torch.bfloat16)
    query = torch.randn_like(key)
    value = torch.randn((8, 2560), device=gems.device, dtype=torch.bfloat16)
    weights = [torch.randn(10240, device=gems.device, dtype=torch.bfloat16) for _ in range(3)]
    gated = torch.empty_like(key)
    normalized = torch.empty_like(key)
    cake_ops.launch_ple_gate(key, query, value, *weights, gated, normalized, 1e-6)
    expected = _gate_norm_reference(key, query, value, *weights, 1e-6)
    for actual, ref in zip((gated, normalized), expected):
        torch.testing.assert_close(actual, ref, atol=0.04, rtol=0.04)


@_REQUIRE_NPU
def test_cake_ple_gate_errors():
    key = torch.randn((2, 4, 64), device=gems.device, dtype=torch.bfloat16)
    query = torch.randn_like(key)
    value = torch.randn((2, 64), device=gems.device, dtype=torch.bfloat16)
    weights = [torch.randn(256, device=gems.device, dtype=torch.bfloat16) for _ in range(3)]

    with pytest.raises(ValueError):
        cake_ops.ple_gate(key, query, value, *weights, 4, 0.0)
    with pytest.raises(NotImplementedError):
        cake_ops.ple_gate(
            key.float(), query.float(), value.float(), *[w.float() for w in weights], 4, 1e-6
        )
    with pytest.raises(NotImplementedError):
        cake_ops.ple_gate(key.cpu(), query.cpu(), value.cpu(), *[w.cpu() for w in weights], 4, 1e-6)
    with pytest.raises(NotImplementedError):
        cake_ops.ple_gate(
            torch.empty((1, 4, 4097), device=gems.device, dtype=torch.bfloat16),
            torch.empty((1, 4, 4097), device=gems.device, dtype=torch.bfloat16),
            torch.empty((1, 4097), device=gems.device, dtype=torch.bfloat16),
            *[torch.empty(4 * 4097, device=gems.device, dtype=torch.bfloat16) for _ in range(3)],
            4,
            1e-6,
        )


# ---------------------------------------------------------------------------
# 3. hc_gate_mix
# ---------------------------------------------------------------------------


def _check_hc_gate_mix(args):
    expected = hc_gate_mix_reference(*args)
    actual = cake_ops.hc_gate_mix(*args)
    hc_gate_mix_wl.assert_output(actual, expected, args)
    return actual, expected


@_REQUIRE_NPU
@pytest.mark.parametrize(
    "case", hc_gate_mix_wl.grid(), ids=hc_gate_mix_wl.case_id
)
@pytest.mark.parametrize("dtype", [torch.bfloat16, torch.float16, torch.float32])
def test_cake_hc_gate_mix_grid(case, dtype):
    args, _ = hc_gate_mix_wl.build_inputs(case, dtype, device=gems.device)
    _check_hc_gate_mix(args)


@_REQUIRE_NPU
def test_cake_hc_gate_mix_l2_dd_route():
    # Working set 9 * 2 * 4096 * 2560 = 180 MiB > 176 MiB triggers DD L2 policy.
    case = hc_gate_mix_wl.binding(4096, 2560, "bfloat16", hc=4, layout="dense")
    args, _ = hc_gate_mix_wl.build_inputs(case, torch.bfloat16, device=gems.device)
    _check_hc_gate_mix(args)


@_REQUIRE_NPU
@pytest.mark.parametrize("x_dtype", ["bfloat16", "float16", "float32"])
@pytest.mark.parametrize("gate_dtype", ["bfloat16", "float16", "float32"])
def test_cake_hc_gate_mix_mixed_float_dtypes(x_dtype, gate_dtype):
    args, _ = hc_gate_mix_wl.build_inputs(
        hc_gate_mix_wl.binding(3, 127, x_dtype, hc=3, layout="packed", gate_dtype=gate_dtype),
        device=gems.device,
    )
    _check_hc_gate_mix(args)


@_REQUIRE_NPU
@pytest.mark.parametrize(
    "shape", [(0, 4, 17), (2, 4, 0), (1, 1, 1), (2, 3, 1), (7, 3, 513)]
)
@pytest.mark.parametrize("dtype", ["float16", "bfloat16", "float32"])
def test_cake_hc_gate_mix_boundaries(shape, dtype):
    n, hc, h = shape
    args, _ = hc_gate_mix_wl.build_inputs(
        hc_gate_mix_wl.binding(n, h, dtype, hc=hc), device=gems.device
    )
    _check_hc_gate_mix(args)


@_REQUIRE_NPU
@pytest.mark.parametrize("layout", ["zero_rows", "overlap_rows", "offset"])
def test_cake_hc_gate_mix_row_layouts(layout):
    args, _ = hc_gate_mix_wl.build_inputs(
        hc_gate_mix_wl.binding(4, 17, "float32", hc=3), device=gems.device
    )
    tensors = []
    for value in args[:2]:
        n, width = value.shape
        if layout == "zero_rows":
            value = value[:1].expand(n, width)
        elif layout == "overlap_rows":
            value = value.as_strided(value.shape, (width // 2, 1))
        else:
            value = torch.randn(n + 2, width + 7, device=gems.device)[
                1 : n + 1, 3 : width + 3
            ]
        tensors.append(value)
    _check_hc_gate_mix((*tensors, args[2]))


@_REQUIRE_NPU
def test_cake_hc_gate_mix_nonfinite_and_signed_zero():
    for field in (0, 1):
        for val in (float("nan"), float("inf"), -float("inf")):
            args, _ = hc_gate_mix_wl.build_inputs(
                hc_gate_mix_wl.binding(2, 17, "float32", hc=3), device=gems.device
            )
            args[field][0, 0] = val
            _check_hc_gate_mix(args)
    x = torch.tensor([[0.0, -0.0, -0.0, 0.0] * 4], device=gems.device)
    gate = torch.zeros_like(x)
    actual, expected = _check_hc_gate_mix((x, gate, 4))
    torch.testing.assert_close(torch.signbit(actual), torch.signbit(expected))


@_REQUIRE_NPU
@pytest.mark.parametrize(
    "kind",
    [
        "hc_zero",
        "hc_negative",
        "nondivisible",
        "x_rank",
        "gate_rank",
        "shape",
        "x_stride",
        "gate_stride",
        "hc_overflow",
    ],
)
def test_cake_hc_gate_mix_validation(kind):
    x = torch.randn(2, 12, device=gems.device)
    gate = torch.randn_like(x)
    hc = 3
    if kind == "hc_zero":
        hc = 0
    elif kind == "hc_negative":
        hc = -1
    elif kind == "nondivisible":
        hc = 5
    elif kind == "x_rank":
        x = x.reshape(1, 2, 12)
    elif kind == "gate_rank":
        gate = gate.reshape(1, 2, 12)
    elif kind == "shape":
        gate = gate[:1]
    elif kind == "x_stride":
        x = torch.randn(2, 24, device=gems.device)[:, ::2]
    elif kind == "gate_stride":
        gate = torch.randn(2, 24, device=gems.device)[:, ::2]
    elif kind == "hc_overflow":
        x = torch.empty((2, 0), device=gems.device)
        gate = torch.empty_like(x)
        hc = 1 << 63
    with pytest.raises(ValueError):
        cake_ops.hc_gate_mix(x, gate, hc)


@_REQUIRE_NPU
@pytest.mark.parametrize("dtype", [torch.int32, torch.bool, torch.float64])
def test_cake_hc_gate_mix_unsupported_dtypes(dtype):
    x = torch.zeros((2, 12), dtype=dtype, device=gems.device)
    gate = torch.zeros((2, 12), dtype=dtype, device=gems.device)
    with pytest.raises(NotImplementedError):
        cake_ops.hc_gate_mix(x, gate, 3)


def test_cake_hc_gate_mix_cpu_unsupported():
    x = torch.randn((2, 12), dtype=torch.bfloat16)
    with pytest.raises(NotImplementedError):
        cake_ops.hc_gate_mix(x, x, 3)


# ---------------------------------------------------------------------------
# 4. hc_expand
# ---------------------------------------------------------------------------


def _assert_bits_equal(actual: torch.Tensor, expected: torch.Tensor) -> None:
    assert actual.shape == expected.shape
    assert actual.dtype == expected.dtype
    if actual.numel():
        torch.testing.assert_close(
            actual.contiguous().view(torch.uint8),
            expected.contiguous().view(torch.uint8),
            rtol=0,
            atol=0,
        )


@_REQUIRE_NPU
@pytest.mark.parametrize("num_tokens,hidden_size,hc_mult", hc_expand_wl.FUNCTIONAL_SHAPES)
@pytest.mark.parametrize("dtype", [torch.bfloat16, torch.float32])
@pytest.mark.parametrize("layout", hc_expand_wl.INPUT_LAYOUTS)
def test_cake_hc_expand_bit_exact(num_tokens, hidden_size, hc_mult, dtype, layout):
    torch.manual_seed(42)
    binding = {
        "num_tokens": num_tokens,
        "hidden_size": hidden_size,
        "hc_mult": hc_mult,
    }
    args, _ = hc_expand_wl.build_inputs(
        binding, dtype, gems.device, layout=layout, special_values=True
    )
    x, hc_mult = args
    x_before = x.clone()
    result = cake_ops.hc_expand(x, hc_mult)
    expected = hc_expand_wl.torch_reference(x, hc_mult)
    assert result.is_contiguous()
    assert result.device == x.device
    if result.numel():
        assert result.untyped_storage().data_ptr() != x.untyped_storage().data_ptr()
        assert result.stride() == (hc_mult * hidden_size, hidden_size, 1)
    _assert_bits_equal(result, expected)
    _assert_bits_equal(x, x_before)


@_REQUIRE_NPU
@pytest.mark.parametrize("layout", ["contiguous", "strided"])
def test_cake_hc_expand_fp16(layout):
    args, _ = hc_expand_wl.build_inputs(
        {"num_tokens": 17, "hidden_size": 257, "hc_mult": 4},
        torch.float16,
        gems.device,
        layout=layout,
        special_values=True,
    )
    x, hc_mult = args
    _assert_bits_equal(cake_ops.hc_expand(x, hc_mult), hc_expand_wl.torch_reference(x, hc_mult))


@_REQUIRE_NPU
def test_cake_hc_expand_errors():
    x = torch.randn((4, 16), dtype=torch.bfloat16, device=gems.device)
    with pytest.raises(ValueError):
        cake_ops.hc_expand(x.unsqueeze(0), 4)
    with pytest.raises(ValueError):
        cake_ops.hc_expand(x, -1)
    with pytest.raises(RuntimeError):
        cake_ops.hc_expand(x.cpu(), 4)
    with pytest.raises(NotImplementedError):
        cake_ops.hc_expand(torch.zeros((4, 16), dtype=torch.int32, device=gems.device), 4)
    with pytest.raises(NotImplementedError):
        cake_ops.hc_expand(torch.randn((4, 48), dtype=torch.bfloat16, device=gems.device)[:, ::3], 4)
