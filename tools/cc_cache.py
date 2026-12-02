#!/usr/bin/env python3
"""Compile MWCC objects and cache them by their build inputs.

    cc_cache.py CACHE_DIR CMD... -c SRC -o OUT
    cc_cache.py --compile NAMESPACE CACHE_DIR CMD... -c SRC -o OUT
    cc_cache.py --write-namespace NAMESPACE [INVENTORY]

The Ninja mode records compiler-selected dependencies even with an empty cache
directory argument. Potential include shadows invalidate lookup hints. The
optional inventory detects all name changes for configure. Cache hits rebuild
the depfile for the current tree. The direct CLI uses the whole-include-tree key.

Worktrees share build/cc-cache and reuse linkable object content. Debug paths
can still refer to the checkout that compiled a cached object. To disable object
reuse, set FFTA2_NO_CC_CACHE=1 at configure time. The cache is safe to delete.
"""
from __future__ import annotations
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path

import mwcc_deps

# Bump when dependency parsing or lookup eligibility changes.
DEPENDENCY_CACHE_VERSION = b"cc_cache dependencies v2\0"


def _command_hash(cmd: list[str], src: Path, version: bytes):
    h = hashlib.sha256(version)
    o = cmd.index("-o")
    h.update("\0".join(cmd[:o] + cmd[o + 2:]).encode())  # where the object goes does not change it
    h.update(b"\0src\0" + src.read_bytes())
    return h


def _hash_toolchain(h, cmd: list[str]) -> None:
    for exe in cmd[:2]:
        st = os.stat(exe)
        h.update(f"\0exe\0{exe}\0{st.st_size}\0{st.st_mtime_ns}".encode())
    # wibo's x87 precision mode changes mwccarm's output (tools/wibo/build.sh)
    h.update(f"\0x87\0{os.environ.get('WIBO_X87_PRECISION', '53')}".encode())


def key(cmd: list[str], src: Path) -> str:
    h = _command_hash(cmd, src, b"cc_cache v1\0")
    for i, a in enumerate(cmd[:-1]):
        if a == "-i":
            for f in sorted(Path(cmd[i + 1]).rglob("*.h")):
                h.update(b"\0hdr\0" + str(f).encode() + b"\0" + f.read_bytes())
    _hash_toolchain(h, cmd)
    return h.hexdigest()


def _entry(cache: Path, digest: str, suffix: str) -> Path:
    return cache / digest[:2] / (digest + suffix)


def _copy_atomic(source: Path, destination: Path) -> None:
    destination.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=destination.parent, delete=False) as temp:
        name = Path(temp.name)
    try:
        shutil.copyfile(source, name)
        name.replace(destination)
    finally:
        name.unlink(missing_ok=True)


def _direct(cache: Path, cmd: list[str], src: Path, out: Path) -> int:
    entry = _entry(cache, key(cmd, src), ".o")
    if entry.exists():
        try:
            _copy_atomic(entry, out)
            return 0
        except FileNotFoundError:
            pass  # the shared cache can be removed during a build
    rc = subprocess.run(cmd).returncode
    if rc == 0 and out.exists():
        _copy_atomic(out, entry)
    return rc


def _object_key(seed: str, files: list[tuple[Path, bytes]]) -> str:
    h = hashlib.sha256(seed.encode() + b"\0")
    for path, body in files:
        h.update(os.fsencode(str(path)) + b"\0")
        h.update(hashlib.sha256(body).digest())
    return h.hexdigest()


def _restore(cache: Path, seed: str, manifest: Path, out: Path, root: Path) -> bool:
    try:
        names = json.loads(manifest.read_text())
        if not isinstance(names, list) or not names or not all(isinstance(name, str) for name in names):
            return False
        paths = [Path(name) for name in names]
        if any(path.is_absolute() or not mwcc_deps.inside_namespace((root / path).resolve(), root)
               for path in paths):
            return False
        digest = _object_key(seed, [(path, path.read_bytes()) for path in paths])
        _copy_atomic(_entry(cache, digest, ".o"), out)
    except (OSError, ValueError):
        return False
    mwcc_deps.write_depfile(out, paths)
    return True


def _compile(stamp: Path, cache: Path | None, cmd: list[str], src: Path, out: Path) -> int:
    root = Path.cwd().resolve()
    namespace = stamp.read_bytes()
    include_dirs = (Path(cmd[i + 1]).resolve() for i, arg in enumerate(cmd[:-1]) if arg == "-i")
    precise = (namespace.startswith(b"precise\n")
               and mwcc_deps.trackable_path(root)
               and mwcc_deps.inside_namespace(src.resolve(), root)
               and all(mwcc_deps.inside_namespace(path, root) for path in include_dirs))
    seed = ""
    if precise and cache is not None:
        h = _command_hash(cmd, src, DEPENDENCY_CACHE_VERSION)
        _hash_toolchain(h, cmd)
        h.update(namespace)
        seed = h.hexdigest()
        manifest = _entry(cache, seed, ".deps")
        if _restore(cache, seed, manifest, out, root):
            return 0

    raw = out.with_suffix(".d")
    raw.unlink(missing_ok=True)
    started = time.time_ns()
    rc = subprocess.run([*cmd, "-MD", "-gccdepends"]).returncode
    if rc != 0:
        return rc

    paths = []
    files = []
    if precise:
        try:
            absolute = mwcc_deps.dependencies(raw, src, root)
            paths = mwcc_deps.relative_paths(absolute, root)
            files = [(path, path.read_bytes()) for path in paths]
            precise = (all(mwcc_deps.inside_namespace(path, root) for path in absolute)
                       and all(mwcc_deps.trackable_path(path) for path in paths)
                       and all(mwcc_deps.supported_includes(body) for _, body in files)
                       and all(path.stat().st_mtime_ns < started for path in absolute))
        except (OSError, ValueError):
            precise = False
    raw.unlink(missing_ok=True)
    mwcc_deps.write_depfile(out, paths if precise else [Path(mwcc_deps.ALWAYS)])

    if precise and cache is not None:
        try:
            _copy_atomic(out, _entry(cache, _object_key(seed, files), ".o"))
            # Publish the hint last. Another checkout may replace it with
            # another include closure, but hits still require the object key.
            mwcc_deps.atomic_write(manifest, json.dumps([str(path) for path in paths]).encode())
        except OSError:
            pass  # the compile and depfile succeeded, even if storage did not
    return 0


def main(argv: list[str]) -> int:
    if len(argv) in (2, 3) and argv[0] == "--write-namespace":
        inventory = Path(argv[2]) if len(argv) == 3 else None
        mwcc_deps.write_namespace(Path(argv[1]), inventory)
        return 0
    if argv[:1] == ["--compile"] and len(argv) >= 4:
        stamp = Path(argv[1])
        cache = Path(argv[2]) if argv[2] else None
        cmd = argv[3:]
    else:
        stamp = None
        cache = Path(argv[0]) if argv else None
        cmd = argv[1:]
    if len(cmd) < 2 or "-c" not in cmd[:-1] or "-o" not in cmd[:-1]:
        print(__doc__)
        return 2
    src = Path(cmd[cmd.index("-c") + 1])
    out = Path(cmd[cmd.index("-o") + 1])
    if stamp is not None:
        return _compile(stamp, cache, cmd, src, out)
    return _direct(cache, cmd, src, out)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
