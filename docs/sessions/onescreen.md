# onescreen session

`agent/onescreen` (worktree
`../ffta2-decomp-worktrees.noindex/onescreen`, own `build/native`) is the
integration branch of the one-screen UI rework (roadmap Phase 9): `port/ui/`,
the wide-mode hooks in `port/runtime/main.c`, `port/host/display_sdl.c`,
`compose.metal`, `present_metal.c`, `battle_wide*`/`gpu3d.c`, and
`docs/native/views/`. Feature branches `agent/onescreen-{battle,commerce,
party,shell,travel}` (sibling worktrees) merge into it.

State 2026-12-01: rounds one to three landed on main (fd38615fc).

- Spec `docs/superpowers/specs/2026-12-01-onescreen-ui-design.md` (max
  ambition, approved; synthetic RAM-poked fixtures approved).
- Every frame of the smoke and quest movies is a designed view
  (`onescreen_check.sh`: 50001 and 80001 frames, no fallback). Also shop
  (permission page, ability preview, Sell Loot), bazaar, auction rounds 1-3
  and records, party, clan menu, card, Quest List, Primer, pub, Scion, and
  an in-kit settings screen (F1 in --screens wide).
- Kit: device glyph sets, the game's inline button icons in text (not in
  hint labels), eased selection bars (`port/ui/motion.c`; macOS Reduce
  motion or FFTA2_REDUCED_MOTION=1 turns them off).
- Game RAM does not depend on the run mode (`docs/native/design.md`
  Threads), but for bytes the game itself leaves unset: the +6 halfword of
  `gSubOamBuffer` entries (`MenuGraphics_DrawSubSpriteGroup` never sets it;
  quest 59700, entries 12-15), which the goldens note instead of failing.
  Widened culling, the battle routes' stack depth and a stack scrub before
  the UI task were each ruled out as its source.
- Checks: `onescreen_check.sh`, `onescreen_goldens.sh [--update]` (goldens
  gitignored), `port/tests/*_test.sh`, `tools/selftest.sh` (needs
  `tools/bin`; worktrees link the main checkout's).

In progress: `agent/onescreen-travel` (dispatch party, Quest Report grid,
map markers), `agent/onescreen-commerce` (auction prizes list, hall prize
window, lot awards).

Open: airship travel aborts natively (`WorldMap_HandleAirLineMessage`
fills 0x20 bytes into a 0x1e-byte local; the fix belongs in `src/`);
modal fades; replacing `one` mode.
