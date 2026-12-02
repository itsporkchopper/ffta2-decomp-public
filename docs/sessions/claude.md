# claude (integrator)

Main checkout's integrator: lands branches through `tools/land.sh`
(SHA-1 gated, not pushed this round), keeps HANDOFF and the records,
runs its own agents (Opus; Fable only when the user says so in that
session). Updated 2026-11-29; paused at the user's request.

## State

- All functions match; main is not pushed (origin is far behind).
- 2026-11-29 round: shared types instead of local views and raw offsets.
  My agents' notes are `docs/sessions/{objwin,actlist,vmstate,vmuse,
  vmapi,menugrid,uilist,flowchoice,ov012,mwkinds}.md`; all landed, their
  worktrees removed. claude-2 typed save data, efx, unit AI, auction
  sprites and is on the ov011 party menu (`include/party_menu.h`);
  claude-3 runs naming/parameter passes and holds files for typing
  agents, plus an adoption pass for `build/claude-mwkinds-adoption.txt`.
- citecheck covers formats, mechanics, research, include/*.h and
  tools/*.py; `--strict` is 0 drifted on main, with hand-checked findings
  in `tools/citecheck_accepted.tsv` (`--accept`).

## Checks before landing someone else's branch

- `config/` changes only through tools (`match.py`, `rename.py`,
  `code_load.py`, `bss_size.py` with its replay line in the commit).
- Scope: `git log --no-merges --name-only main..BRANCH -- src` against
  the held candidate list (a plain `main...BRANCH` diff lists merged
  files when the branch has several merge bases).
- After landing: `sh tools/checkall.sh`, `citecheck.py --strict`.

## Open

- citecheck does not check bare `:N` continuations that follow a
  citation in prose ("released :97-99"); `--continuations` only reports.
- Deferred retypes: menu_widget_grid.h child pointers and
  menu_widget_flow.h host fields could take the menu_widget_kinds.h
  types (mwkinds note); battle_context.h `BattleCalcRuntime.vm` is
  still `void *`.
- Who writes saved byte 370 (current law); numbered names: 459 of 618
  left with reasons.
