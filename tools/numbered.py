#!/usr/bin/env python3
"""Numbered names: symbols whose name still carries a number.

    numbered.py scan [--at REV]   every numbered symbol in config/usa/arm9/**/symbols.txt
                                  (at git revision REV, default the worktree): name,
                                  address, module, kind, class, why
    numbered.py check TSV         compare a numbered-names table with the current symbols:
                                  every current numbered symbol must have a row (under its
                                  current name or as a row's new_name), a left row must not
                                  have been renamed since (tools/renames.txt) and needs a
                                  reason, a renamed row's new_name must lead to the row's
                                  current name; prints the totals per class and status

Classes (criterion of the numbered-names table). A name is
split at "_" and CamelCase boundaries; func_/data_/bss_ names are skipped.
  cardinal  a token is a cardinal number word (Zero-Nineteen, Twenty ... Ninety,
            Hundred, Thousand)
  code      no cardinal word, but a value noun (Type Kind Mode Operation Record Bit Flag
            Table State Category Code) directly followed by digits or upper-case hex
  ordinal   neither of those, but a token is an ordinal word (First ... Twentieth,
            Thirtieth ... Ninetieth, Hundredth, Thousandth)

The table has the columns symbol, address, module, kind, class, why, status, new_name,
evidence. status is "renamed" or "left: REASON". symbol is the name the row was
generated under; tools/renames.txt maps it to the current name.
"""
from __future__ import annotations

import argparse
import collections
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

CARDINALS = set(("Zero One Two Three Four Five Six Seven Eight Nine Ten Eleven Twelve "
                 "Thirteen Fourteen Fifteen Sixteen Seventeen Eighteen Nineteen Twenty "
                 "Thirty Forty Fifty Sixty Seventy Eighty Ninety Hundred Thousand").split())
ORDINALS = set(("First Second Third Fourth Fifth Sixth Seventh Eighth Ninth Tenth "
                "Eleventh Twelfth Thirteenth Fourteenth Fifteenth Sixteenth Seventeenth "
                "Eighteenth Nineteenth Twentieth Thirtieth Fortieth Fiftieth Sixtieth "
                "Seventieth Eightieth Ninetieth Hundredth Thousandth").split())
NOUNS = "Type Kind Mode Operation Record Bit Flag Table State Category Code".split()
TOKEN = re.compile(r"[A-Z]+(?=[A-Z][a-z])|[A-Z]?[a-z]+|[A-Z]+|[0-9]+")
CODE = re.compile(r"(?:%s)([0-9A-F]+)(?![a-z])" % "|".join(NOUNS))
ANON = re.compile(r"^(func|data|bss)_")
SYMBOL = re.compile(r"^(\S+) kind:(\w+)\S* addr:(0x[0-9a-f]+)")
COLUMNS = ["symbol", "address", "module", "kind", "class", "why", "status", "new_name", "evidence"]


def tokens(name: str) -> list[str]:
    out = []
    for part in name.split("_"):
        out.extend(TOKEN.findall(part))
    return out


def classify(name: str):
    """(class, why) for a numbered name, or None."""
    if ANON.match(name):
        return None
    toks = tokens(name)
    card = [i for i, t in enumerate(toks) if t in CARDINALS]
    if card:
        return "cardinal", "spells " + "; ".join(
            (toks[i - 1] + " " if i else "") + toks[i] for i in card)
    codes = CODE.findall(name)
    if codes:
        return "code", "code " + "; ".join(codes)
    ords = [i for i, t in enumerate(toks) if t in ORDINALS]
    if ords:
        return "ordinal", "spells " + "; ".join(
            (toks[i - 1] + " " if i else "") + toks[i] for i in ords)
    return None


def symbol_files(rev: str | None) -> list[tuple[str, str]]:
    """(module, text) of every symbols.txt, from the worktree or a revision."""
    if rev is None:
        paths = sorted((ROOT / "config/usa/arm9").rglob("symbols.txt"))
        return [(_module(p.relative_to(ROOT).as_posix()), p.read_text()) for p in paths]
    names = subprocess.run(["git", "-C", str(ROOT), "ls-tree", "-r", "--name-only", rev,
                            "config/usa/arm9"], capture_output=True, text=True,
                           check=True).stdout.split()
    out = []
    for n in sorted(x for x in names if x.endswith("/symbols.txt")):
        text = subprocess.run(["git", "-C", str(ROOT), "show", f"{rev}:{n}"],
                              capture_output=True, text=True, check=True).stdout
        out.append((_module(n), text))
    return out


def _module(path: str) -> str:
    parent = path.split("/")[-2]
    return "main" if parent == "arm9" else parent


def scan(files) -> list[tuple[str, str, str, str, str, str]]:
    rows = []
    for module, text in files:
        for line in text.splitlines():
            m = SYMBOL.match(line)
            if not m:
                continue
            c = classify(m.group(1))
            if c:
                rows.append((m.group(1), m.group(3), module, m.group(2), c[0], c[1]))
    return rows


def read_renames(text: str) -> dict[str, str]:
    out = {}
    for line in text.splitlines():
        parts = line.split()
        if len(parts) == 2:
            out[parts[0]] = parts[1]
    return out


def current_name(name: str, renames: dict[str, str]) -> str:
    seen = set()
    while name in renames and name not in seen:
        seen.add(name)
        name = renames[name]
    return name


def read_table(text: str) -> list[dict[str, str]]:
    rows, header = [], None
    for line in text.splitlines():
        if line.startswith("#") or not line.strip():
            continue
        cols = line.split("\t")
        if header is None:
            header = cols
            continue
        rows.append(dict(zip(header, cols + [""] * (len(header) - len(cols)))))
    return rows


def check(rows, current_rows, renames) -> tuple[list[str], dict]:
    """Problems and totals. current_rows: scan() of the present symbols."""
    present = {r[0] for r in current_rows}
    covered = set()
    problems = []
    totals = collections.Counter()
    for row in rows:
        status = row["status"].split(":")[0].strip()
        if status not in ("renamed", "left"):
            problems.append(f"{row['symbol']}: status must be renamed or left: {row['status']!r}")
            continue
        if status == "left" and not row["status"][len("left"):].lstrip(": ").strip():
            problems.append(f"{row['symbol']}: a left row needs a reason")
        now = current_name(row["symbol"], renames)
        if status == "renamed":
            new = row["new_name"]
            if not new:
                problems.append(f"{row['symbol']}: renamed row without new_name")
            elif current_name(new, renames) != now:
                problems.append(f"{row['symbol']}: new_name {new} is not its current name {now}")
        elif now != row["symbol"]:
            problems.append(f"{row['symbol']}: left, but renamed since to {now}")
        covered.add(now)
        totals[(row["class"], status)] += 1
    for name in sorted(present - covered):
        problems.append(f"{name}: numbered symbol without a row")
    return problems, totals


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd")
    p = sub.add_parser("scan")
    p.add_argument("--at", default=None)
    p = sub.add_parser("check")
    p.add_argument("table", type=Path)
    a = ap.parse_args(argv)
    if a.cmd == "scan":
        for row in scan(symbol_files(a.at)):
            print("\t".join(row))
        return 0
    if a.cmd == "check":
        renames = read_renames((ROOT / "tools/renames.txt").read_text())
        problems, totals = check(read_table(a.table.read_text()), scan(symbol_files(None)), renames)
        for line in problems:
            print("problem: " + line)
        classes = sorted({c for c, _ in totals})
        for c in classes:
            print(f"{c}: {totals[(c, 'renamed')]} renamed, {totals[(c, 'left')]} left, "
                  f"{totals[(c, 'renamed')] + totals[(c, 'left')]} rows")
        print(f"total: {sum(v for (_, s), v in totals.items() if s == 'renamed')} renamed, "
              f"{sum(v for (_, s), v in totals.items() if s == 'left')} left, "
              f"{sum(totals.values())} rows, {len(problems)} problems")
        return 1 if problems else 0
    ap.print_help()
    return 2


if __name__ == "__main__":
    sys.exit(main())
