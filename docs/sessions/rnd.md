# rnd (tool R&D)

Claude Code session doing tool and skill R&D in `../ffta2-decomp-rnd`
(`agent/rnd`, landed with land.sh); findings in `docs/research/`. Updated
2026-10-26 21:50.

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
- x87: a 53-bit FPU control word matches func_0201368c's natural switch.
  A full ROM build with it keeps the SHA-1 and all 7246 objects equal
  (`docs/research/mwccarm-x87-precision.md`, `build/research/x87/`).
  Switching the toolchain is the owner's decision, not made yet. The
  worktrees `ffta2-decomp-worktrees.noindex/x87-control` and `x87-shim53`
  are kept until then.

## Running / next

- Mutate-mode search sweep over the census's 208 drafts
  (`build/research/msweep.tsv`); gains go to the integrator, or to the
  holder of a claimed batch.
- mwccarm-rnd queue: 2 spill cost and prologue spill placement, 3
  instruction-selection idioms incl. ldm merging, 4 CSE, 5 symbol map.
- Census 21:10: 76 schedule drafts, 61 decided after allocation, 49 with a
  register mismatch; one-sided instruction survey in mwcc-regalloc.md.
- Extending xray: host calls only in `xray_final`, hook data on its own
  page, one compiler per hook hash in `build/xray/2.0/sp1p5/<hash>/`.
