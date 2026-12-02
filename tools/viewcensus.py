#!/usr/bin/env python3
"""Which objects are still reached through file-local struct views.

    viewcensus.py [--top N] [--files OBJECT] [--root DIR]

A file-local view is a `typedef struct {...} Name;` in a source file. This
counts, for every object such a view is applied to, the source files and
the uses: a cast `(Name *)gGlobal`, `(Name *)&gGlobal`, `(Name *)Getter(...)`
or a declaration `Name *x = ...Getter(...)`. Locals and parameters are not
objects and are skipped. The objects reached from the most files are the
best next candidates for a shared type in include/ (as Unit, BattleContext,
UnitActor were). `--files OBJECT` lists the files for one object.

Heuristic: views reached through a local variable or a pointer field are not
attributed, and a cast whose target is a shared type is not counted (only
typedefs declared in the same file are views).
"""
from __future__ import annotations

import argparse
import collections
import glob
import os
import re
import sys

TYPEDEF = re.compile(r"typedef\s+struct\s*\w*\s*\{.*?\}\s*(\w+)\s*;", re.S)


def census(root):
    """object -> set of files, object -> use count."""
    files = collections.defaultdict(set)
    uses = collections.Counter()
    for p in glob.glob(os.path.join(root, "src", "**", "*.c"), recursive=True):
        with open(p, encoding="utf-8", errors="replace") as f:
            text = f.read()
        names = set(TYPEDEF.findall(text))
        if not names:
            continue
        alt = "|".join(sorted(map(re.escape, names)))
        rel = os.path.relpath(p, root)
        cast = re.compile(r"\((?:%s)\s*\*\)\s*&?\s*([A-Za-z_]\w*)\s*(\()?" % alt)
        for m in cast.finditer(text):
            name = m.group(1)
            if not (name.startswith("g") and name[1:2].isupper()) and "_" not in name:
                continue  # a local or parameter, not an object
            obj = name + ("()" if m.group(2) else "")
            files[obj].add(rel)
            uses[obj] += 1
        decl = re.compile(r"\b(?:%s)\s*\*\s*\w+\s*=\s*\(?[^;]*?\b([A-Z]\w+_\w+)\s*\(" % alt)
        for m in decl.finditer(text):
            obj = m.group(1) + "()"
            files[obj].add(rel)
            uses[obj] += 1
    return files, uses


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--root", default=os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    ap.add_argument("--top", type=int, default=25)
    ap.add_argument("--files", metavar="OBJECT")
    args = ap.parse_args(argv)
    files, uses = census(args.root)
    if args.files:
        for p in sorted(files.get(args.files, ())):
            print(p)
        return 0
    print("files  uses  object")
    for obj, fs in sorted(files.items(), key=lambda kv: (-len(kv[1]), kv[0]))[:args.top]:
        print("%5d %5d  %s" % (len(fs), uses[obj], obj))
    return 0


if __name__ == "__main__":
    sys.exit(main())
