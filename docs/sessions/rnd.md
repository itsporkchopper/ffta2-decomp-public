# rnd (tool R&D)

Claude Code session doing tool and skill R&D in `../ffta2-decomp-rnd`
(`agent/rnd`, landed with land.sh); findings in `docs/research/`. Updated
2026-10-28 00:30.

## Owns

- Matching tools: `tools/xray.py` + `tools/xray/hook.c` (instrumented
  mwccarm), `tools/trial.py`, search.py's xray mode and mutations (const,
  size, fold, inline, commute, reassoc, toptest; swap/postinc trial-only).
- Coordination of the Codex session `mwccarm-rnd`: it decompiles mwccarm
  sp1p5 (plan: `docs/research/mwccarm-decomp.md`) in the local-only repo
  `~/misc-repos/mwccarm-decomp`; rnd queues its work, lands its docs-only
  branch and turns results into tools and recipes.

## State

- Mutations must keep the program's meaning: fold, inline and const now
  check C types, volatile and writes across `src/` (`search.py CTypes`,
  `data_section`, `files_mentioning`).
- mwccarm-rnd results so far: the global alias size threshold (2b + w),
  the opt_* gates, live-range splitting and numbering
  (`mwccarm-lifetimes.md`), spill tie-breaks, x87 precision.
- x87: a 53-bit FPU control word matches func_0201368c's natural switch;
  a full ROM build with it keeps the SHA-1 and all 7246 objects equal
  (`docs/research/mwccarm-x87-precision.md`, `build/research/x87/`). The
  owner approved the switch on 2026-10-26: wibo defaults to 53-bit.

## Running / next

- Also doing mwccarm-rnd's compiler work (it is out of usage). Done:
  if-conversion rule + brief note (mwccarm-if-conversion.md); branch
  layout and scheduler edges measured and closed as small/not the lever
  (mwccarm-decomp.md "Next"); loop-counter CSE copy (mwcc-regalloc.md,
  open: what numbers the ROM's counter late).
- search `--modes roles` (cflow.py): registers sweep 5 gains of 30.
- Next: what code generation emits per statement (first-schedule input).
- xray hook: host calls only in `xray_final`; one build per hook hash.
