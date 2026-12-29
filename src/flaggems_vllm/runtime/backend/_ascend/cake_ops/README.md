<!--
 Copyright 2026 FlagOS Contributors

 Licensed under the Apache License, Version 2.0 (the "License");
 you may not use this file except in compliance with the License.
 You may obtain a copy of the License at

     http://www.apache.org/licenses/LICENSE-2.0

 Unless required by applicable law or agreed to in writing, software
 distributed under the License is distributed on an "AS IS" BASIS,
 WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 See the License for the specific language governing permissions and
 limitations under the License.
 -->

# Ascend 910C Standalone CakeIR Operators (`_ascend/cake_ops`)

This directory hosts standalone Ascend 910C (`dav-2201-bare`) Bare-CCE C++
operators generated from FlagEvoCompiler CakeIR schedules.

## Design Principles

1. **Zero external runtime dependency**: Only the generated standalone `.cpp`
   sources live under `csrc/<op>/`. At runtime, `_runtime.py` invokes CANN's
   `bisheng` compiler on first use, caches the resulting `.so` under
   `~/.cache/flaggems_vllm/cake_ops/` (overridable via
   `FLAGGEMS_CAKE_CACHE_DIR`), and launches asynchronously on the active
   `torch_npu` stream. No FlagEvoCompiler installation is required.
2. **Non-intrusive additive layout**: Existing Triton implementations under
   `src/flaggems_vllm/runtime/backend/_ascend/ops/` remain untouched. Callers
   can import directly from
   `flaggems_vllm.runtime.backend._ascend.cake_ops` (or wire an opt-in backend
   routing flag in a follow-up PR).
3. **Strict `NO_TORCH_COMPUTE_FALLBACK`**: Production paths perform only
   metadata validation, output/workspace allocation (`torch.empty` /
   `torch.empty_like`), and Bare-CCE kernel launches. Unsupported dtypes,
   layouts, or bounds raise `NotImplementedError` or `ValueError` explicitly.

## Included Operators

| Operator | Public Signature | Supported Dtypes | Unsupported Scope (Raises Explicitly) |
| :--- | :--- | :--- | :--- |
| `hc_down_silu` | `(x, weight, rank, hc) -> (activation, injection_logits)` | `bfloat16` | Non-BF16 (`TypeError`); non-NPU (`NotImplementedError`); non-unit inner stride or invalid shapes (`ValueError`) |
| `ple_gate` / `launch_ple_gate` | `(key, query, value, kw, qw, cw, hc_count, eps) -> (gated, normalized)` | Uniform `bfloat16`, `float16` | `float32` / mixed dtypes / non-contiguous / `H > 4096` / `HC > 8` / non-NPU (`NotImplementedError`); `eps <= 0` (`ValueError`) |
| `hc_gate_mix` | `(x, gate, hc_count) -> output` | Any pair of `bfloat16`, `float16`, `float32` | Integer, `bool`, `float64`, FP8, complex (`NotImplementedError`); `H > 16384`, `HC > 32`, `stride > 262144` (`NotImplementedError`); invalid shapes/strides (`ValueError`) |
| `hc_expand` | `(x, hc_mult) -> out` | `bfloat16`, `float16`, `float32` | Other dtypes (`NotImplementedError`); `stride_h not in {1, 2}`, `H > 8192`, `hc_mult > 16`, `stride_m > 32768` (`NotImplementedError`); non-NPU (`RuntimeError`) |

## Usage

```python
from flaggems_vllm.runtime.backend._ascend import cake_ops

act, logits = cake_ops.hc_down_silu(x, weight, rank=320, hc=4)
gated, normed = cake_ops.ple_gate(key, query, value, kw, qw, cw, hc_count=4, eps=1e-6)
mixed = cake_ops.hc_gate_mix(x, gate, hc_count=4)
expanded = cake_ops.hc_expand(x, hc_mult=4)
```

## Verification & Benchmarking

```bash
# Functional & edge-case test suite
python -m pytest -v tests/test_ascend_cake_ops.py

# Three-way benchmark (CakeIR vs _ascend/ops Triton vs Eager)
python benchmark/bench_ascend_cake_ops.py --ops all
```
