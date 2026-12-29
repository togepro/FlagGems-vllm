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

"""Standalone Ascend 910C CakeIR (dav-2201-bare) implementation of ``hc_expand``."""

from __future__ import annotations

import ctypes

import torch

from ._runtime import current_npu_stream_ptr, get_launcher

__all__ = ["hc_expand"]

# Redline compile flags verified at 99.63% HBM SOL with 0 stack spills.
_EXTRA_FLAGS = ("-O2", "-fno-unroll-loops", "-mllvm", "-cce-aicore-misched=0")
_GENERIC_MAX_M = 8193
_GENERIC_MAX_H = 8192
_GENERIC_MAX_HC = 16
_GENERIC_MAX_STRIDE_M = 32768

_DTYPE_TAG = {
    torch.bfloat16: "bf16",
    torch.float16: "f16",
    torch.float32: "f32",
}

_CONTIG_FAST_ARGTYPES = [
    ctypes.c_int32,  # M
    ctypes.c_void_p,  # x
    ctypes.c_void_p,  # out
]

_STRIDED2_FAST_ARGTYPES = [
    ctypes.c_int32,  # M
    ctypes.c_int32,  # stride_m
    ctypes.c_void_p,  # x
    ctypes.c_void_p,  # out
]

_GENERIC_ARGTYPES = [
    ctypes.c_int32,  # M
    ctypes.c_int32,  # H
    ctypes.c_int32,  # N
    ctypes.c_int32,  # stride_m
    ctypes.c_void_p,  # x
    ctypes.c_void_p,  # out
]

_KERNEL_SPECS: dict[str, tuple[str, str, int, list[type]]] = {
    "contig_t4_bf16": (
        "contig_t4_bf16.cpp",
        "launch_hc_small_bf16_aiv4_h5120_c4_ch1280",
        4,
        _CONTIG_FAST_ARGTYPES,
    ),
    "contig_t32_bf16": (
        "contig_t32_bf16.cpp",
        "launch_hc_small_bf16_aiv16_h5120_c4_ch5120",
        16,
        _CONTIG_FAST_ARGTYPES,
    ),
    "contig_large_bf16": (
        "contig_large_bf16.cpp",
        "launch_hc_direct_bf16_h5120_c4_s2_r4_con_2d_DN",
        48,
        _CONTIG_FAST_ARGTYPES,
    ),
    "strided2_t4_bf16": (
        "strided2_t4_bf16.cpp",
        "launch_hc_strided2_small_bf16_aiv4_h5120_c4_ch1280",
        4,
        _STRIDED2_FAST_ARGTYPES,
    ),
    "strided2_t32_bf16": (
        "strided2_t32_bf16.cpp",
        "launch_hc_strided2_small_bf16_aiv16_h5120_c4_ch5120",
        16,
        _STRIDED2_FAST_ARGTYPES,
    ),
    "strided2_large_bf16": (
        "strided2_large_bf16.cpp",
        "launch_hc_strided2_bf16_h5120_c4_exact_DN",
        48,
        _STRIDED2_FAST_ARGTYPES,
    ),
    "generic_contig_bf16": (
        "generic_contig_bf16.cpp",
        "launch_hc_generic_contig_bf16",
        48,
        _GENERIC_ARGTYPES,
    ),
    "generic_strided2_bf16": (
        "generic_strided2_bf16.cpp",
        "launch_hc_generic_strided2_bf16",
        48,
        _GENERIC_ARGTYPES,
    ),
    "contig_t4_f32": (
        "contig_t4_f32.cpp",
        "launch_hc_small_f32_aiv4_h5120_c4_ch1280",
        4,
        _CONTIG_FAST_ARGTYPES,
    ),
    "contig_t32_f32": (
        "contig_t32_f32.cpp",
        "launch_hc_small_f32_aiv16_h5120_c4_ch5120",
        16,
        _CONTIG_FAST_ARGTYPES,
    ),
    "contig_large_f32": (
        "contig_large_f32.cpp",
        "launch_hc_direct_f32_h5120_c4_s2_r2_con_2d_DN",
        48,
        _CONTIG_FAST_ARGTYPES,
    ),
    "strided2_t4_f32": (
        "strided2_t4_f32.cpp",
        "launch_hc_strided2_small_f32_aiv4_h5120_c4_ch1280",
        4,
        _STRIDED2_FAST_ARGTYPES,
    ),
    "strided2_t32_f32": (
        "strided2_t32_f32.cpp",
        "launch_hc_strided2_small_f32_aiv16_h5120_c4_ch5120",
        16,
        _STRIDED2_FAST_ARGTYPES,
    ),
    "strided2_large_f32": (
        "strided2_large_f32.cpp",
        "launch_hc_strided2_f32_h5120_c4_exact_DN",
        48,
        _STRIDED2_FAST_ARGTYPES,
    ),
    "generic_contig_f32": (
        "generic_contig_f32.cpp",
        "launch_hc_generic_contig_f32",
        48,
        _GENERIC_ARGTYPES,
    ),
    "generic_strided2_f32": (
        "generic_strided2_f32.cpp",
        "launch_hc_generic_strided2_f32",
        48,
        _GENERIC_ARGTYPES,
    ),
    "generic_contig_f16": (
        "generic_contig_f16.cpp",
        "launch_hc_generic_contig_f16",
        48,
        _GENERIC_ARGTYPES,
    ),
    "generic_strided2_f16": (
        "generic_strided2_f16.cpp",
        "launch_hc_generic_strided2_f16",
        48,
        _GENERIC_ARGTYPES,
    ),
}


def _launcher(key: str):
    filename, symbol, block_dim, argtypes = _KERNEL_SPECS[key]
    return get_launcher(
        "hc_expand",
        filename,
        symbol,
        argtypes,
        block_dim,
        extra_flags=_EXTRA_FLAGS,
    )


def hc_expand(x: torch.Tensor, hc_mult: int) -> torch.Tensor:
    """Expand ``x`` to ``[num_tokens, hc_mult, hidden_size]`` on Ascend 910C."""
    if x.ndim != 2:
        raise ValueError("hc_expand expects a rank-2 input")
    if isinstance(hc_mult, bool) or not isinstance(hc_mult, int) or hc_mult < 0:
        raise ValueError("hc_mult must be non-negative")
    if x.device.type != "npu":
        raise RuntimeError("the Ascend hc_expand implementation requires an NPU")

    dt = _DTYPE_TAG.get(x.dtype)
    if dt is None:
        raise NotImplementedError(
            f"cake_ops.hc_expand supports bfloat16/float16/float32, got {x.dtype}"
        )

    num_tokens, hidden_size = x.shape
    out = x.new_empty((num_tokens, hc_mult, hidden_size))
    if not out.numel():
        return out

    stride_m, stride_h = x.stride()
    stream = current_npu_stream_ptr(x.device)

    # Fast path 1: contiguous (H=5120, hc_mult=4, bf16/f32)
    if (
        dt in ("bf16", "f32")
        and stride_h == 1
        and stride_m == hidden_size
        and hidden_size == 5120
        and hc_mult == 4
    ):
        tier = "t4" if num_tokens <= 4 else ("t32" if num_tokens <= 32 else "large")
        _launcher(f"contig_{tier}_{dt}").launch(
            ctypes.c_int32(num_tokens),
            ctypes.c_void_p(x.data_ptr()),
            ctypes.c_void_p(out.data_ptr()),
            stream=stream,
        )
        return out

    # Fast path 2: fused strided-2 (stride_h=2, H=5120, hc_mult=4, bf16/f32)
    if (
        dt in ("bf16", "f32")
        and stride_h == 2
        and hidden_size == 5120
        and hc_mult == 4
        and 2 * hidden_size - 1 <= stride_m <= _GENERIC_MAX_STRIDE_M
    ):
        tier = "t4" if num_tokens <= 4 else ("t32" if num_tokens <= 32 else "large")
        _launcher(f"strided2_{tier}_{dt}").launch(
            ctypes.c_int32(num_tokens),
            ctypes.c_int32(stride_m),
            ctypes.c_void_p(x.data_ptr()),
            ctypes.c_void_p(out.data_ptr()),
            stream=stream,
        )
        return out

    # Generic dynamic path (stride_h in {1, 2}, bounded H / hc_mult / stride_m)
    if hidden_size <= _GENERIC_MAX_H and hc_mult <= _GENERIC_MAX_HC:
        if (
            stride_h == 2
            and 2 * hidden_size - 1 <= stride_m <= _GENERIC_MAX_STRIDE_M
        ):
            launcher = _launcher(f"generic_strided2_{dt}")
            for start in range(0, num_tokens, _GENERIC_MAX_M):
                end = min(num_tokens, start + _GENERIC_MAX_M)
                launcher.launch(
                    ctypes.c_int32(end - start),
                    ctypes.c_int32(hidden_size),
                    ctypes.c_int32(hc_mult),
                    ctypes.c_int32(stride_m),
                    ctypes.c_void_p(x[start:end].data_ptr()),
                    ctypes.c_void_p(out[start:end].data_ptr()),
                    stream=stream,
                )
            return out
        if stride_h == 1 and 0 <= stride_m <= _GENERIC_MAX_STRIDE_M:
            launcher = _launcher(f"generic_contig_{dt}")
            for start in range(0, num_tokens, _GENERIC_MAX_M):
                end = min(num_tokens, start + _GENERIC_MAX_M)
                launcher.launch(
                    ctypes.c_int32(end - start),
                    ctypes.c_int32(hidden_size),
                    ctypes.c_int32(hc_mult),
                    ctypes.c_int32(stride_m),
                    ctypes.c_void_p(x[start:end].data_ptr()),
                    ctypes.c_void_p(out[start:end].data_ptr()),
                    stream=stream,
                )
            return out

    raise NotImplementedError(
        "cake_ops.hc_expand supports stride_h in {1, 2}, "
        f"H <= {_GENERIC_MAX_H}, hc_mult <= {_GENERIC_MAX_HC}, "
        f"stride_m <= {_GENERIC_MAX_STRIDE_M}; "
        f"got shape={tuple(x.shape)}, stride={tuple(x.stride())}, hc_mult={hc_mult}"
    )
