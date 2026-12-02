# ui-kit

Branch `agent/ui-kit` (worktree `ffta2-decomp-worktrees.noindex/ui-kit`),
stacked on `agent/onescreen`. Not landed.

## Owns

- `port/kit/`: the standalone UI kit (ROM in, pixels out, 16:9). Guide,
  coverage table and open points: `docs/native/kit.md`.
- `port/tests/kit_*_test.{c,sh}` and `tools/native/kit_*_oracle.py`.
- `tools/native/kit_build.sh` (builds `kit_compose`, `kit_catalog`,
  `kit_preview`) and `tools/native/kit_check.sh` (every kit test, the
  build, every example).
- Additive edits to `port/ui`: `font_palette_count`, `font_palette_colors`,
  `font_draw_colors`; `art_set_language`, `dsl_set_language`,
  `text_set_language` (default stays English).
- `tools/native/build_runtime.sh` compiles `port/kit/*.c` with the runtime.

## State

`sh tools/native/kit_check.sh` is green. Every other `port/tests/*.sh`
passes with the onescreen worktree's fixtures, and the native runtime
builds and links with the kit in it.
`agent/onescreen` is merged in as of 2026-12-02. An audit against its
`port/ui` is recorded in `docs/native/kit.md` ("Against the onescreen
reference").
`sh tools/native/kit_build.sh catalog` writes every picture family to
`build/native/kit/catalog` (game art, gitignored).

## Not done

- No onescreen view uses the kit yet; `port/ui/widgets.c` and the views
  still carry their own copies of some primitives.
- Display instances draw in tree order (the game sorts by depth) and do not draw text bindings.

## Next

- Move one onescreen view (the shop or party list) onto kit calls and
  delete the duplicated helpers it replaces.
- Give the `.tex`, node graphic and cel decoders an independent oracle.
