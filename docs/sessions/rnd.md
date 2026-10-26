# rnd (tool R&D)

Claude Code session doing tool R&D, worktree `../ffta2-decomp-rnd`, branch
`agent/rnd`; lands its own branch with main's land.sh. Findings go in
`docs/research/`. Updated 2026-10-26 12:50.

## Landed

- `tools/xray.py` + `tools/xray/hook.c`: mwccarm 2.0/sp1p5's own register
  allocation for a draft (patched compiler copy in `build/xray/`), ROM
  register per vreg, why (degree/sweep), what-if renumber/overlap with
  source hints; `brief` prints an `xray:` line for register drafts.
  Notes: `docs/research/mwcc-regalloc.md`.
- search.py type mode narrows 32-bit params by default.
- worktree.sh: new trees under `../ffta2-decomp-worktrees.noindex/`
  (`docs/research/spotlight.md`).
- func_ov012_0213633c 13 -> 2 with xray.

## In progress

- Same-shape survey: xray over the 56 census "same shape" drafts,
  `build/research/ss_a?.tsv` (cols: func, vregs, passes, sim ok, aligned,
  traced, mismatched, best renumber left, best overlap left). Census rows:
  `build/research/census.tsv`.

## Evidence

- Ghidra pseudocode of mwccarm.exe: `build/research/ghidra/mwccarm.c`.
- Numbering tests: `build/research/vregs/t1-t9.c` (`xr.sh FILE.c`).
- PPC compiler decomps (read-only): `extern/ref/`.

## Next

- Integrator items: link time in wibo (file opens), then xray for the
  sp1p6/sp1p2 compilers if a register draft needs them.
- `@N` front-end temporaries: which transformations create them.
