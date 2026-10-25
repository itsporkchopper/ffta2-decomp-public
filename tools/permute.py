#!/usr/bin/env python3
"""Set up and run decomp-permuter on one function's draft.

    permute.py setup FUNC [SRC]     # writes build/permuter/FUNC/
    permute.py run FUNC [ARGS...]   # runs the permuter on that dir (extra args passed through)
    permute.py sweep SECONDS JOBS FUNC...
                                    # fresh setup + time-boxed run per function; prints best score

The target object is assembled from the dsd reference disassembly with GNU as;
candidates compile with mwccarm under wibo using the project flags. A score of
0 from the permuter still needs `match.py check` to confirm byte identity
(constant pools and relocation types are scored loosely).

Needs extern/decomp-permuter with a venv at extern/decomp-permuter/.venv
(`python3 -m venv .venv && .venv/bin/pip install toml Levenshtein`).
"""
from __future__ import annotations
import re
import shlex
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, TOOLS, CC_FLAGS, compiler_for, include_dirs, load_symbols, source_path, show_asm  # noqa: E402

PERMUTER = ROOT / "extern" / "decomp-permuter"
OUT = ROOT / "build" / "permuter"


def ref_asm(func: str) -> str:
    import contextlib
    import io
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        show_asm(func)
    return buf.getvalue()


def to_gas(asm: str, func: str, thumb: bool) -> str:
    out = [".syntax unified", ".text", ".thumb" if thumb else ".arm", f".global {func}"]
    if thumb:
        out.append(f".thumb_func")
    for line in asm.splitlines():
        s = line.strip()
        if s.startswith(("arm_func_start", "arm_func_end", "thumb_func_start", "thumb_func_end")):
            continue
        # dsd writes `; comment`; GNU as treats `;` as a statement separator.
        line = re.sub(r"\s;.*$", "", line)
        out.append(line)
    out.append(f".size {func}, . - {func}")
    out.append(f".type {func}, %function")
    return "\n".join(out) + "\n"


def preprocess(src: Path) -> str:
    args = ["clang", "-E", "-P", "-nostdinc"] + [x for d in include_dirs() for x in ("-I", str(ROOT / d))]
    r = subprocess.run(args + [str(src)], capture_output=True, text=True, check=True)
    return r.stdout


def setup(func: str, src: Path | None) -> Path:
    syms = load_symbols()
    sym = syms.get(func) or sys.exit(f"unknown symbol {func}")
    src = src or source_path(sym)
    if not src.exists():
        sys.exit(f"no source at {src}")
    thumb = sym.mode == "thumb"
    d = OUT / func
    d.mkdir(parents=True, exist_ok=True)

    s_path = d / "target.s"
    s_path.write_text(to_gas(ref_asm(func), func, thumb))
    subprocess.run(["arm-none-eabi-as", "-march=armv5te", "-mfloat-abi=soft", str(s_path),
                    "-o", str(d / "target.o")], check=True)

    (d / "base.c").write_text(preprocess(src))

    cc = TOOLS / "mwccarm" / compiler_for(func) / "mwccarm.exe"
    flags = " ".join(CC_FLAGS).split() + (["-thumb"] if thumb else [])
    compile_sh = d / "compile.sh"
    compile_sh.write_text(
        "#!/bin/bash\n"
        "# $1 = input .c, $3 = output .o\n"
        f"exec {shlex.quote(str(TOOLS / 'wibo'))} {shlex.quote(str(cc))} "
        f"{' '.join(shlex.quote(f) for f in flags)} -c \"$1\" -o \"$3\" >/dev/null\n")
    compile_sh.chmod(0o755)

    (d / "settings.toml").write_text(
        f'func_name = "{func}"\n'
        'compiler_type = "mwcc"\n'
        # mwcc objects carry no ARM attributes; without -m objdump decodes bx as msr.
        f'objdump_command = "arm-none-eabi-objdump -drz -marmv5te{" -Mforce-thumb" if thumb else ""}"\n')
    print(d)
    return d


def run(func: str, extra: list[str]) -> int:
    d = OUT / func
    if not d.exists():
        setup(func, None)
    py = PERMUTER / ".venv" / "bin" / "python"
    return subprocess.call([str(py), str(PERMUTER / "permuter.py"), str(d), *extra])


def best_output(d: Path) -> tuple[int, Path] | None:
    outs = []
    for o in d.glob("output-*"):
        m = re.match(r"output-(\d+)-", o.name)
        if m:
            outs.append((int(m.group(1)), o))
    return min(outs) if outs else None


def sweep(seconds: int, jobs: int, funcs: list[str]) -> int:
    import os
    import shutil
    import signal
    py = PERMUTER / ".venv" / "bin" / "python"
    for func in funcs:
        d = OUT / func
        if d.exists():
            shutil.rmtree(d)
        setup(func, None)
        proc = subprocess.Popen([str(py), str(PERMUTER / "permuter.py"), str(d), f"-j{jobs}", "--stop-on-zero"],
                                stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=True)
        try:
            proc.wait(timeout=seconds)
        except subprocess.TimeoutExpired:
            os.killpg(proc.pid, signal.SIGTERM)
            try:
                proc.wait(timeout=10)
            except subprocess.TimeoutExpired:
                os.killpg(proc.pid, signal.SIGKILL)
                proc.wait()
        best = best_output(d)
        print(f"{func} best={best[0] if best else '-'} {best[1] if best else ''}", flush=True)
    return 0


def main(argv: list[str]) -> int:
    if len(argv) >= 2 and argv[0] == "setup":
        setup(argv[1], Path(argv[2]) if len(argv) > 2 else None)
        return 0
    if len(argv) >= 4 and argv[0] == "sweep":
        return sweep(int(argv[1]), int(argv[2]), argv[3:])
    if len(argv) >= 2 and argv[0] == "run":
        return run(argv[1], argv[2:])
    print(__doc__)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
