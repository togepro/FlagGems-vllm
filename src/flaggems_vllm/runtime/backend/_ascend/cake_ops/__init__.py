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

"""Standalone Ascend 910C CakeIR (``dav-2201-bare``) operator package.

All kernels in this package are checked in as self-contained Bare-CCE C++
sources under ``csrc/`` and compiled on demand via CANN's ``bisheng`` compiler
with zero runtime dependency on FlagEvoCompiler.
"""

from .hc_down_silu import hc_down_silu
from .hc_expand import hc_expand
from .hc_gate_mix import hc_gate_mix
from .ple_gate import launch_ple_gate, ple_gate

CAKE_OPS = {
    "hc_down_silu": hc_down_silu,
    "ple_gate": ple_gate,
    "hc_gate_mix": hc_gate_mix,
    "hc_expand": hc_expand,
}

__all__ = [
    "CAKE_OPS",
    "hc_down_silu",
    "ple_gate",
    "launch_ple_gate",
    "hc_gate_mix",
    "hc_expand",
]
