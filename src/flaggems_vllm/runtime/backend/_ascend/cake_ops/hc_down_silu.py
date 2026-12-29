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

"""Standalone Ascend 910C CakeIR (dav-2201-bare) implementation of ``hc_down_silu``."""

from __future__ import annotations

import ctypes

import torch

from ._runtime import current_npu_stream_ptr, get_launcher, get_workspace

__all__ = ["hc_down_silu"]

_EXTRA_FLAGS = ("-O2", "-fno-unroll-loops")
_MIX_BM128_RING_BYTES = 786432  # RingWorkspace(c=(128, 64) bf16, groups=24, slots=2)

# (filename, launch_symbol, block_dim, argtypes)
_KERNEL_SPECS: dict[str, tuple[str, str, int, list[type]]] = {
    "aiv_gemv": (
        "aiv_gemv.cpp",
        "launch_hc_down_silu_aiv_gemv_bk512_m5_c7",
        48,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int64,
            ctypes.c_int64,
            ctypes.c_int32,
            ctypes.c_void_p,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aiv_gemv_wide": (
        "aiv_gemv_wide.cpp",
        "launch_hc_down_silu_aiv_gemv_bk512_m5_c7_wide",
        48,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int64,
            ctypes.c_int64,
            ctypes.c_int32,
            ctypes.c_void_p,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aic_splitk_bm16_k512": (
        "aic_splitk_bm16_k512.cpp",
        "launch_hc_down_silu_aic_splitk_bm16_bn64_kl1_512_sk4",
        24,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int64,
            ctypes.c_int64,
            ctypes.c_void_p,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aic_splitk_bm64_k512": (
        "aic_splitk_bm64_k512.cpp",
        "launch_hc_down_silu_aic_splitk_bm64_bn64_kl1_512_sk4",
        24,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int64,
            ctypes.c_int64,
            ctypes.c_void_p,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aic_splitk_bm64_k256": (
        "aic_splitk_bm64_k256.cpp",
        "launch_hc_down_silu_aic_splitk_bm64_bn64_kl1_256_sk4",
        24,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int64,
            ctypes.c_int64,
            ctypes.c_void_p,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aiv_reduce_sk4_r1": (
        "aiv_reduce_sk4_r1.cpp",
        "launch_hc_down_silu_aiv_reduce_sk4_r1_c64",
        48,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aiv_reduce_sk4_r8": (
        "aiv_reduce_sk4_r8.cpp",
        "launch_hc_down_silu_aiv_reduce_sk4_r8_c64",
        48,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aiv_reduce_sk4_r16": (
        "aiv_reduce_sk4_r16.cpp",
        "launch_hc_down_silu_aiv_reduce_sk4_r16_c64",
        48,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aiv_reduce_sk2_r16": (
        "aiv_reduce_sk2_r16.cpp",
        "launch_hc_down_silu_aiv_reduce_sk2_r16_c64",
        48,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aic_wreuse256x128_sk4": (
        "aic_wreuse256x128_sk4.cpp",
        "launch_hc_down_silu_aic_wreuse256x128_sk4",
        24,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int64,
            ctypes.c_int64,
            ctypes.c_void_p,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aic_wreuse256x128_sk2": (
        "aic_wreuse256x128_sk2.cpp",
        "launch_hc_down_silu_aic_wreuse256x128_sk2",
        24,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int64,
            ctypes.c_int64,
            ctypes.c_void_p,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aic_wreuse256x128_sk1": (
        "aic_wreuse256x128_sk1.cpp",
        "launch_hc_down_silu_aic_wreuse256x128_sk1",
        24,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int64,
            ctypes.c_int64,
            ctypes.c_void_p,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
    "aiv_silu_c320": (
        "aiv_silu_c320.cpp",
        "launch_hc_down_silu_aiv_silu_r16_c320",
        48,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_void_p,
        ],
    ),
    "mix_bm128": (
        "mix_bm128.cpp",
        "launch_hc_down_silu_mix_bm128_bn64_kl1_256_kl0_128",
        24,
        [
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int32,
            ctypes.c_int64,
            ctypes.c_int64,
            ctypes.c_int32,
            ctypes.c_void_p,
            ctypes.c_void_p,
            ctypes.c_void_p,
            ctypes.c_void_p,
        ],
    ),
}


def _launcher(key: str):
    filename, symbol, block_dim, argtypes = _KERNEL_SPECS[key]
    return get_launcher(
        "hc_down_silu",
        filename,
        symbol,
        argtypes,
        block_dim,
        extra_flags=_EXTRA_FLAGS,
    )


def _validate_inputs(
    x: torch.Tensor, weight: torch.Tensor, rank: int, hc: int
) -> tuple[int, int, int, int, int]:
    if not isinstance(x, torch.Tensor) or not isinstance(weight, torch.Tensor):
        raise TypeError("hc_down_silu requires tensor inputs")
    if isinstance(rank, bool) or not isinstance(rank, int) or rank <= 0:
        raise ValueError("hc_down_silu requires a positive integer rank")
    if isinstance(hc, bool) or not isinstance(hc, int) or hc <= 0:
        raise ValueError("hc_down_silu requires a positive integer hc")
    if x.ndim != 2 or weight.ndim != 2:
        raise ValueError("hc_down_silu requires rank-2 inputs")
    if x.dtype != torch.bfloat16 or weight.dtype != torch.bfloat16:
        raise TypeError("hc_down_silu supports only bfloat16 inputs")
    device = x.device
    if device != weight.device:
        raise ValueError("hc_down_silu requires same-device inputs")
    if x.layout != torch.strided or weight.layout != torch.strided:
        raise ValueError("hc_down_silu requires strided inputs")
    m, k = x.shape
    n, weight_k = weight.shape
    if k <= 0 or k != weight_k:
        raise ValueError("hc_down_silu requires matching positive input widths")
    if n < rank + hc:
        raise ValueError("hc_down_silu requires weight rows >= rank + hc")
    sx, sw = x.stride(), weight.stride()
    if sx[1] != 1 or sw[1] != 1 or sx[0] < 0 or sw[0] < 0:
        raise ValueError("hc_down_silu requires unit inner and nonnegative row strides")
    if device.type != "npu":
        raise NotImplementedError("hc_down_silu requires accelerator inputs")
    return m, k, n, sx[0], sw[0]


def _select_route(m: int, k: int, n: int, rank: int, hc: int, sx: int, sw: int) -> str:
    width = rank + hc
    if (
        max((m - 1) * sx + k - 1, (width - 1) * sw + k - 1) > 131072 * 16384
        or sx > 131072
        or sw > 131072
    ):
        return "aiv_gemv_wide"
    cube_ok = (
        k >= 1024
        and k % 256 == 0
        and rank % 64 == 0
        and 256 <= sx <= 65535
        and 256 <= sw <= 65535
        and width >= 64
        and n >= 64
    )
    if not cube_ok:
        return "aiv_gemv"
    if m <= 16 and k % 2048 == 0 and sx >= 512 and sw >= 512:
        return "splitk_bm16_k512"
    if m <= 64 and k % 2048 == 0 and sx >= 512 and sw >= 512:
        return "splitk_bm64_k512"
    if m <= 64 and k % 1024 == 0:
        return "splitk_bm64_k256"
    if m >= 256 and m % 256 == 0:
        if m <= 768 and k % 1024 == 0:
            return "wreuse256x128_sk4"
        if m <= 1536 and k % 512 == 0:
            return "wreuse256x128_sk2"
        if n % 16 == 0 and rank == 320:
            return "wreuse256x128_sk1"
        if k % 512 == 0:
            return "wreuse256x128_sk2"
    return "mix_bm128"


def hc_down_silu(
    x: torch.Tensor, weight: torch.Tensor, rank: int, hc: int
) -> tuple[torch.Tensor, torch.Tensor]:
    """Return BF16 HC activations and injection logits on Ascend 910C."""
    m, k, n, sx, sw = _validate_inputs(x, weight, rank, hc)
    out = torch.empty((m, n), dtype=torch.bfloat16, device=x.device)
    activation, injection_logits = out[:, :rank], out[:, rank : rank + hc]
    if m == 0:
        return activation, injection_logits

    width = rank + hc
    route = _select_route(m, k, n, rank, hc, sx, sw)
    stream = current_npu_stream_ptr(x.device)

    if route in ("aiv_gemv", "aiv_gemv_wide"):
        _launcher(route).launch(
            ctypes.c_int32(m),
            ctypes.c_int32(k),
            ctypes.c_int32(n),
            ctypes.c_int32(rank),
            ctypes.c_int32(width),
            ctypes.c_int64(sx),
            ctypes.c_int64(sw),
            ctypes.c_int32(hc),
            ctypes.c_void_p(x.data_ptr()),
            ctypes.c_void_p(weight.data_ptr()),
            ctypes.c_void_p(out.data_ptr()),
            stream=stream,
        )
    elif route.startswith("splitk_bm"):
        bm = 16 if route == "splitk_bm16_k512" else 64
        sk = 4
        ws_stride = ((width + 63) // 64) * 64
        ws = get_workspace(f"hc_down_silu_sk_{bm}", x.device, sk * bm * ws_stride * 4)
        row_blk = 1 if m <= 8 else 8
        _launcher(f"aic_{route}").launch(
            ctypes.c_int32(m),
            ctypes.c_int32(k),
            ctypes.c_int32(width),
            ctypes.c_int32(ws_stride),
            ctypes.c_int64(sx),
            ctypes.c_int64(sw),
            ctypes.c_void_p(x.data_ptr()),
            ctypes.c_void_p(weight.data_ptr()),
            ctypes.c_void_p(ws.data_ptr()),
            stream=stream,
        )
        _launcher(f"aiv_reduce_sk4_r{row_blk}").launch(
            ctypes.c_int32(m),
            ctypes.c_int32(bm),
            ctypes.c_int32(n),
            ctypes.c_int32(rank),
            ctypes.c_int32(width),
            ctypes.c_int32(ws_stride),
            ctypes.c_int32(hc),
            ctypes.c_void_p(ws.data_ptr()),
            ctypes.c_void_p(out.data_ptr()),
            stream=stream,
        )
    elif route == "wreuse256x128_sk1":
        _launcher("aic_wreuse256x128_sk1").launch(
            ctypes.c_int32(m),
            ctypes.c_int32(k),
            ctypes.c_int32(n),
            ctypes.c_int32(width),
            ctypes.c_int64(sx),
            ctypes.c_int64(sw),
            ctypes.c_void_p(x.data_ptr()),
            ctypes.c_void_p(weight.data_ptr()),
            ctypes.c_void_p(out.data_ptr()),
            stream=stream,
        )
        _launcher("aiv_silu_c320").launch(
            ctypes.c_int32(m),
            ctypes.c_int32(n),
            ctypes.c_int32(hc),
            ctypes.c_void_p(out.data_ptr()),
            stream=stream,
        )
    elif route in ("wreuse256x128_sk2", "wreuse256x128_sk4"):
        sk = 2 if route.endswith("sk2") else 4
        ws_stride = ((width + 127) // 128) * 128
        ws = get_workspace(
            f"hc_down_silu_wreuse_sk{sk}_{m}", x.device, sk * m * ws_stride * 4
        )
        _launcher(f"aic_{route}").launch(
            ctypes.c_int32(m),
            ctypes.c_int32(k),
            ctypes.c_int32(ws_stride),
            ctypes.c_int32(width),
            ctypes.c_int64(sx),
            ctypes.c_int64(sw),
            ctypes.c_void_p(x.data_ptr()),
            ctypes.c_void_p(weight.data_ptr()),
            ctypes.c_void_p(ws.data_ptr()),
            stream=stream,
        )
        _launcher(f"aiv_reduce_sk{sk}_r16").launch(
            ctypes.c_int32(m),
            ctypes.c_int32(m),
            ctypes.c_int32(n),
            ctypes.c_int32(rank),
            ctypes.c_int32(width),
            ctypes.c_int32(ws_stride),
            ctypes.c_int32(hc),
            ctypes.c_void_p(ws.data_ptr()),
            ctypes.c_void_p(out.data_ptr()),
            stream=stream,
        )
    else:
        ring = get_workspace("hc_down_silu_mix_bm128", x.device, _MIX_BM128_RING_BYTES)
        _launcher("mix_bm128").launch(
            ctypes.c_int32(m),
            ctypes.c_int32(k),
            ctypes.c_int32(n),
            ctypes.c_int32(rank),
            ctypes.c_int32(width),
            ctypes.c_int64(sx),
            ctypes.c_int64(sw),
            ctypes.c_int32(hc),
            ctypes.c_void_p(x.data_ptr()),
            ctypes.c_void_p(weight.data_ptr()),
            ctypes.c_void_p(out.data_ptr()),
            ctypes.c_void_p(ring.data_ptr()),
            stream=stream,
        )

    return activation, injection_logits
