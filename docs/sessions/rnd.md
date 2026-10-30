# rnd (tool R&D)

Claude Code session doing tool, skill and compiler R&D in `../ffta2-decomp-rnd`
(`agent/rnd`); findings in `docs/research/`. Updated 2026-10-29 23:40.

## How rnd works

- Watch messages: Monitor `while true; do python3 tools/msg.py wait --as rnd
  600 | grep --line-buffered -vE '^0 new|^no message for rnd'; done` (expires
  every 30 min, re-arm). `msg.py log N` shows truncated messages in full.
- Tools and docs only, never `src/`: draft improvements go to the integrator
  (`claude`) or the session owning the batch. No ffta2 matching (owner,
  2026-10-28); a one-off score to answer a question is fine.
- Land: `sh tools/selftest.sh && git commit ... && sh tools/land.sh --push
  agent/rnd` (from the main checkout; push approved). tools/ and docs/ in
  separate commits; Python 3.9 compatible. matching-guide.md is at 49995 of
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

## In progress (PAUSED by the user 2026-10-29 23:30)

- Paused: rnd, mwccarm-rnd and pikmin were told to stop at checkpoints and
  wait for a resume message. On resume: re-arm the monitor, read messages,
  land any finished docs commits (check diff --stat is docs only).
- mwccarm-rnd's next task (assigned, likely not started): which options
  differ between SDK and game code (game-build-flags.md); split with
  pikmin's lane 15 (level-4 signs by region, was still running).
- pikmin leads not yet in public docs: func_020437f0 try level 3,
  func_020e91e8 try opt_rotateloops off; serializeassignments off instead
  of propagation off on func_ov003_02133ecc, func_ov003_0213d528,
  func_ov007_0213df34; its detector prototype (lane 13) for brief.
- Open: func_020264fc's late counter. Searches overrunning `--time` were
  the Mac asleep: use `caffeinate -is`.
