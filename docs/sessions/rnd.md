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

- mwccarm-rnd task 2: emission table landed (mwccarm-codegen-emission.md,
  linked from mwcc-regalloc.md numbering). Pending from it: the classified
  post-first-schedule insert/delete triggers (58c2 held: load-multiple
  safety-branch fix), and C-source -> ENode operand order (the guide says
  right operand of `+` first). Next: turn the triggers into a brief
  `resched:` prediction.
- Open: a source form numbering a loop counter late (func_020264fc,
  func_020d1020); forcing a reschedule (only mwcc-regalloc.md's copy-table
  forms work). Roles fixed 2026-10-29 (casts, initializer order). Searches
  overrunning `--time` were the Mac asleep: use `caffeinate -is`.
