# rnd (tool R&D)

Claude Code session doing tool, skill and compiler R&D in `../ffta2-decomp-rnd`
(`agent/rnd`); findings in `docs/research/`. Updated 2026-10-30 01:50.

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

## In progress (resumed 2026-10-30 01:25)

- mwccarm-rnd: non-level options and code-generation flags that differ
  between SDK and game code. pikmin: levels, level-4-only effects,
  rotation (lanes 17-21, 23). Land each docs-only commit they report.
- Level 3 + rotation off: 46 of 1717 game goto drafts break (level-4
  extras act there); game-build-flags.md.
- pikmin leads scored once, all negative (main dc06e2fb): func_020437f0
  level 3 16->16; func_020e91e8 rotation off 16->16; serializeassignments
  off for propagation off on func_ov003_02133ecc 6->50, func_ov003_0213d528
  19->55, func_ov007_0213df34 90->108.
- Open: func_020264fc's late counter. Long searches: `caffeinate -is`.
