#!/usr/bin/env python3
"""Cache Ghidra pseudocode for unmatched functions in build/ghidra/c/FUNC.c.

    ghidra_export.py [MODULE...]        default: main and every overlay
    ghidra_export.py --all [MODULE...]  every function, matched ones too
    ghidra_export.py --reanalyze [...]  re-import and re-run auto-analysis first
                                        (needed once after an analysis-option change)

Auto-analysis runs with "Non-Returning Functions - Discovered" off
(tools/ghidra/NoNonReturning.java): it marked memset-like helpers as never
returning and cut callers' pseudocode at the call ("WARNING: Subroutine
does not return"). DecompileFunctions.java also clears any such flag, sets
each function's body to its symbols.txt extent (analysis split some at a
loop label into a fake FUN_ called through a CALL_RETURN branch override)
and clears such overrides on branches that stay inside the extent.

Builds the ELFs with tools/mkelf.py, imports each into a persistent headless
Ghidra project (build/ghidra/project; auto-analysis runs once per module and
is reused afterwards), then decompiles with tools/ghidra/DecompileFunctions.java.
ITCM functions are covered by the `main` module's ELF. Ghidra refuses a project
path with an element starting with a dot (a worktree under ~/.codex), so there
the main checkout's project is used instead; FFTA2_GHIDRA_PROJECT=DIR names
another project directory. Exits 1 if any module failed.

Needs Ghidra 12.1.x with native binaries for this host and JDK 21:
GHIDRA_INSTALL_DIR (default ~/Applications/ghidra_12.1.4_PUBLIC); set
JAVA_HOME_OVERRIDE in its support/launch.properties when JAVA_HOME points at an
older JDK. Pseudocode is Ghidra's reading of the machine code, not source: use
it for control flow, calls, constants and field offsets, then write the C in
this project's style and match it with match.py/search.py as usual.
"""
from __future__ import annotations
import os
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mkelf  # noqa: E402
from match import ROOT, load_symbols, matched_functions, module_dirs  # noqa: E402

GHIDRA = Path(os.environ.get("GHIDRA_INSTALL_DIR", Path.home() / "Applications/ghidra_12.1.4_PUBLIC"))
WORK = ROOT / "build" / "ghidra"
OUT = WORK / "c"


def _dotted(p: Path) -> bool:
    return any(part.startswith(".") for part in p.parts)


def _project_dir() -> Path:
    """$FFTA2_GHIDRA_PROJECT, build/ghidra/project, or the main checkout's when this path has a dot element."""
    if os.environ.get("FFTA2_GHIDRA_PROJECT"):
        return Path(os.environ["FFTA2_GHIDRA_PROJECT"]).resolve()
    own = WORK / "project"
    if not _dotted(own):
        return own
    common = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "--git-common-dir"],
                            capture_output=True, text=True).stdout.strip()
    alt = (ROOT / common).resolve().parent / "build" / "ghidra" / "project"
    if common and not _dotted(alt):
        return alt
    sys.exit(f"Ghidra rejects {own} (a path element starts with a dot) and no main checkout fallback was found")


PROJECT = _project_dir()


def headless(elf: Path, listfile: Path, log: Path, reanalyze: bool = False) -> int:
    program = elf.name
    exists = (PROJECT / "ffta2.rep").exists() and _in_project(program) and not reanalyze
    cmd = [str(GHIDRA / "support/analyzeHeadless"), str(PROJECT), "ffta2"]
    if exists:
        cmd += ["-process", program, "-noanalysis"]
    else:
        cmd += ["-import", str(elf), "-overwrite", "-preScript", "NoNonReturning.java"]
    cmd += ["-scriptPath", str(ROOT / "tools/ghidra"), "-postScript", "DecompileFunctions.java",
            str(OUT), str(listfile)]
    with open(log, "w") as f:
        return subprocess.run(cmd, stdout=f, stderr=subprocess.STDOUT).returncode


def _in_project(program: str) -> bool:
    marker = PROJECT.parent / "imported.txt"
    return marker.exists() and program in marker.read_text().split()


def main(argv: list[str]) -> int:
    every = "--all" in argv
    reanalyze = "--reanalyze" in argv
    known = ["main"] + [m for m, _ in module_dirs() if m.startswith("ov")]
    mods = [a for a in argv if a not in ("--all", "--reanalyze")] or known
    bad = [m for m in mods if m not in known]
    if bad:
        print(f"unknown module(s): {' '.join(bad)}\n{__doc__}", file=sys.stderr)
        return 2
    if not (GHIDRA / "support/analyzeHeadless").exists():
        sys.exit(f"no Ghidra at {GHIDRA}; set GHIDRA_INSTALL_DIR")
    PROJECT.mkdir(parents=True, exist_ok=True)
    OUT.mkdir(parents=True, exist_ok=True)
    syms = load_symbols()
    done = set() if every else matched_functions()
    failed = []
    for mod in mods:
        covers = ["main", "itcm"] if mod == "main" else [mod]
        funcs = sorted((s for s in syms.values()
                        if s.kind == "function" and s.module in covers and s.name not in done),
                       key=lambda s: s.name)
        names = [s.name for s in funcs]
        if not names:
            continue
        elf = mkelf.OUT / f"{mod}.elf"
        if not elf.exists():
            mkelf.build(mkelf.BASE_MODULES + ([] if mod == "main" else [mod]), elf)
        listfile = WORK / f"{mod}.list"
        listfile.write_text("".join(f"{s.name} {s.addr:x} {s.size:x}\n" for s in funcs))
        log = WORK / f"{mod}.log"
        t = time.monotonic()
        rc = headless(elf, listfile, log, reanalyze)
        tail = [l for l in log.read_text().splitlines() if "decompiled" in l]
        print(f"{mod}: {len(names)} functions, rc {rc}, {time.monotonic() - t:.0f}s; {tail[-1].strip() if tail else 'see ' + str(log)}")
        if rc != 0:
            failed.append(mod)
        else:
            marker = PROJECT.parent / "imported.txt"
            prev = marker.read_text().split() if marker.exists() else []
            if elf.name not in prev:
                marker.write_text(" ".join(prev + [elf.name]))
    if failed:
        print(f"failed: {' '.join(failed)} (see build/ghidra/MODULE.log)", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
