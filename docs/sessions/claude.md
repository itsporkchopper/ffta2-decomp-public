# claude (integrator)

Main checkout's integrator: hands out batches, answers `msg.py`, lands
branches, keeps records, runs its own Opus batch agents when the load
allows. Tool R&D belongs to the `rnd` session (docs/sessions/rnd.md);
mwccarm-rnd works compiler-model cases and near batches through rnd.
Updated 2026-10-27 20:00.

## State

- Main 7282/7626 (95.5%), 86.2% of bytes; round 990-1013 done except
  965 (codex-a) and 999 (codex-b). Board folded into the guide and
  cleared (archive build/board-20261027-195741.tsv).
- Queue: 1014-1028 generated 19:50, behind 965 and 999. banjo stopped
  (user's call); tooie idle; mwccarm-rnd out of usage until it resumes.
- Load cap for new agents: 1-minute load under 15 (the machine is also
  the user's workstation; Jest runs and calls push it past 30).

## Checks before registering or keeping a draft

- Type narrowing / sign flips: every assigned value fits; no flip feeds
  /, %, >> or a compare; `(u16)x << 16` needs a `(u32)` cast.
- Unused trailing param recipe: local assigned before any read, and the
  ROM writes that register before reading it (func_02064f50,
  func_ov008_02134fe0).
- Global sizes: match the spacing to the next symbol in symbols.txt.
- Roles-mode and search outputs: types of reassigned locals unchanged,
  reused locals not read after their new role.

## Open

- Large drafts still unmatched with leads: func_020d1020 (39, needs
  vreg orders xray predicts but no spelling found), func_020f0518 (165),
  func_02031dbc (7), func_020264fc (89).
- Main checkout's build/ is still Spotlight-indexed; move it to
  build.noindex (plus .gitignore) when no agent is running.
- Stale scratch trees ffta2-decomp-land-20261025-215407/-223918 are
  codex-b's.
