# rnd (tool R&D)

Claude Code session doing tool, skill and compiler R&D in `../ffta2-decomp-rnd`
(`agent/rnd`); findings in `docs/research/`. Updated 2026-10-29 15:30.

## How rnd works

- Watch messages: Monitor `while true; do python3 tools/msg.py wait --as rnd
  600 | grep --line-buffered -vE '^0 new|^no message for rnd'; done` (expires
  every 30 min, re-arm). `msg.py log N` shows truncated messages in full.
- Tools and docs only, never `src/`: draft improvements go to the integrator
  (`claude`) or the session owning the batch. No ffta2 matching (owner,
  2026-10-28); a one-off score to answer a question is fine.
- Land: `sh tools/selftest.sh && git commit ... && sh tools/land.sh --push
  agent/rnd` (from the main checkout; push approved). tools/ and docs/ in
  separate commits; Python 3.9 compatible. matching-guide.md is at 49985 of
  50000 bytes: replace text. `cat` is a broken `bat` alias: `command cat`.

## Owns

- `tools/xray.py` + `tools/xray/hook.c` (`raw`, `sched`, `whatif`, `slots`;
  `sched_brief` gives brief's `sched:`/`resched:` lines), `tools/cflow.py` and
  search.py's `--modes roles`, xray mode and mutations, `tools/trial.py`.
- Codex session `mwccarm-rnd`: reverse-engineers mwccarm sp1p5 in local-only
  `~/misc-repos/mwccarm-decomp` (never pushed; decompiled source stays
  there). rnd assigns its work by message, checks `git diff --stat
  main...agent/mwccarm-rnd` is docs only, and lands it. Its handoff: private
  `notes/HANDOFF-mwccarm-rnd.md` (195c35c), public `docs/sessions/mwccarm-rnd.md`.

## In progress

- mwccarm-rnd task 2: per-statement code generation table, and every pcode
  insert/delete after the first schedule (what reschedules a block; 0x587250
  and 0x58c2d0 families in progress). Landed from it: mwccarm-frontend-cse.md,
  mwccarm-constant-registers.md. Next: land its write-up, link it from
  mwcc-regalloc.md, turn it into a brief `resched:` prediction.
- Open: a source form numbering a loop counter late (func_020264fc,
  func_020d1020). Forcing a reschedule: only mwcc-regalloc.md's copy-table
  forms work (none fit func_0204c124).
- Roles fixed 2026-10-29 (casts before pointer arithmetic, initializer
  order; codex-b's reports). Searches overrunning `--time` were the Mac
  sleeping (monotonic clock): run long batches under `caffeinate -is`.
