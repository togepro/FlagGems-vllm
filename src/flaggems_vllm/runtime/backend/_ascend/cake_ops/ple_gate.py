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

"""Standalone Ascend 910C CakeIR (dav-2201-bare) implementation of ``ple_gate``."""

from __future__ import annotations

import ctypes

import torch

from ._runtime import current_npu_stream_ptr, get_launcher

__all__ = ["ple_gate", "launch_ple_gate"]

_EXTRA_FLAGS = ("-O2", "-fno-unroll-loops")
_SMALL_T_CUTOFF = 96
_GENERIC_MAX_H = 4096
_GENERIC_MAX_HC = 8
_GENERIC_MAX_T = 65536

_DTYPE_TAG = {
    torch.bfloat16: "bf16",
    torch.float16: "f16",
}

_FAST_ARGTYPES = [
    ctypes.c_int32,  # T
    ctypes.c_float,  # eps
    ctypes.c_void_p,  # key
    ctypes.c_void_p,  # query
    ctypes.c_void_p,  # value
    ctypes.c_void_p,  # kw
    ctypes.c_void_p,  # qw
    ctypes.c_void_p,  # cw
    ctypes.c_void_p,  # gated
    ctypes.c_void_p,  # normalized
]

_GENERIC_ARGTYPES = [
    ctypes.c_int32,  # T
    ctypes.c_int32,  # HC
    ctypes.c_int32,  # H
    ctypes.c_float,  # eps
    ctypes.c_void_p,  # key
    ctypes.c_void_p,  # query
    ctypes.c_void_p,  # value
    ctypes.c_void_p,  # kw
    ctypes.c_void_p,  # qw
    ctypes.c_void_p,  # cw
    ctypes.c_void_p,  # gated
    ctypes.c_void_p,  # normalized
]

_KERNEL_SPECS: dict[str, tuple[str, str, int, list[type]]] = {
    "wt_bf16": (
        "wt_bf16.cpp",
        "launch_ple_gate_wt_bf16_l2r_streaming_l2w_n",
        48,
        _FAST_ARGTYPES,
    ),
    "pb_bf16": (
        "pb_bf16.cpp",
        "launch_ple_gate_pb_bf16_l2r_streaming_l2w_n",
        48,
        _FAST_ARGTYPES,
    ),
    "generic_bf16": (
        "generic_bf16.cpp",
        "launch_ple_gate_generic_bf16_maxh4096",
        48,
        _GENERIC_ARGTYPES,
    ),
    "wt_f16": (
        "wt_f16.cpp",
        "launch_ple_gate_wt_f16_l2r_streaming_l2w_n",
        48,
        _FAST_ARGTYPES,
    ),
    "pb_f16": (
        "pb_f16.cpp",
        "launch_ple_gate_pb_f16_l2r_streaming_l2w_n",
        48,
        _FAST_ARGTYPES,
    ),
    "generic_f16": (
        "generic_f16.cpp",
        "launch_ple_gate_generic_f16_maxh4096",
        48,
        _GENERIC_ARGTYPES,
    ),
}


def _launcher(key: str):
    filename, symbol, block_dim, argtypes = _KERNEL_SPECS[key]
    return get_launcher(
        "ple_gate",
        filename,
        symbol,
        argtypes,
        block_dim,
        extra_flags=_EXTRA_FLAGS,
    )


def _validate_inputs(
    key: torch.Tensor,
    query: torch.Tensor,
    value: torch.Tensor,
    key_weight: torch.Tensor,
    query_weight: torch.Tensor,
    conv_weight: torch.Tensor,
    hc_count: int,
    eps: float,
) -> tuple[int, int, int, str]:
    tensors = (key, query, value, key_weight, query_weight, conv_weight)
    if (
        isinstance(hc_count, bool)
        or not isinstance(hc_count, int)
        or hc_count <= 0
    ):
        raise NotImplementedError("PLE gate/norm requires a positive integer hc_count")
    if key.ndim != 3 or query.shape != key.shape:
        raise NotImplementedError("PLE gate/norm received unsupported tensor shapes")
    tokens, branches, hidden = key.shape
    if branches != hc_count or hidden <= 0:
        raise NotImplementedError("PLE gate/norm received unsupported tensor shapes")
    if value.shape != (tokens, hidden):
        raise NotImplementedError("PLE gate/norm value shape mismatch")
    if any(w.shape != (hc_count * hidden,) for w in tensors[3:]):
        raise NotImplementedError("PLE gate/norm weight shape mismatch")
    if eps <= 0:
        raise ValueError("PLE gate/norm epsilon must be positive")
    device = key.device
    if device.type != "npu" or any(t.device != device for t in tensors):
        raise NotImplementedError("cake_ops.ple_gate requires same-device Ascend NPU tensors")
    dt = _DTYPE_TAG.get(key.dtype)
    if dt is None or any(t.dtype != key.dtype for t in tensors):
        raise NotImplementedError(
            "cake_ops.ple_gate supports uniform bfloat16 or float16 tensors"
        )
    if not all(t.is_contiguous() for t in tensors):
        raise NotImplementedError("cake_ops.ple_gate requires contiguous tensors")
    if not (branches == 4 and hidden == 2560):
        if hidden > _GENERIC_MAX_H or branches > _GENERIC_MAX_HC:
            raise NotImplementedError(
                f"cake_ops.ple_gate generic kernel supports H <= {_GENERIC_MAX_H} "
                f"and HC <= {_GENERIC_MAX_HC}, got H={hidden}, HC={branches}"
            )
    return tokens, branches, hidden, dt


def launch_ple_gate(
    key: torch.Tensor,
    query: torch.Tensor,
    value: torch.Tensor,
    key_weight: torch.Tensor,
    query_weight: torch.Tensor,
    conv_weight: torch.Tensor,
    gated: torch.Tensor,
    normalized: torch.Tensor,
    eps: float,
) -> None:
    """Launch CakeIR PLE gate into preallocated ``gated`` and ``normalized`` buffers."""
    if key.ndim != 3:
        raise NotImplementedError("PLE gate/norm expects rank-3 key tensor")
    hc_count = int(key.shape[1])
    tokens, branches, hidden, dt = _validate_inputs(
        key, query, value, key_weight, query_weight, conv_weight, hc_count, eps
    )
    if (
        gated.shape != key.shape
        or normalized.shape != key.shape
        or gated.dtype != key.dtype
        or normalized.dtype != key.dtype
        or gated.device != key.device
        or normalized.device != key.device
        or not gated.is_contiguous()
        or not normalized.is_contiguous()
    ):
        raise NotImplementedError(
            "cake_ops.launch_ple_gate requires contiguous outputs matching key"
        )
    if tokens == 0:
        return

    stream = current_npu_stream_ptr(key.device)
    if branches == 4 and hidden == 2560:
        kkey = f"pb_{dt}" if tokens < _SMALL_T_CUTOFF else f"wt_{dt}"
        _launcher(kkey).launch(
            ctypes.c_int32(tokens),
            ctypes.c_float(float(eps)),
            ctypes.c_void_p(key.data_ptr()),
            ctypes.c_void_p(query.data_ptr()),
            ctypes.c_void_p(value.data_ptr()),
            ctypes.c_void_p(key_weight.data_ptr()),
            ctypes.c_void_p(query_weight.data_ptr()),
            ctypes.c_void_p(conv_weight.data_ptr()),
            ctypes.c_void_p(gated.data_ptr()),
            ctypes.c_void_p(normalized.data_ptr()),
            stream=stream,
        )
        return

    launcher = _launcher(f"generic_{dt}")
    for start in range(0, tokens, _GENERIC_MAX_T):
        end = min(tokens, start + _GENERIC_MAX_T)
        chunk = end - start
        launcher.launch(
            ctypes.c_int32(chunk),
            ctypes.c_int32(branches),
            ctypes.c_int32(hidden),
            ctypes.c_float(float(eps)),
            ctypes.c_void_p(key[start:end].data_ptr()),
            ctypes.c_void_p(query[start:end].data_ptr()),
            ctypes.c_void_p(value[start:end].data_ptr()),
            ctypes.c_void_p(key_weight.data_ptr()),
            ctypes.c_void_p(query_weight.data_ptr()),
            ctypes.c_void_p(conv_weight.data_ptr()),
            ctypes.c_void_p(gated[start:end].data_ptr()),
            ctypes.c_void_p(normalized[start:end].data_ptr()),
            stream=stream,
        )


def ple_gate(
    key: torch.Tensor,
    query: torch.Tensor,
    value: torch.Tensor,
    key_weight: torch.Tensor,
    query_weight: torch.Tensor,
    conv_weight: torch.Tensor,
    hc_count: int,
    eps: float,
) -> tuple[torch.Tensor, torch.Tensor]:
    """Apply the Per-Layer Embedding gate and return ``(gated, normalized)``."""
    tokens, _, _, _ = _validate_inputs(
        key, query, value, key_weight, query_weight, conv_weight, hc_count, eps
    )
    gated = torch.empty_like(key)
    normalized = torch.empty_like(key)
    if tokens == 0:
        return gated, normalized
    launch_ple_gate(
        key,
        query,
        value,
        key_weight,
        query_weight,
        conv_weight,
        gated,
        normalized,
        eps,
    )
    return gated, normalized
