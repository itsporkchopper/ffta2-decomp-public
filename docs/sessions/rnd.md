# rnd (tool R&D)

Claude Code session doing tool, skill and compiler R&D in `../ffta2-decomp-rnd`
(`agent/rnd`); findings in `docs/research/`. Updated 2026-10-30 07:45.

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
  50000 bytes: replace text. `command cat` (cat is bat). `caffeinate -is`.

## Owns

- `tools/xray.py` + `tools/xray/hook.c` (`raw`, `sched`, `whatif`, `slots`;
  `sched_brief` gives brief's `sched:`/`resched:` lines), `tools/cflow.py` and
  search.py's `--modes roles`, xray mode and mutations, `tools/trial.py`.
- Codex session `mwccarm-rnd`: reverse-engineers mwccarm sp1p5 in local-only
  `~/misc-repos/mwccarm-decomp` (never pushed; decompiled source stays
  there). rnd assigns its work by message, checks `git diff --stat
  main...agent/mwccarm-rnd` is docs only, and lands it (and pikmin's).

## In progress (2026-10-30)

- mwccarm-rnd: reschedule-cause callbacks (0x586200 next). pikmin (6
  lanes): register allocation from the compiler side, claude's questions
  first; write-up in research/mwccarm-optimization-level.md. I land their
  docs-only commits and run game-side checks they ask for.
- Guide rounds from pikmin (lanes 49, 72, 93) applied; next round to carry
  lane 98's pressure-mode rule. Guide sits at its 50,000-byte budget.
- xray: L (block cuts) and U (coalescing) records; what-ifs show predicted
  score and a tag (lane 94). Declined: levelsigns port, lane 50/98 hooks.
- From the R&D: func_02025338 and func_020f2d3c matched (claude).
