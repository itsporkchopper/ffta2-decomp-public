# rnd (tool R&D)

Claude Code session doing tool and skill R&D in `../ffta2-decomp-rnd`
(`agent/rnd`, landed with land.sh); findings in `docs/research/`. Updated
2026-10-27 07:45.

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

- Census 2026-10-27 (`build/research/census-0127.tsv`): 207 unmatched;
  schedule 76, mixed 52, size 38, registers 37, slots 4.
- No general lever (mwcc-regalloc.md): mutate sweep, signedness and
  prototype trials, type x declaration pairs, grouped extern arrays.
- xray sched: first-schedule trace-back, rank names, propagation pragma;
  search: plain int types, signedness note, grouped extern arrays.
- mwccarm-rnd: items 1-12 done (5 guide cases: 4 matched); item 13 works
  near batch 990 (claimed for it); then 991 or 992 via the integrator.
- xray hook: host calls only in `xray_final`; one build per hook hash.
