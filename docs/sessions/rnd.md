# rnd (tool R&D)

Claude Code session doing tool and skill R&D (skills added 2026-10-26), worktree `../ffta2-decomp-rnd`, branch
`agent/rnd`; lands its own branch with main's land.sh. Findings go in
`docs/research/`. Updated 2026-10-26 18:00.

## Landed (2026-10-26)

- `tools/xray.py` + `tools/xray/hook.c` (instrumented mwccarm: register
  allocation and scheduling against the ROM, what-ifs, `brief` lines);
  search.py xray mode, param narrowing, mutations (const, size, fold,
  inline, commute); `tools/trial.py`; ingest.py merging; worktree.sh
  under `../ffta2-decomp-worktrees.noindex/`.
- Matches: func_ov003_02137538, func_ov000_01ffd46c, func_ov008_02137bdc;
  others via xray in batches 947, 975, 986. Notes in `docs/research/`.

## Evidence

- Ghidra pseudocode of mwccarm.exe: `build/research/ghidra/mwccarm.c`.
- Numbering tests `build/research/vregs/t1-t17.c` (`xr.sh FILE.c`).
- Same-shape survey `build/research/sameshape_xray.tsv`; census
  `build/research/census.tsv`. PPC compiler decomps: `extern/ref/`.

## Next

- Done since 17:00: the decl/xray sweep (5 gains) and the commute and
  swap trials are finished, and their gains were handed to the
  integrator. search.py: moves keep whole statements and treat
  address-taken locals as memory. Commute is in mutate mode except across
  volatile reads. Extern sizing has a floor (constant subscripts, struct
  views via a compiler probe, macros) and flags type/mask bounds. Time
  budgets use time.monotonic.
- `tools/trial.py MUTATION`: cross-draft trials (const, size, fold,
  inline, postinc, swap, commute). Before handing a gain on, check main's
  draft and `claim.py list`.
- Skills: six baselines (A-F) needed no skill (`docs/research/skills.md`).
- Open: where banjo's half-size alias effect comes from; drafts where no
  single what-if helps (func_0209a46c: a temp must be colored between two
  sweep-2 locals).
- Extending xray: host calls only in `xray_final`, hook data on its own
  page, one compiler per hook hash in `build/xray/2.0/sp1p5/<hash>/`.
