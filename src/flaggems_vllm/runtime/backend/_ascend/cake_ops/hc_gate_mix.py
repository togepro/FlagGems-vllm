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

"""Standalone Ascend 910C CakeIR (dav-2201-bare) implementation of ``hc_gate_mix``."""

from __future__ import annotations

import ctypes
from numbers import Integral

import torch

from ._runtime import current_npu_stream_ptr, get_launcher

__all__ = ["hc_gate_mix"]

_EXTRA_FLAGS = ("-O2", "-fno-unroll-loops")
_PREFILL_MIN_N = 65
_L2_SAFE_WORKING_SET_BYTES = 176 * 1024 * 1024
_GENERIC_MAX_N = 16384
_GENERIC_MAX_H = 16384
_GENERIC_MAX_HC = 32
_GENERIC_MAX_STRIDE = 262144

_DTYPE_TAG = {
    torch.bfloat16: "bf16",
    torch.float16: "f16",
    torch.float32: "f32",
}

_FAST_ARGTYPES = [
    ctypes.c_int32,  # N
    ctypes.c_void_p,  # x
    ctypes.c_void_p,  # gate
    ctypes.c_void_p,  # y
]

_GENERIC_ARGTYPES = [
    ctypes.c_int32,  # N
    ctypes.c_int32,  # H
    ctypes.c_int32,  # HC
    ctypes.c_int64,  # SX
    ctypes.c_int64,  # SG
    ctypes.c_void_p,  # x
    ctypes.c_void_p,  # gate
    ctypes.c_void_p,  # y
]

_KERNEL_SPECS: dict[str, tuple[str, str, int, list[type]]] = {
    "prefill_h2048_bf16_dn": (
        "prefill_h2048_bf16_dn.cpp",
        "launch_hc_gate_mix_prefill_bf16_h2048_dn",
        48,
        _FAST_ARGTYPES,
    ),
    "prefill_h2048_bf16_dd": (
        "prefill_h2048_bf16_dd.cpp",
        "launch_hc_gate_mix_prefill_bf16_h2048_dd",
        48,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2048_bf16_c1": (
        "decode2d_h2048_bf16_c1.cpp",
        "launch_hc_gate_mix_dec2d_bf16_h2048_th512_db1_c8",
        8,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2048_bf16_c2": (
        "decode2d_h2048_bf16_c2.cpp",
        "launch_hc_gate_mix_dec2d_bf16_h2048_th512_db1_c32",
        32,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2048_bf16_c3": (
        "decode2d_h2048_bf16_c3.cpp",
        "launch_hc_gate_mix_dec2d_bf16_h2048_th512_db2_c48",
        48,
        _FAST_ARGTYPES,
    ),
    "prefill_h2560_bf16_dn": (
        "prefill_h2560_bf16_dn.cpp",
        "launch_hc_gate_mix_prefill_bf16_h2560_dn",
        48,
        _FAST_ARGTYPES,
    ),
    "prefill_h2560_bf16_dd": (
        "prefill_h2560_bf16_dd.cpp",
        "launch_hc_gate_mix_prefill_bf16_h2560_dd",
        48,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2560_bf16_c1": (
        "decode2d_h2560_bf16_c1.cpp",
        "launch_hc_gate_mix_dec2d_bf16_h2560_th512_db1_c10",
        10,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2560_bf16_c2": (
        "decode2d_h2560_bf16_c2.cpp",
        "launch_hc_gate_mix_dec2d_bf16_h2560_th512_db1_c40",
        40,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2560_bf16_c3": (
        "decode2d_h2560_bf16_c3.cpp",
        "launch_hc_gate_mix_dec2d_bf16_h2560_th512_db2_c48",
        48,
        _FAST_ARGTYPES,
    ),
    "prefill_h2048_f16_dn": (
        "prefill_h2048_f16_dn.cpp",
        "launch_hc_gate_mix_prefill_f16_h2048_dn",
        48,
        _FAST_ARGTYPES,
    ),
    "prefill_h2048_f16_dd": (
        "prefill_h2048_f16_dd.cpp",
        "launch_hc_gate_mix_prefill_f16_h2048_dd",
        48,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2048_f16_c1": (
        "decode2d_h2048_f16_c1.cpp",
        "launch_hc_gate_mix_dec2d_f16_h2048_th512_db1_c8",
        8,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2048_f16_c2": (
        "decode2d_h2048_f16_c2.cpp",
        "launch_hc_gate_mix_dec2d_f16_h2048_th512_db1_c32",
        32,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2048_f16_c3": (
        "decode2d_h2048_f16_c3.cpp",
        "launch_hc_gate_mix_dec2d_f16_h2048_th512_db2_c48",
        48,
        _FAST_ARGTYPES,
    ),
    "prefill_h2560_f16_dn": (
        "prefill_h2560_f16_dn.cpp",
        "launch_hc_gate_mix_prefill_f16_h2560_dn",
        48,
        _FAST_ARGTYPES,
    ),
    "prefill_h2560_f16_dd": (
        "prefill_h2560_f16_dd.cpp",
        "launch_hc_gate_mix_prefill_f16_h2560_dd",
        48,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2560_f16_c1": (
        "decode2d_h2560_f16_c1.cpp",
        "launch_hc_gate_mix_dec2d_f16_h2560_th512_db1_c10",
        10,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2560_f16_c2": (
        "decode2d_h2560_f16_c2.cpp",
        "launch_hc_gate_mix_dec2d_f16_h2560_th512_db1_c40",
        40,
        _FAST_ARGTYPES,
    ),
    "decode2d_h2560_f16_c3": (
        "decode2d_h2560_f16_c3.cpp",
        "launch_hc_gate_mix_dec2d_f16_h2560_th512_db2_c48",
        48,
        _FAST_ARGTYPES,
    ),
}

for _xdt in ("bf16", "f16", "f32"):
    for _gdt in ("bf16", "f16", "f32"):
        _k = f"generic_{_xdt}_{_gdt}"
        _KERNEL_SPECS[_k] = (
            f"{_k}.cpp",
            f"launch_hc_gate_mix_generic_{_xdt}_{_gdt}_c1024",
            48,
            _GENERIC_ARGTYPES,
        )


def _launcher(key: str):
    filename, symbol, block_dim, argtypes = _KERNEL_SPECS[key]
    return get_launcher(
        "hc_gate_mix",
        filename,
        symbol,
        argtypes,
        block_dim,
        extra_flags=_EXTRA_FLAGS,
    )


def _prepare(
    x: torch.Tensor, gate: torch.Tensor, hc_count: int
) -> tuple[torch.Tensor, tuple[int, int, int, int, int], str, str]:
    if not isinstance(x, torch.Tensor) or not isinstance(gate, torch.Tensor):
        raise TypeError("hc_gate_mix requires two tensor inputs")
    if x.layout != torch.strided or gate.layout != torch.strided:
        raise NotImplementedError("hc_gate_mix requires strided tensors")
    if x.ndim != 2 or gate.ndim != 2 or x.shape != gate.shape:
        raise ValueError("x and gate must have the same 2-D shape")
    if not isinstance(hc_count, Integral):
        raise TypeError("hc_count must be an integer")
    hc_count = int(hc_count)
    if not -(1 << 63) <= hc_count < (1 << 63):
        raise ValueError("hc_count must fit the native signed-int64 schema")
    width = x.shape[1]
    if hc_count == 0 or width % hc_count or (hc_count < 0 and width != 0):
        raise ValueError("hc_count must divide width and produce a nonnegative output")
    if x.stride(1) != 1 or gate.stride(1) != 1:
        raise ValueError("x and gate require unit inner strides")
    if x.device != gate.device:
        raise ValueError("x and gate must be on the same device")
    if x.device.type != "npu":
        raise NotImplementedError("hc_gate_mix requires accelerator tensors")
    xdt = _DTYPE_TAG.get(x.dtype)
    gdt = _DTYPE_TAG.get(gate.dtype)
    if xdt is None or gdt is None:
        raise NotImplementedError(
            "cake_ops.hc_gate_mix input dtype is unsupported "
            f"(supported: bfloat16, float16, float32; got x={x.dtype}, gate={gate.dtype})"
        )
    n, width = x.shape
    h = width // hc_count
    output = torch.empty((n, h), dtype=x.dtype, device=x.device)
    return output, (n, h, hc_count, x.stride(0), gate.stride(0)), xdt, gdt


def hc_gate_mix(x: torch.Tensor, gate: torch.Tensor, hc_count: int) -> torch.Tensor:
    """Return the FP32 gated HC mean cast to ``x.dtype``, as a fresh ``(N, H)`` tensor."""
    output, (n, h, hc, sx, sg), xdt, gdt = _prepare(x, gate, hc_count)
    if n == 0 or h == 0:
        return output

    width = hc * h
    dense = (sx == width) and (sg == width)
    stream = current_npu_stream_ptr(x.device)

    if dense and xdt == gdt and xdt in ("bf16", "f16") and hc == 4 and h in (2048, 2560):
        if n >= _PREFILL_MIN_N:
            ws_bytes = 9 * 2 * n * h
            l2_tag = "dd" if ws_bytes > _L2_SAFE_WORKING_SET_BYTES else "dn"
            _launcher(f"prefill_h{h}_{xdt}_{l2_tag}").launch(
                ctypes.c_int32(n),
                ctypes.c_void_p(x.data_ptr()),
                ctypes.c_void_p(gate.data_ptr()),
                ctypes.c_void_p(output.data_ptr()),
                stream=stream,
            )
            return output
        tier = "c1" if n <= 2 else ("c2" if n <= 16 else "c3")
        _launcher(f"decode2d_h{h}_{xdt}_{tier}").launch(
            ctypes.c_int32(n),
            ctypes.c_void_p(x.data_ptr()),
            ctypes.c_void_p(gate.data_ptr()),
            ctypes.c_void_p(output.data_ptr()),
            stream=stream,
        )
        return output

    if (
        h > _GENERIC_MAX_H
        or hc > _GENERIC_MAX_HC
        or sx < 0
        or sg < 0
        or sx > _GENERIC_MAX_STRIDE
        or sg > _GENERIC_MAX_STRIDE
    ):
        raise NotImplementedError(
            "cake_ops.hc_gate_mix generic kernel supports "
            f"H <= {_GENERIC_MAX_H}, HC <= {_GENERIC_MAX_HC}, "
            f"0 <= row_stride <= {_GENERIC_MAX_STRIDE}; "
            f"got H={h}, HC={hc}, sx={sx}, sg={sg}"
        )

    launcher = _launcher(f"generic_{xdt}_{gdt}")
    for start in range(0, n, _GENERIC_MAX_N):
        end = min(n, start + _GENERIC_MAX_N)
        chunk = end - start
        launcher.launch(
            ctypes.c_int32(chunk),
            ctypes.c_int32(h),
            ctypes.c_int32(hc),
            ctypes.c_int64(sx),
            ctypes.c_int64(sg),
            ctypes.c_void_p(x[start:end].data_ptr()),
            ctypes.c_void_p(gate[start:end].data_ptr()),
            ctypes.c_void_p(output[start:end].data_ptr()),
            stream=stream,
        )
    return output
