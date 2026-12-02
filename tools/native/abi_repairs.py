"""Propose the native port's ABI repairs from the ROM evidence and write
them to tools/native/abi_repairs.tsv, the reviewed table the rewrite reads
(emit.py Index.repairs). Review the diff before committing it.

    python3 tools/native/abi_repairs.py

Inputs: build/native/abi_evidence.tsv (abi_evidence.py) and
build/native/void_results.tsv (void_results.py). Rows:
  site  CALLER  CALLEE  ORDINAL  ACTION
      ACTION is `entry:I,J` (pass the caller's own incoming parameters for the
      missing registers, snapshotted at its entry), `prev-r0` (pass the
      previous call's word result; stops the game if the previous call
      returned none) or `trap` (stops the game naming the site: no proven
      value; fix the source or review the asm)
  tail  FUNCTION  CALLEE
      the void FUNCTION returns CALLEE's result (every ROM return follows
      `bl CALLEE`): callers that read FUNCTION's r0 get it
Only the two provable argument classes are repaired; `clobbered`,
`unknown` and `mixed` sites trap, and so does a `void-result` site whose
callee is not `tail`.
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EVIDENCE = ROOT / "build" / "native" / "abi_evidence.tsv"
VOIDS = ROOT / "build" / "native" / "void_results.tsv"
OUT = ROOT / "tools" / "native" / "abi_repairs.tsv"


def main():
    tails = {}
    for line in VOIDS.read_text().splitlines():
        func, cls, detail = (line.split("\t") + ["", ""])[:3]
        if cls == "tail":
            tails[func] = detail
    rows, counts = [], {}
    for line in EVIDENCE.read_text().splitlines():
        caller, callee, ordinal, problem, cls, detail = (line.split("\t") + [""] * 6)[:6]
        if cls == "flow":
            action = "regs:" + ",".join(d.split(":", 1)[1] for d in detail.split())
        elif problem == "result-of-void":
            action = "tail-ok" if callee in tails else "trap"
        elif cls == "entry":
            action = "entry:" + ",".join(d.split(":")[0][1:] for d in detail.split())
        elif cls == "prev-r0":
            action = "prev-r0"
        elif cls == "global" and len(detail.split()) == 1:
            action = "global:" + detail.split("=", 1)[1]
        elif cls == "deref" and len(detail.split()) == 1:
            action = "deref:" + detail.split("=", 1)[1]
        elif cls == "cond" and len(detail.split()) == 1:
            action = "cond"
        elif cls == "const":
            action = "const:" + ",".join(d.split("=")[1] for d in detail.split())
        else:
            action = "trap"
        key = (problem.split()[0], action.split(":")[0])
        counts[key] = counts.get(key, 0) + 1
        if action != "tail-ok":
            rows.append("site\t%s\t%s\t%s\t%s\n" % (caller, callee, ordinal, action))
    # reviewed overrides (abi_manual.tsv): `plain` drops the site's row
    manual = {}
    for line in (ROOT / "tools" / "native" / "abi_manual.tsv").read_text().splitlines():
        if line.strip() and not line.startswith("#"):
            f = line.split("\t")
            manual[(f[0], f[1], f[2])] = f[3]
    kept, seen = [], set()
    for r in rows:
        f = r.rstrip("\n").split("\t")
        key = (f[1], f[2], f[3])
        seen.add(key)
        if key in manual:
            if manual[key] != "plain":
                kept.append("site\t%s\t%s\t%s\t%s\n" % (key + (manual[key],)))
            continue
        kept.append(r)
    # sites the evidence cannot see: a caller that passes every parameter the
    # callee declares, where the callee forwards an incoming register past
    # them (its own entry repair widens it).
    for key, action in sorted(manual.items()):
        if key not in seen and action != "plain":
            kept.append("site\t%s\t%s\t%s\t%s\n" % (key + (action,)))
    rows = kept
    rows += ["tail\t%s\t%s\n" % kv for kv in sorted(tails.items())]
    OUT.write_text("# tools/native/abi_repairs.py; see its docstring\n" + "".join(sorted(rows)))
    for (problem, action), n in sorted(counts.items()):
        print("%-15s %-8s %d" % (problem, action, n))
    return 0


if __name__ == "__main__":
    sys.exit(main())
