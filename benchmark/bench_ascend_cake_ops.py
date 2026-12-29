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

"""Three-way Ascend 910C benchmark: CakeIR (``cake_ops``) vs Triton (``_ascend/ops``) vs Eager."""

from __future__ import annotations

import argparse
import json
import os
import statistics
from pathlib import Path
from typing import Any, Callable

import torch
import triton

import flaggems_vllm as gems
from baseline import hc_down_silu as hc_down_silu_wl
from baseline import hc_expand as hc_expand_wl
from baseline import hc_gate_mix as hc_gate_mix_wl
from baseline import ple_gate as ple_gate_wl
from flaggems_vllm.runtime.backend._ascend import cake_ops
from tests.test_ple_fusion import _gate_norm_reference

COLD_L2_BYTES = 256 * 1024 * 1024


def _do_bench_warm_us(fn: Callable[[], Any], warmup: int = 5, active: int = 30) -> float:
    """Measure warm kernel latency in microseconds using Ascend's official timer."""
    try:
        from triton.backends.ascend.testing import do_bench_npu

        return float(do_bench_npu(fn, warmup=warmup, active=active)) * 1000.0
    except Exception:
        return float(
            triton.testing.do_bench(fn, warmup=25, rep=100, return_mode="median")
        ) * 1000.0


def _cold_l2_time_us(
    fn: Callable[[], Any],
    flush_buf: torch.Tensor,
    *,
    warmup: int = 3,
    iters: int = 10,
) -> float:
    """Measure 256 MiB dirty-evicted Cold-L2 median latency in microseconds."""
    for _ in range(warmup):
        flush_buf.fill_(1.0)
        fn()
    torch.npu.synchronize()

    samples: list[float] = []
    for _ in range(iters):
        flush_buf.fill_(1.0)
        ev_start = torch.npu.Event(enable_timing=True)
        ev_end = torch.npu.Event(enable_timing=True)
        ev_start.record()
        fn()
        ev_end.record()
        torch.npu.synchronize()
        samples.append(float(ev_start.elapsed_time(ev_end)) * 1000.0)
    return float(statistics.median(samples))


def _abba_cold_us(
    fn_a: Callable[[], Any],
    fn_b: Callable[[], Any],
    flush_buf: torch.Tensor,
    *,
    warmup: int = 3,
    iters: int = 10,
) -> tuple[float, float]:
    a1 = _cold_l2_time_us(fn_a, flush_buf, warmup=warmup, iters=iters)
    b1 = _cold_l2_time_us(fn_b, flush_buf, warmup=warmup, iters=iters)
    b2 = _cold_l2_time_us(fn_b, flush_buf, warmup=warmup, iters=iters)
    a2 = _cold_l2_time_us(fn_a, flush_buf, warmup=warmup, iters=iters)
    return 0.5 * (a1 + a2), 0.5 * (b1 + b2)


def _eager_hc_down_silu(x: torch.Tensor, weight: torch.Tensor, rank: int, hc: int):
    w = weight[: rank + hc]
    b = torch.nn.functional.linear(x, w).to(torch.bfloat16)
    z = b[:, :rank].float() * (1.0 / hc)
    act = (z * torch.sigmoid(z)).to(torch.bfloat16)
    return act, b[:, rank : rank + hc]


def _eager_hc_gate_mix(x: torch.Tensor, gate: torch.Tensor, hc_count: int):
    n, width = x.shape
    h = width // hc_count
    xv = x.float().view(n, hc_count, h)
    gv = torch.sigmoid(gate.float().view(n, hc_count, h))
    return ((xv * gv).sum(dim=1) / hc_count).to(x.dtype)


def _format_md_table(title: str, rows: list[dict[str, Any]], include_cold: bool) -> str:
    lines = [f"\n### {title}\n"]
    if include_cold:
        lines.append(
            "| Shape | Eager Warm (us) | Triton Warm (us) | CakeIR Warm (us) "
            "| vs Triton (W) | vs Eager (W) | Eager Cold (us) | Triton Cold (us) "
            "| CakeIR Cold (us) | vs Triton (C) | vs Eager (C) |"
        )
        lines.append("|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|")
        for r in rows:
            lines.append(
                f"| `{r['shape']}` | {r['eager_warm_us']:.2f} | {r['triton_warm_us']:.2f} "
                f"| **{r['cake_warm_us']:.2f}** | **{r['vs_triton_warm']:.2f}x** "
                f"| {r['vs_eager_warm']:.2f}x | {r['eager_cold_us']:.2f} "
                f"| {r['triton_cold_us']:.2f} | **{r['cake_cold_us']:.2f}** "
                f"| **{r['vs_triton_cold']:.2f}x** | {r['vs_eager_cold']:.2f}x |"
            )
    else:
        lines.append(
            "| Shape | Eager Warm (us) | Triton Warm (us) | CakeIR Warm (us) "
            "| vs Triton (W) | vs Eager (W) |"
        )
        lines.append("|---|---:|---:|---:|---:|---:|")
        for r in rows:
            lines.append(
                f"| `{r['shape']}` | {r['eager_warm_us']:.2f} | {r['triton_warm_us']:.2f} "
                f"| **{r['cake_warm_us']:.2f}** | **{r['vs_triton_warm']:.2f}x** "
                f"| {r['vs_eager_warm']:.2f}x |"
            )
    return "\n".join(lines)


def _measure_row(
    shape_label: str,
    fn_cake: Callable[[], Any],
    fn_triton: Callable[[], Any],
    fn_eager: Callable[[], Any],
    *,
    flush_buf: torch.Tensor | None,
    cold_iters: int,
) -> dict[str, Any]:
    # Warmup / JIT trigger once before timing.
    fn_cake()
    fn_triton()
    fn_eager()
    torch.npu.synchronize()

    cake_w = _do_bench_warm_us(fn_cake)
    triton_w = _do_bench_warm_us(fn_triton)
    eager_w = _do_bench_warm_us(fn_eager)
    row: dict[str, Any] = {
        "shape": shape_label,
        "cake_warm_us": round(cake_w, 3),
        "triton_warm_us": round(triton_w, 3),
        "eager_warm_us": round(eager_w, 3),
        "vs_triton_warm": round(triton_w / cake_w, 3) if cake_w > 0 else 0.0,
        "vs_eager_warm": round(eager_w / cake_w, 3) if cake_w > 0 else 0.0,
    }
    if flush_buf is not None:
        triton_c, cake_c = _abba_cold_us(
            fn_triton, fn_cake, flush_buf, warmup=2, iters=cold_iters
        )
        eager_c = _cold_l2_time_us(fn_eager, flush_buf, warmup=2, iters=cold_iters)
        row.update(
            cake_cold_us=round(cake_c, 3),
            triton_cold_us=round(triton_c, 3),
            eager_cold_us=round(eager_c, 3),
            vs_triton_cold=round(triton_c / cake_c, 3) if cake_c > 0 else 0.0,
            vs_eager_cold=round(eager_c / cake_c, 3) if cake_c > 0 else 0.0,
        )
    return row


def bench_hc_down_silu(flush_buf: torch.Tensor | None, cold_iters: int) -> list[dict[str, Any]]:
    rows = []
    # Official Qwen4 benchmark M values + large-M prefill scaling.
    for m in (1, 2, 4, 5, 16, 32, 48, 49, 512, 1024, 2048):
        binding = dict(m=m, k=10240, n=336, rank=320, hc=4, layout="dense")
        (x, w, rank, hc), _ = hc_down_silu_wl.build_inputs(
            binding, torch.bfloat16, gems.device
        )
        row = _measure_row(
            f"M={m},K=10240,N=336,bf16",
            lambda: cake_ops.hc_down_silu(x, w, rank, hc),
            lambda: gems.hc_down_silu(x, w, rank, hc),
            lambda: _eager_hc_down_silu(x, w, rank, hc),
            flush_buf=flush_buf,
            cold_iters=cold_iters,
        )
        rows.append(row)
    return rows


def bench_ple_gate(flush_buf: torch.Tensor | None, cold_iters: int) -> list[dict[str, Any]]:
    rows = []
    for dtype in (torch.bfloat16, torch.float16):
        dt_name = "bf16" if dtype == torch.bfloat16 else "f16"
        for tokens in ple_gate_wl.TOKENS:
            binding = {"shape": [tokens, 4, 2560]}
            (key, query, value, kw, qw, cw, hc, eps), _ = ple_gate_wl.build_inputs(
                binding, dtype, gems.device
            )
            row = _measure_row(
                f"T={tokens},HC=4,H=2560,{dt_name}",
                lambda: cake_ops.ple_gate(key, query, value, kw, qw, cw, hc, eps),
                lambda: gems.ple_gate(key, query, value, kw, qw, cw, hc, eps),
                lambda: _gate_norm_reference(key, query, value, kw, qw, cw, eps),
                flush_buf=flush_buf,
                cold_iters=cold_iters,
            )
            rows.append(row)
    return rows


def bench_hc_gate_mix(flush_buf: torch.Tensor | None, cold_iters: int) -> list[dict[str, Any]]:
    rows = []
    for case in hc_gate_mix_wl.grid():
        (x, gate, hc), _ = hc_gate_mix_wl.build_inputs(
            case, torch.bfloat16, device=gems.device
        )
        label = f"N={case['n']},HC={case['hc']},H={case['h']},bf16"
        row = _measure_row(
            label,
            lambda: cake_ops.hc_gate_mix(x, gate, hc),
            lambda: gems.hc_gate_mix(x, gate, hc),
            lambda: _eager_hc_gate_mix(x, gate, hc),
            flush_buf=flush_buf,
            cold_iters=cold_iters,
        )
        rows.append(row)
    return rows


def bench_hc_expand(flush_buf: torch.Tensor | None, cold_iters: int) -> list[dict[str, Any]]:
    rows = []
    for dtype in (torch.bfloat16, torch.float32):
        dt_name = "bf16" if dtype == torch.bfloat16 else "f32"
        for layout in ("contiguous", "strided"):
            for num_tokens, hidden_size, hc_mult in hc_expand_wl.BENCHMARK_SHAPES:
                binding = {
                    "num_tokens": num_tokens,
                    "hidden_size": hidden_size,
                    "hc_mult": hc_mult,
                }
                (x, hc_mult), _ = hc_expand_wl.build_inputs(
                    binding, dtype, gems.device, layout=layout, special_values=False
                )
                label = f"M={num_tokens},H={hidden_size},HC={hc_mult},{dt_name},{layout}"
                row = _measure_row(
                    label,
                    lambda: cake_ops.hc_expand(x, hc_mult),
                    lambda: gems.hc_expand(x, hc_mult),
                    lambda: hc_expand_wl.torch_reference(x, hc_mult),
                    flush_buf=flush_buf,
                    cold_iters=cold_iters,
                )
                rows.append(row)
    return rows


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Ascend 910C 3-way benchmark: CakeIR vs Triton vs Eager"
    )
    parser.add_argument(
        "--ops",
        nargs="+",
        default=["all"],
        choices=["all", "hc_down_silu", "ple_gate", "hc_gate_mix", "hc_expand"],
    )
    parser.add_argument(
        "--cold-l2",
        action="store_true",
        help="Also collect 256 MiB dirty-evicted Cold-L2 ABBA latency",
    )
    parser.add_argument("--cold-iters", type=int, default=8)
    parser.add_argument("--out-json", type=str, default=None)
    args = parser.parse_args()

    selected = (
        ["hc_down_silu", "ple_gate", "hc_gate_mix", "hc_expand"]
        if "all" in args.ops
        else args.ops
    )
    flush_buf = (
        torch.empty(COLD_L2_BYTES // 4, dtype=torch.float32, device=gems.device)
        if args.cold_l2
        else None
    )

    runners = {
        "hc_down_silu": bench_hc_down_silu,
        "ple_gate": bench_ple_gate,
        "hc_gate_mix": bench_hc_gate_mix,
        "hc_expand": bench_hc_expand,
    }

    payload: dict[str, Any] = {
        "device": gems.runtime.torch_device_fn.get_device_name(gems.device),
        "visible_devices": os.environ.get("ASCEND_RT_VISIBLE_DEVICES", "unset"),
        "cold_l2_enabled": bool(args.cold_l2),
        "results": {},
    }

    for op in selected:
        rows = runners[op](flush_buf, args.cold_iters)
        payload["results"][op] = rows
        print(_format_md_table(op, rows, include_cold=args.cold_l2), flush=True)

    if args.out_json:
        out_path = Path(args.out_json)
        out_path.parent.mkdir(parents=True, exist_ok=True)
        out_path.write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
