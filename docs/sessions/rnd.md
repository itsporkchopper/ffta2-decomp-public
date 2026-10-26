# rnd (tool R&D)

Claude Code session doing tool and skill R&D (skills added 2026-10-26), worktree `../ffta2-decomp-rnd`, branch
`agent/rnd`; lands its own branch with main's land.sh. Findings go in
`docs/research/`. Updated 2026-10-26 17:00.

## Landed (2026-10-26)

- `tools/xray.py` + `tools/xray/hook.c`: mwccarm sp1p5 instrumented (copy
  in `build/xray/`, five redirected calls, objects identical). Register
  allocation per vreg vs the ROM with why, what-ifs (renumber, overlap,
  merge) and source hints; `xray.py sched` explains scheduling against
  the ROM. `brief` prints `xray:` / `sched:` lines.
- search.py: xray mode (decl/order moves from xray what-ifs); type mode
  narrows 32-bit params by default.
- ingest.py merges follow-up reports into the batch-log bullet.
- worktree.sh: trees under `../ffta2-decomp-worktrees.noindex/`.
- search.py mutate: `const` on read-only extern data (one at a time and
  all together).
- Matches: func_ov003_02137538 (xray decl hint), func_ov000_01ffd46c
  (const extern). Improved func_ov012_0213633c 13 -> 2,
  func_ov004_0213aad0 29 -> 22. Field: banjo 986 and 975 via xray, b947
  func_020459b0 via xray sched.
- Notes: `docs/research/` mwcc-regalloc (allocator, numbering, scheduler,
  surveys), spotlight, link-time (negative).

## Evidence

- Ghidra pseudocode of mwccarm.exe: `build/research/ghidra/mwccarm.c`.
- Numbering tests `build/research/vregs/t1-t17.c` (`xr.sh FILE.c`).
- Same-shape survey `build/research/sameshape_xray.tsv`; census
  `build/research/census.tsv`. PPC compiler decomps: `extern/ref/`.

## Next

- Running: search sweep (decl,xray modes) over 189 register/schedule
  drafts (`build/research/sweep_sweepl_a?.tsv`) and `trial.py commute`
  (`build/research/commute_trial.tsv`); improvements go to the
  integrator, who applies and records them.
- `tools/trial.py MUTATION`: cross-draft trials (const, size, fold,
  inline, postinc, commute).
- Done since 15:40: `@N` numbering rule; stack slot rules (locals by
  size class; spill slots by vreg number) and `xray.py slots`; spill code
  listing in `xray.py passes`; alias rules read from the binary.
- Skills: five baselines needed no skill (`docs/research/skills.md`).
- Open: where banjo's half-size alias effect comes from; drafts where no
  single what-if helps (func_0209a46c: a temp must be colored between two
  sweep-2 locals).
- xray hazards for anyone extending it: host calls only in `xray_final`;
  hook data on its own page; the compiler is built per hook hash under
  `build/xray/2.0/sp1p5/<hash>/` (the old shared path stays the pre-15:00
  format for unmerged worktrees).
