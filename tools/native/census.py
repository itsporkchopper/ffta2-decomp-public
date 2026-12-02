"""Compile every delinked C source with clang (syntax only) for a target and
report the errors by kind. Phase 0 of docs/native/roadmap.md: how far the
game's C is from compiling for the host.

    python3 tools/native/census.py [--target arm64|armv5te] [-j N] [--module M]

Writes build/native/census/<target>.txt (one line per error, file first)
and prints counts by error kind. Exit status 0 always: it measures.
The flags relax only diagnostics clang 21 makes errors by default and mwcc
accepts (int-conversion, return-mismatch, implicit declarations, declspec).
"""
import argparse
import re
import subprocess
import sys
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from modules import ROOT, load_modules  # noqa: E402

TARGETS = {"arm64": "arm64-apple-macos", "armv5te": "armv5te-none-eabi"}
FLAGS = ["-fsyntax-only", "-std=gnu99", "-fsigned-char", "-fdeclspec", "-w",
         "-ferror-limit=20", "-Iinclude",
         "-Wno-error=int-conversion", "-Wno-error=return-mismatch",
         "-Wno-error=implicit-function-declaration"]
ERR = re.compile(r"^([^:]+):(\d+):\d+: error: (.*)$")


def check(target, src):
    r = subprocess.run(["clang", "-target", TARGETS[target]] + FLAGS + [src],
                       cwd=ROOT, capture_output=True, text=True)
    out = []
    for line in r.stderr.splitlines():
        m = ERR.match(line)
        if m:
            out.append((src, m.group(1), int(m.group(2)), m.group(3)))
    return out


def kind(msg):
    return re.sub(r"'[^']*'", "X", msg)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--target", choices=sorted(TARGETS), default="arm64")
    ap.add_argument("-j", type=int, default=4)
    ap.add_argument("--module")
    a = ap.parse_args()
    srcs = [s for m in load_modules() if not a.module or m.name == a.module
            for s in m.sources if s.endswith(".c")]
    with ThreadPoolExecutor(a.j) as ex:
        results = [e for r in ex.map(lambda s: check(a.target, s), srcs) for e in r]
    out = ROOT / "build" / "native" / "census"
    out.mkdir(parents=True, exist_ok=True)
    with open(out / ("%s.txt" % a.target), "w") as f:
        for src, path, line, msg in results:
            f.write("%s: %s:%d: %s\n" % (src, path, line, msg))
    files = len({r[0] for r in results})
    print("%s: %d sources, %d errors in %d sources" % (a.target, len(srcs), len(results), files))
    for k, n in Counter(kind(r[3]) for r in results).most_common(15):
        print("%6d  %s" % (n, k))
    return 0


if __name__ == "__main__":
    sys.exit(main())
