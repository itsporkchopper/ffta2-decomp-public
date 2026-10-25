"""`match.py diff FUNC [SRC]`: what kind of difference is left.

Compares the two listings `check` prints, line by line (both are laid out by
offset, so this is exact when the sizes match). Each differing line gets a
tag:
  reloc     same text; only the relocation target differs (pool or call order)
  register  same instruction once registers are ignored
  stack     same instruction once [sp, #N] offsets are ignored (spill slots)
  other     anything else
Then one verdict for the function:
  size      sizes differ: structural (missing/extra code); fix that first
  pool      only relocation targets differ
  registers only register choice differs (allocation; see the guide's
            register-swap recipes); prints the ours->ROM register mapping
  slots     stack offsets (and maybe registers) differ: spill slot order
  schedule  the differing lines hold the same instructions in another order
            (with or without register changes): instruction scheduling
  mixed     anything else; per-tag counts and offsets are printed
"""
from __future__ import annotations
import contextlib
import io
import re
from collections import Counter
from pathlib import Path

from match import MWCC_DEFAULT, _norm_insn, check

LINE_RE = re.compile(r"^([! ])\s*([0-9a-f]+) (.*?)\s*\| ?(.*)$")
REG_RE = re.compile(r"\b(r1[0-5]|r[0-9]|sb|sl|fp|ip|lr)\b")
SP_RE = re.compile(r"\[sp, #(0x[0-9a-f]+|\d+)\]|\[sp\]")


def _noreg(s: str) -> str:
    return REG_RE.sub("R", s)


def _nosp(s: str) -> str:
    return SP_RE.sub("[sp, #N]", s)


def classify(func: str, src: Path | None, mwcc: str = MWCC_DEFAULT) -> dict:
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        ok = check(func, src, mwcc)
    out = buf.getvalue()
    if ok:
        return {"verdict": "match"}
    if out.startswith("COMPILE ERROR") or "does not define" in out:
        return {"verdict": "compile-error", "detail": out.splitlines()[:5]}
    res = {"tags": Counter(), "offsets": [], "regmap": Counter(), "relocs": out.count("we point to")}
    m = re.search(r"size (0x[0-9a-f]+) != original (0x[0-9a-f]+)", out)
    if m:
        res["verdict"] = "size"
        res["size"] = (int(m.group(1), 16), int(m.group(2), 16))
    diff_a, diff_b = [], []
    for line in out.splitlines():
        lm = LINE_RE.match(line)
        if not lm or lm.group(1) != "!":
            continue
        off = int(lm.group(2), 16)
        a, b = _norm_insn(lm.group(3).strip()), _norm_insn(lm.group(4).strip())
        res["offsets"].append(off)
        diff_a.append(a)
        diff_b.append(b)
        if a == b:
            tag = "reloc"
        elif _noreg(a) == _noreg(b):
            tag = "register"
            for ra, rb in zip(REG_RE.findall(b), REG_RE.findall(a)):
                if ra != rb:
                    res["regmap"][f"{ra}->{rb}"] += 1
        elif _nosp(_noreg(a)) == _nosp(_noreg(b)):
            tag = "stack"
        else:
            tag = "other"
        res["tags"][tag] += 1
    if "verdict" in res:
        return res
    tags = res["tags"]
    if not tags or set(tags) == {"reloc"}:
        res["verdict"] = "pool"
    elif set(tags) <= {"register", "reloc"}:
        res["verdict"] = "registers"
    elif set(tags) <= {"register", "stack", "reloc"}:
        res["verdict"] = "slots"
    elif Counter(map(_noreg, diff_a)) == Counter(map(_noreg, diff_b)):
        res["verdict"] = "schedule"
    else:
        res["verdict"] = "mixed"
    return res


def _ranges(offs: list[int]) -> str:
    if not offs:
        return "-"
    out, start, prev = [], offs[0], offs[0]
    for o in offs[1:]:
        if o - prev > 4:
            out.append((start, prev))
            start = o
        prev = o
    out.append((start, prev))
    return ", ".join(f"{a:#x}" if a == b else f"{a:#x}-{b:#x}" for a, b in out)


def report(func: str, src: Path | None, mwcc: str = MWCC_DEFAULT):
    r = classify(func, src, mwcc)
    v = r["verdict"]
    if v in ("match", "compile-error"):
        print(v)
        for l in r.get("detail", []):
            print("  " + l)
        return
    tags = ", ".join(f"{k} {n}" for k, n in sorted(r["tags"].items()))
    print(f"{v}: {tags or 'no differing lines'}; relocation mismatches {r['relocs']}")
    if v == "size":
        ours, orig = r["size"]
        print(f"  size {ours:#x} vs original {orig:#x} ({ours - orig:+#x}): structural, fix control flow/calls first")
    if r["regmap"]:
        print("  registers ours->ROM: " + ", ".join(f"{k} x{n}" for k, n in r["regmap"].most_common(8)))
    print(f"  differing offsets: {_ranges(r['offsets'])}")
