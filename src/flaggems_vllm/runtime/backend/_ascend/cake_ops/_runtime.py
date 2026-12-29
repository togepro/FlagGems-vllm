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

"""Standalone Ascend 910C Bare-CCE compilation cache and ctypes runtime.

This module has zero runtime dependency on FlagEvoCompiler: it compiles the
checked-in ``dav-2201-bare`` C++ sources on demand using CANN's ``bisheng``
compiler, caches the resulting shared libraries under
``~/.cache/flaggems_vllm/cake_ops`` (overridable via
``FLAGGEMS_CAKE_CACHE_DIR``), and launches kernels asynchronously on the
caller's active ``torch_npu`` stream.
"""

from __future__ import annotations

import ctypes
import fcntl
import hashlib
import os
import platform
import re
import shutil
import subprocess
import tempfile
import threading
from functools import lru_cache
from pathlib import Path
from typing import Any, Sequence

import torch

_ABI_VERSION = "cake_ops_v1"
_CSRC_ROOT = Path(__file__).resolve().parent / "csrc"
_CACHE_LOCK = threading.Lock()
_LAUNCHER_CACHE: dict[tuple[Any, ...], "CakeKernelLauncher"] = {}
_WORKSPACE_CACHE: dict[tuple[str, int, int], torch.Tensor] = {}

_INCLUDE_SUBDIRS = (
    "include",
    "asc/include",
    "asc/include/basic_api",
    "tikcpp/tikcfw",
    "tikcpp/tikcfw/interface",
    "tikcpp/tikcfw/impl",
)


def csrc_path(op_name: str, filename: str) -> Path:
    """Return the path to a checked-in standalone C++ kernel source."""
    path = _CSRC_ROOT / op_name / filename
    if not path.is_file():
        raise FileNotFoundError(f"Missing CakeIR kernel source: {path}")
    return path


def get_cache_dir() -> Path:
    """Return the directory used to cache compiled ``.so`` binaries."""
    override = os.environ.get("FLAGGEMS_CAKE_CACHE_DIR", "").strip()
    if override:
        return Path(override).expanduser()
    return Path.home() / ".cache" / "flaggems_vllm" / "cake_ops"


@lru_cache(maxsize=1)
def resolve_cann_toolchain() -> tuple[str, Path, list[Path], Path, str]:
    """Locate ``bisheng``, CANN SDK root, include directories, lib64, and version."""
    candidates: list[Path] = []
    for env_var in ("ASCEND_HOME_PATH", "ASCEND_TOOLKIT_HOME", "ASCEND_OPP_PATH"):
        val = os.environ.get(env_var, "").strip()
        if val:
            candidates.append(Path(val))
    candidates.extend(
        [
            Path("/usr/local/Ascend/cann-9.2.1"),
            Path("/usr/local/Ascend/cann"),
            Path("/usr/local/Ascend/ascend-toolkit/latest"),
        ]
    )

    bisheng = os.environ.get("BISHENG", "").strip() or shutil.which("bisheng")
    if not bisheng:
        for root in candidates:
            for rel in (
                "compiler/ccec_compiler/bin/bisheng",
                f"{platform.machine()}-linux/bin/bisheng",
                "bin/bisheng",
            ):
                probe = root / rel
                if probe.is_file():
                    bisheng = str(probe)
                    break
            if bisheng:
                break
    if not bisheng:
        raise RuntimeError(
            "Unable to locate Ascend 'bisheng' compiler. "
            "Source CANN set_env.sh or set ASCEND_HOME_PATH / BISHENG."
        )

    bisheng_resolved = Path(bisheng).resolve()
    # Infer CANN root from bisheng path as fallback if env vars are unset.
    for parent in bisheng_resolved.parents:
        if (parent / "include").is_dir() or (parent / f"{platform.machine()}-linux").is_dir():
            if parent not in candidates:
                candidates.append(parent)

    cann_home: Path | None = None
    sdk_root: Path | None = None
    lib_dir: Path | None = None
    machine_sub = f"{platform.machine()}-linux"

    for root in candidates:
        if not root.is_dir():
            continue
        sub = root / machine_sub if (root / machine_sub).is_dir() else root
        for lib_cand in (
            sub / "lib64",
            root / "lib64",
            root / "runtime" / "lib64",
            sub / "runtime" / "lib64",
        ):
            if (lib_cand / "libruntime.so").is_file():
                cann_home = root
                sdk_root = sub
                lib_dir = lib_cand
                break
        if lib_dir is not None:
            break

    if cann_home is None or sdk_root is None or lib_dir is None:
        raise RuntimeError(
            "Unable to locate CANN runtime libraries (libruntime.so). "
            "Please source CANN set_env.sh or set ASCEND_HOME_PATH."
        )

    include_dirs = [sdk_root / rel for rel in _INCLUDE_SUBDIRS if (sdk_root / rel).is_dir()]
    if not include_dirs:
        include_dirs = [cann_home / rel for rel in _INCLUDE_SUBDIRS if (cann_home / rel).is_dir()]

    try:
        ver_proc = subprocess.run(
            [bisheng, "--version"],
            capture_output=True,
            text=True,
            check=False,
            timeout=15,
        )
        version_str = (ver_proc.stdout or ver_proc.stderr).splitlines()[0].strip()
    except Exception:
        version_str = str(bisheng_resolved)

    return bisheng, sdk_root, include_dirs, lib_dir, version_str


def detect_arch_flag(cpp_source: str) -> str:
    """Detect the 910C ``bisheng`` arch flag matching the Bare-CCE kernel type."""
    matches = set(re.findall(r"KERNEL_TASK_TYPE_DEFAULT\((KERNEL_TYPE_[A-Z0-9_]+)\)", cpp_source))
    if matches == {"KERNEL_TYPE_AIV_ONLY"}:
        return "--cce-aicore-arch=dav-c220-vec"
    if matches == {"KERNEL_TYPE_AIC_ONLY"}:
        return "--cce-aicore-arch=dav-c220-cube"
    return "--npu-arch=dav-2201"


def compile_kernel(
    cpp_path: Path,
    extra_flags: Sequence[str] = ("-O2", "-fno-unroll-loops"),
    *,
    arch: str | None = None,
) -> Path:
    """Compile a standalone Bare-CCE ``.cpp`` into a cached shared library."""
    cpp_path = Path(cpp_path).resolve()
    source_bytes = cpp_path.read_bytes()
    source_text = source_bytes.decode("utf-8")
    resolved_arch = arch or detect_arch_flag(source_text)
    bisheng, _, include_dirs, lib_dir, version_str = resolve_cann_toolchain()

    hasher = hashlib.sha256()
    hasher.update(_ABI_VERSION.encode("utf-8"))
    hasher.update(b"\0")
    hasher.update(resolved_arch.encode("utf-8"))
    hasher.update(b"\0")
    hasher.update(" ".join(extra_flags).encode("utf-8"))
    hasher.update(b"\0")
    hasher.update(version_str.encode("utf-8"))
    hasher.update(b"\0")
    hasher.update(source_bytes)
    digest = hasher.hexdigest()[:24]

    cache_dir = get_cache_dir()
    cache_dir.mkdir(parents=True, exist_ok=True)
    so_name = f"{cpp_path.stem}_{digest}.so"
    so_path = cache_dir / so_name
    if so_path.is_file():
        return so_path

    lock_path = cache_dir / f"{cpp_path.stem}_{digest}.lock"
    with lock_path.open("w", encoding="utf-8") as lock_file:
        fcntl.flock(lock_file.fileno(), fcntl.LOCK_EX)
        try:
            if so_path.is_file():
                return so_path

            compile_flags = [
                "-xcce",
                resolved_arch,
                "--cce-auto-sync=off",
                "-O2",
                "-std=c++17",
                "-fPIC",
                *(f"-I{inc}" for inc in include_dirs),
                *extra_flags,
            ]
            with tempfile.TemporaryDirectory(prefix="cake_ops_", dir=cache_dir) as tmp_dir:
                tmp_root = Path(tmp_dir)
                obj_path = tmp_root / "kernel.o"
                tmp_so = tmp_root / so_name
                res_cc = subprocess.run(
                    [bisheng, *compile_flags, "-c", str(cpp_path), "-o", str(obj_path)],
                    cwd=tmp_root,
                    capture_output=True,
                    text=True,
                    timeout=180,
                )
                if res_cc.returncode != 0:
                    raise RuntimeError(
                        f"bisheng compile failed for {cpp_path.name} ({resolved_arch}):\n"
                        f"{res_cc.stderr}\n{res_cc.stdout}"
                    )
                res_ld = subprocess.run(
                    [
                        bisheng,
                        "-shared",
                        str(obj_path),
                        f"-L{lib_dir}",
                        "-lruntime",
                        "-lascendcl",
                        "-o",
                        str(tmp_so),
                    ],
                    cwd=tmp_root,
                    capture_output=True,
                    text=True,
                    timeout=180,
                )
                if res_ld.returncode != 0:
                    raise RuntimeError(
                        f"bisheng link failed for {cpp_path.name}:\n"
                        f"{res_ld.stderr}\n{res_ld.stdout}"
                    )
                os.replace(tmp_so, so_path)
            return so_path
        finally:
            fcntl.flock(lock_file.fileno(), fcntl.LOCK_UN)


def current_npu_stream_ptr(device: torch.device | None = None) -> int:
    """Return the raw ACL stream pointer for the current NPU stream."""
    if not hasattr(torch, "npu"):
        import torch_npu  # noqa: F401
    stream = torch.npu.current_stream(device) if device is not None else torch.npu.current_stream()
    return int(stream.npu_stream)


def get_workspace(kind: str, device: torch.device, nbytes: int) -> torch.Tensor:
    """Return a cached uint8 scratch buffer on ``device`` (allocation only)."""
    dev_idx = 0 if device.index is None else int(device.index)
    key = (kind, dev_idx, int(nbytes))
    buf = _WORKSPACE_CACHE.get(key)
    if buf is None:
        buf = torch.empty((nbytes,), dtype=torch.uint8, device=device)
        _WORKSPACE_CACHE[key] = buf
    return buf


class CakeKernelLauncher:
    """Thin ctypes wrapper for a compiled Bare-CCE ``launch_<kernel>`` symbol."""

    def __init__(
        self,
        so_path: Path,
        symbol: str,
        argtypes: Sequence[Any],
        block_dim: int,
    ) -> None:
        self.so_path = so_path
        self.symbol = symbol
        self.block_dim = ctypes.c_uint32(int(block_dim))
        self._lib = ctypes.CDLL(str(so_path))
        self._fn = getattr(self._lib, symbol)
        self._fn.argtypes = [*argtypes, ctypes.c_uint32, ctypes.c_void_p]
        self._fn.restype = None

    def launch(self, *args: Any, stream: int, block_dim: int | None = None) -> None:
        dim = self.block_dim if block_dim is None else ctypes.c_uint32(int(block_dim))
        self._fn(*args, dim, ctypes.c_void_p(int(stream)))


def get_launcher(
    op_name: str,
    filename: str,
    symbol: str,
    argtypes: Sequence[Any],
    block_dim: int,
    *,
    extra_flags: Sequence[str] = ("-O2", "-fno-unroll-loops"),
    arch: str | None = None,
) -> CakeKernelLauncher:
    """Compile (or reuse cached ``.so``) and return a process-cached launcher."""
    flags_tuple = tuple(extra_flags)
    cache_key = (op_name, filename, symbol, int(block_dim), flags_tuple, arch)
    launcher = _LAUNCHER_CACHE.get(cache_key)
    if launcher is not None:
        return launcher
    with _CACHE_LOCK:
        launcher = _LAUNCHER_CACHE.get(cache_key)
        if launcher is not None:
            return launcher
        cpp = csrc_path(op_name, filename)
        so_path = compile_kernel(cpp, extra_flags=flags_tuple, arch=arch)
        launcher = CakeKernelLauncher(so_path, symbol, argtypes, block_dim)
        _LAUNCHER_CACHE[cache_key] = launcher
        return launcher
