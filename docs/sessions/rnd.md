# rnd (tool R&D)

Claude Code session doing tool, skill and compiler R&D in `../ffta2-decomp-rnd`
(`agent/rnd`); findings in `docs/research/`. Updated 2026-10-30 03:00.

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

## In progress (2026-10-30)

- mwccarm-rnd: reschedule-cause callbacks (0x5860f0 next). pikmin (6
  Opus lanes, notes in ../mwccarm-decomp-pikmin/notes/): optimization
  levels, backend rules. I land their docs-only commits, run the game-side
  compiles they ask for (neutral fixtures only) and fold rules in.
- xray logs block cuts (L) and coalescing merges (U); pikmin is
  generalising lane 26 for the 6 flagged unmatched drafts. Not ported:
  lane 32's stack-weight and IRO-skip hints.
- Results: game-build-flags.md (rotation off in game code; level 3 breaks
  46/1717 game, 21/814 SDK+itcm; aligned externs in the SDK).
- Open: func_020264fc's late counter. Long searches: `caffeinate -is`.
