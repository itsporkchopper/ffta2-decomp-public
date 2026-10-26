# rnd (tool R&D)

Claude Code session doing tool and skill R&D (skills added 2026-10-26), worktree `../ffta2-decomp-rnd`, branch
`agent/rnd`; lands its own branch with main's land.sh. Findings go in
`docs/research/`. Updated 2026-10-26 14:50.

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

- Skills: baselines without a skill first (`docs/research/skills.md`).

- Validate `sched` on the 15 score-2 one-moved-instruction drafts.
- tooie's func_020f0518: a loop counter becomes an `@N` temp when used as
  `i2 + 1U` in a macro; not reproduced in small tests (t15-t17).
- Hazard: host calls from the hook must stay in `xray_final`
  (CreateFileA/WriteFile elsewhere crash inside wibo).
