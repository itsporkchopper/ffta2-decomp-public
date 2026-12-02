#!/usr/bin/env python3
"""Rename symbols (functions and data) across the config and the sources.

    rename.py check FILE      validate every pair, change nothing
    rename.py apply FILE      validate, then rename; refuses when a pair fails
                              (--skip-bad: apply the valid pairs, list the rest)
    rename.py which NAME      the current name of an old one, or the old
                              names of a current one (from tools/renames.txt)

FILE has one rename per line, `OLD NEW` separated by spaces or a tab, or
the five-column table the naming agents write (kind, symbol, final_name,
verdict, reason: rows with verdict keep or fix are taken). `#` starts a
comment.

A pair is valid when OLD is a symbol in some symbols.txt, NEW is a C
identifier that is not a keyword, not a symbol already, not the NEW of
another pair, and not a word that already occurs anywhere in src/ or
include/ (C, headers and assembly; a local, field, typedef, macro or
assembly label of that name would collide).
Source destinations and their .o paths must also be distinct ignoring
case, so a batch is safe on case-insensitive filesystems. A C draft and
assembly for the same symbol may share an object path.

apply rewrites every whole-word occurrence of OLD in config/, src/,
include/ (shared headers declare functions and data),
tools/asm_functions.txt and tools/compiler_overrides.txt, moves the
source file src/MODULE/OLD(.thumb).c or .s to NEW with `git mv` (delinks.txt
names it, so the path there changes with the word), and appends
`OLD NEW` to tools/renames.txt (the record `which` reads; integrate.sh
reapplies it harmlessly). docs/ keeps the old names: they are history,
and `which` resolves them.

Integrator only, in its own worktree: a rename touches hundreds of files,
so no agent branch may be open on them. Land with tools/land.sh (the
SHA-1-gated build is the proof: names do not change code), then delete
build/asm_ref in the main checkout so `match.py asm` regenerates it with
the new names. Run `sh tools/selftest.sh` after applying (and read
its exit status): a unit test that looks a renamed symbol up by its old
name fails there, not in the build.
"""
from __future__ import annotations
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from match import ROOT, module_dirs  # noqa: E402

IDENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
KEYWORDS = set("""auto break case char const continue default do double else enum
extern float for goto if inline int long register return short signed sizeof
static struct switch typedef union unsigned void volatile while asm""".split())
RENAMES = ROOT / "tools" / "renames.txt"
EXTRA = ["tools/asm_functions.txt", "tools/compiler_overrides.txt"]
WORD = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")


def read_pairs(path: Path) -> list[tuple[str, str]]:
    pairs = []
    for line in path.read_text().splitlines():
        line = line.split("#")[0].rstrip()
        if not line.strip():
            continue
        cols = line.split("\t")
        if len(cols) >= 4 and cols[3].strip() in ("keep", "fix", "drop"):
            if cols[3].strip() != "drop" and cols[2].strip():
                pairs.append((cols[1].strip(), cols[2].strip()))
            continue
        parts = line.split()
        if len(parts) == 2:
            pairs.append((parts[0], parts[1]))
        else:
            sys.exit(f"cannot read line: {line!r}")
    return pairs


def symbol_names() -> dict[str, str]:
    """symbol name -> module, from every symbols.txt."""
    out = {}
    for mod, d in module_dirs():
        f = d / "symbols.txt"
        if f.exists():
            for line in f.read_text().splitlines():
                if line and not line[0].isspace():
                    out.setdefault(line.split()[0], mod)
    return out


def tree_files() -> list[Path]:
    files = [p for p in (ROOT / "config").rglob("*.txt")]
    files += [p for p in (ROOT / "src").rglob("*") if p.suffix in (".c", ".h", ".s")]
    files += [p for p in (ROOT / "include").rglob("*.h")]
    files += [ROOT / e for e in EXTRA if (ROOT / e).exists()]
    return files


def source_words() -> set[str]:
    words = set()
    for base in ("src", "include"):
        for p in (ROOT / base).rglob("*"):
            if p.suffix in (".c", ".h", ".s"):
                words.update(WORD.findall(p.read_text(errors="replace")))
    return words


def source_plan(pairs: list[tuple[str, str]]) -> tuple[list[tuple[Path, Path]], dict[str, str]]:
    """Preflight the same all-suffix moves apply executes, before any writes."""
    occupied = {}
    objects = {}
    for path in sorted((ROOT / "src").rglob("*")):
        occupied.setdefault(str(path).casefold(), []).append(path)
        if path.is_file() and path.suffix in (".c", ".s"):
            objects.setdefault(str(path.with_suffix(".o")).casefold(), set()).add(
                path.name.split(".")[0])
    moves, bad = [], {}
    for old, new in pairs:
        proposed = [(src, src.with_name(new + src.name[len(old):]))
                    for src in sorted((ROOT / "src").glob(f"*/{old}.*"))]
        why = None
        for src, dst in proposed:
            others = [p for p in occupied.get(str(dst).casefold(), []) if p != src]
            if others:
                why = f"NEW source path collides with {others[0].relative_to(ROOT)} (ignoring case)"
                break
            if src.is_file() and src.suffix in (".c", ".s"):
                obj = dst.with_suffix(".o")
                owners = objects.get(str(obj).casefold(), set()) - {old}
                if owners:
                    why = f"NEW object path {obj.relative_to(ROOT)} collides with {sorted(owners)[0]} (ignoring case)"
                    break
        if why:
            bad[old] = why
            continue
        moves.extend(proposed)
        for src, dst in proposed:
            occupied.setdefault(str(dst).casefold(), []).append(src)
            if src.is_file() and src.suffix in (".c", ".s"):
                objects.setdefault(str(dst.with_suffix(".o")).casefold(), set()).add(old)
    return moves, bad


def validate(pairs: list[tuple[str, str]]) -> tuple[list[tuple[str, str]], list[str]]:
    syms = symbol_names()
    words = source_words()
    good, bad, seen_old, seen_new = [], [], set(), set()
    for old, new in pairs:
        why = None
        if old == new:
            why = "same name"
        elif old not in syms:
            why = "OLD is not a symbol"
        elif old in seen_old:
            why = "OLD listed twice"
        elif not IDENT.match(new) or new in KEYWORDS:
            why = "NEW is not a usable C identifier"
        elif new in syms:
            why = "NEW is already a symbol"
        elif new in seen_new:
            why = "NEW is used by an earlier pair"
        elif new in words:
            why = "NEW already occurs as a word in src/ or include/"
        if why:
            bad.append(f"{old} -> {new}: {why}")
        else:
            good.append((old, new))
            seen_old.add(old)
            seen_new.add(new)
    _, collisions = source_plan(good)
    for old, new in good:
        if old in collisions:
            bad.append(f"{old} -> {new}: {collisions[old]}")
    good = [(old, new) for old, new in good if old not in collisions]
    return good, bad


def apply(pairs: list[tuple[str, str]]) -> None:
    moves, collisions = source_plan(pairs)
    if collisions:
        raise ValueError("source rename collision: " + "; ".join(
            f"{old}: {why}" for old, why in collisions.items()))
    table = dict(pairs)
    pat = re.compile(r"\b(" + "|".join(re.escape(o) for o in sorted(table, key=len, reverse=True)) + r")\b")
    changed = 0
    for p in tree_files():
        text = p.read_text(errors="surrogateescape")
        new = pat.sub(lambda m: table[m.group(1)], text)
        if new != text:
            p.write_text(new, errors="surrogateescape")
            changed += 1
    moved = 0
    for src, dst in moves:
        subprocess.run(["git", "mv", str(src), str(dst)], cwd=ROOT, check=True)
        moved += 1
    text = RENAMES.read_text()
    if text and not text.endswith("\n"):
        text += "\n"
    RENAMES.write_text(text + "".join(f"{o} {n}\n" for o, n in pairs))
    print(f"renamed {len(pairs)} symbols: {changed} files rewritten, {moved} source files moved")
    print("next: commit, land with tools/land.sh, then delete build/asm_ref in the main checkout")


def which(name: str) -> int:
    rows = [l.split() for l in RENAMES.read_text().splitlines() if len(l.split()) == 2]
    fwd = {o: n for o, n in rows}
    cur, hops = name, 0
    while cur in fwd and hops < 20:
        cur, hops = fwd[cur], hops + 1
    olds = [o for o, n in rows if n == name]
    if hops:
        print(f"{name} is now {cur}")
    if olds:
        print(f"{name} was {', '.join(olds)}")
    if not hops and not olds:
        print(f"{name}: no rename recorded")
        return 1
    return 0


def main() -> int:
    argv = sys.argv[1:]
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0 if argv else 2
    if argv[0] == "which" and len(argv) == 2:
        return which(argv[1])
    if argv[0] in ("check", "apply") and len(argv) >= 2:
        skip = "--skip-bad" in argv
        good, bad = validate(read_pairs(Path(argv[1])))
        for b in bad:
            print("BAD " + b)
        print(f"{len(good)} valid, {len(bad)} refused")
        if argv[0] == "check":
            return 1 if bad else 0
        if bad and not skip:
            return 1
        if good:
            apply(good)
        return 0
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main())
