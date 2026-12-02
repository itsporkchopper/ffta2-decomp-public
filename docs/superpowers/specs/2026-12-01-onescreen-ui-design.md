# One-screen UI rework: design

Status: approved by the user 2026-12-01 ("max ambition"). Branch
`agent/onescreen`, worktree `../ffta2-decomp-onescreen`.

## Intent

The user asked for the one-screen mode to be reworked "so that it's like the
game was meant to be single screen from the start", with maximum ambition.
Today's one-screen mode (main, Phases 6-7, plus about 2,200 uncommitted lines
in the paused `widescreen-redesign` worktree) moves crops of the two DS
screens around a 1280x720 canvas. Battles already read well. Menus do not:
panels float on black, the Clan and Talents panels sit on the right of almost
every screen whether or not they are relevant, pixel scales are mixed (1.5x,
2x and 3x on one screen), and the port's own labels use macOS Avenir.

The goal is a game whose every screen was laid out for one 16:9 display: one
pixel grid, one visual language taken from the game's own art, one
information architecture, and full-bleed scenes, with the DS's two-screen
split no longer visible anywhere.

## Goals

1. Every scene the game reaches has a 16:9 view designed for it, drawn on a
   single logical pixel grid in the game's own art and font.
2. One information architecture across scenes (below): the player always
   finds status, the thing being acted on, its details and the available
   controls in the same places.
3. Keyboard, controller and mouse are all first-class. Touch-only DS actions
   have a direct mouse and button equivalent. Button hints follow the device
   in use.
4. The game itself is unchanged: with the new UI on or off, game RAM, saves
   and the DS pictures are identical for the same input.
5. Nothing on screen is ever blank or broken: a state without a designed
   view falls back to its live scene with the DS panels at 1:1 on the same
   grid (section 6).

## Non-goals

- Changing game rules, balance, menu logic or text. (Gameplay options live
  in `codex-gameplay-qol` and stay independent.)
- Platforms other than macOS arm64 (the design must not block them).
- New hand-drawn art or HD asset packs. Everything is drawn from the user's
  ROM at run time, composed in new arrangements.
- Changing the default: the app keeps defaulting to the stacked DS layout
  (`88f1aaca8`); the new UI is the `screens = one` setting.

## Anti-goals (failure even if it works)

- Any edit to `src/` or `config/`, or any change to the matching ROM.
- Game art, text or asset bytes committed to git (this drops the redesign's
  `port/host/art/shop-summary-plaque.png`, which looks derived from game art).
- System fonts or non-game typography on screen.
- Mixed pixel scales, black voids, or panels that are visibly DS screens.
- A native view that changes what the game does (RNG, RAM, timing) compared
  with the same physical input in DS mode.

## Constraints

- Port code only: `port/`, `tools/native/`, `docs/native/`, plus this spec.
  The game's C runs unchanged through the rewriter.
- macOS arm64, SDL3 GPU on Metal, the existing compositor
  (`port/host/display_sdl.c`, `port/host/compose.metal`,
  `port/runtime/gpu_compose.h`).
- Tools run on Python 3.9; `sh tools/selftest.sh` before `tools/` commits.
- Landing goes through the integrator's SHA-1-gated `tools/land.sh`.
- The auction round-end SIGBUS in native `Heap_FreeById`
  (`widescreen-redesign` -> native-port, 2026-11-30 22:19) was fixed on
  2026-12-01 in the rewrite (commit 42442313e, docs/native/views/remaining.md
  section 2): `Auction_FreeSpriteTexture`, defined variadic, was entered
  from the function table as a block-ABI function, so the texture address
  it was called with was read as its argument block.

## Approaches considered

1. **Native UI layer driven by game state (chosen).** The game runs unchanged
   and still draws both DS screens off screen. Each scene gets a native 16:9
   view that reads game state read-only, draws with the game's art from the
   user's ROM, and feeds input back as DS input the game already
   understands. States without a view fall back to layer-lifted crops on
   the same grid. Keeps every existing verification (RAM peeks, DS pictures,
   saves) valid by construction.
2. **Rewrite the game's menus in the port** so the game itself draws for a
   wide screen. Full control, but it changes game behaviour, invalidates the
   replay proof of faithfulness, and must be redone per menu. Rejected.
3. **Better crops only** (layer-lifting, one scale, full-bleed backdrops, no
   new drawing). Cheapest, but panels keep their DS shapes and the
   two-screen split stays visible in what is shown together. Does not meet
   "designed for one screen". Kept only as the fallback inside approach 1.

The user asked for maximum ambition; approach 1 was the assistant's call
(the user gave scope, not method).

## Design

### 1. The grid

One logical canvas of **640x360** pixels. One DS pixel is one logical pixel:
DS-native art (sprites, portraits, icons, glyphs) is never rescaled relative
to anything else. The canvas is presented at an integer scale: 2x at
1280x720, 3x at 1920x1080, 4x at 2560x1440, 6x at 3840x2160. 640x360 is the
only 16:9 size that is integer at all four. Other window sizes use the
largest integer scale that fits and fill the remainder with the scene's
backdrop (never black). 3D (battle, story, town scenes) renders at the
window's native resolution behind the canvas; its zoom is independent of
the UI scale (initially the current widened camera; tunable).

Layout units: an 8-pixel grid, 8-pixel outer margin, 4-pixel gutters,
matching the DS's 8x8 tile metric so lifted game panels align with
native ones.

### 2. The frame (information architecture)

Every non-battle, non-event screen is built from the same regions:

```
+--------------------------------------------------------------+
| STATUS  scene title . date . gil . CP              (16 px)   |
+---------------+------------------------------+---------------+
| NAVIGATE      | SUBJECT                      | DETAIL        |
| lists, menus, | the thing being acted on:    | consequences  |
| tabs (was the | unit, item, quest, map       | of the current|
| touch screen) | (was the top screen)         | choice        |
+---------------+------------------------------+---------------+
| HINTS  [A] Select  [B] Back  [X] ...   (device glyphs, 16 px)|
+--------------------------------------------------------------+
```

- **Status strip**: what is true everywhere in this mode (place, calendar,
  gil, CP). The Clan card and Talents appear only on clan screens, not as
  permanent furniture.
- **Navigate**: the interactive list or menu, always left. Keyboard and
  controller focus starts here; the mouse can click any row.
- **Subject**: the selected unit, item, quest or place, centre.
- **Detail**: what the current choice changes (stat deltas, ingredients,
  rewards, requirements), right, updating as the cursor moves.
- **Hints**: the controls that do something now, with glyphs for the active
  device (keyboard, Xbox, PlayStation, Switch). Every hint is clickable.
  Help and Config, which the DS shows as on-screen buttons, live here.
- **Modals** (Yes/No, quantity, confirmations) are centred over a dimmed
  canvas, never inside a panel's corner.
- **Backdrop**: always full-bleed and live: the widened 3D scene where the
  game has one (towns, shops, auction hall, party lineup, battle), otherwise
  the scene's own wallpaper extended to the canvas.

Scene families and their arrangement:

| family | LayoutKinds today | arrangement |
|---|---|---|
| Battle | BATTLE, BATTLE_WIDE, SCION, RESULTS, MINI_MAP | full-bleed battlefield; objective and laws top-left, turn order top-right, active unit bottom-left, commands bottom-right, target card opposite the active unit, forecast centre-bottom, hints bar; results as a centred sheet |
| Story | EVENT, EVENT_WIDE, DUAL_SCREEN_EFFECT | full-bleed scene; dialogue box bottom-centre with portrait beside it; choices inline in the box |
| Travel | WORLD, AREA | full-bleed map; place card (name, description, illustration) right; shortcut list left; status strip |
| Clan hub | CLAN_MENU, QUEST_LIST, (quest report, laws, loot, primer) | frame: menu in Navigate, the list or sheet in Subject, Clan card and Talents in Detail |
| Party | PARTY (roster, equipment, jobs, abilities, learning) | frame: roster rail in Navigate (every member, sprite, job, level); unit sheet in Subject; equipment and abilities in Detail; editors replace Detail with the choice list and show stat deltas live in Subject |
| Commerce | SHOP, BAZAAR, AUCTION, AUCTION_BID | frame: stock or recipes in Navigate; item sheet in Subject; transaction (owned, price, quantity, total, gil after) or ingredients and grades in Detail; auction bidding as its own full-screen arrangement with every clan's lane and tokens visible |
| Shell | BOOT, TITLE, NAME, SAVE, LOADING, CREDITS, MENU | full-bleed; centred content; save slots as a centred list with the slot detail beside it |

The authoritative per-sub-state inventory is the first deliverable of each
scene's work (section 6): every piece of information and every action on
both DS screens in that state, and where it goes in the view. It is built
from paired DS/view captures and the One Screen menu case list
(`docs/native/one-screen-reference.md`, salvaged from the redesign). A view
is not done until every inventory row has a place.

### 3. The UI kit (game art at run time)

New port code, read-only against the ROM:

- **ROM reader**: NitroFS, `pc.idx`/`pc.bin`, pak and LZ8 in C over
  `card_rom()` (`port/runtime/card.c`), following `docs/formats/archive.md`
  and `compression.md`. It allocates on the host, never on the game heap.
  `tools/ffta2fs.py` is the cross-check in a unit test.
- **Font**: glyph images, width table and palettes per
  `docs/formats/font.md`; text encoding and control codes per
  `docs/formats/text.md`. Rendered to a glyph atlas on the GPU.
- **Strings**: the game's message tables. Port-only labels are avoided by
  using glyphs and game words (Help, Config, Confirm, Back exist in the
  game's text); any unavoidable port string lives in one table, flagged.
- **Art**: UI textures (`menu/dst_bin`), `nc.pak` menu resources, faces,
  menu unit images, item and ability icons per `docs/formats/sprites.md`
  and `ebn-obn.md`. Window frames come from the textures the game's own
  frame drawer uses (`src/main/Obj_DrawWindowFrame.c`), drawn as nine-slice
  panels so they can be any size on the grid.
- **Renderer**: a retained draw list on the 640x360 grid (panels, glyph
  runs, images, game-surface crops, highlights) rendered by one Metal pass
  after the 3D and before presentation, replacing the 5-layer
  `ViewComposition` and the CoreText HUD (`port/host/hud_macos.c`, which is
  removed).
- **Motion**: short eased transitions (panel slide, focus move, modal fade)
  in whole logical pixels, never blocking input, off when the user picks
  reduced motion.

### 4. Views

A view is a module per scene family:

- `match(state)`: claims the sub-states it designs for, from the scene
  classifier (salvaged from `port/runtime/layout_game.c`: `identify`,
  `event_layout`, `map_layout`, `in_battle`, `in_shop`, `active_list` and
  friends) plus the state it reads.
- `read(state)`: a plain snapshot struct read from game RAM without calling
  anything that writes (the redesign's `native_hud.c` readers are the model;
  any reader that calls a game function is audited for writes).
- `build(snapshot, draw_list)`: pure layout on the grid.
- `input(event, snapshot)`: turns keyboard, controller and mouse events into
  DS input (section 5).

Views draw game surfaces too where that is the honest choice: the battle
3D, the party lineup's 3D, lifted DS panels whose content is not worth
re-rendering. The test is the frame and the grid, not "no game pixels".

### 5. Input

- Native views drive the game only through input it already understands:
  DS buttons and touch at original DS coordinates, injected at the input
  latch for the frame and recorded into replays exactly like physical input.
- A mouse click on a native row becomes a touch tap on that row's stock hit
  rectangle when the DS screen is touch-driven there, otherwise the button
  presses that move the game's cursor to it. Hover highlights natively and
  does not move the game cursor.
- A direct game call (as the redesign's party click does with
  `MapCursor_SetTilePosition`) is allowed only when no input sequence
  reaches the result; it runs at one fixed point in the frame and is
  written to the replay log as its own line.
- Replays gain a view-coordinate pointer line (640x360 coordinates) so tests
  exercise the real mapping; today's scripted touch is in DS coordinates and
  bypasses `screen_layout_touch`.

### 6. Fallback

A state no view claims is presented by the fallback. The layer spike
(`docs/native/onescreen-spike.md`) showed that 2D layers do not separate
panels from backgrounds (engine A draws its menus in the 3D layer; engine
B shares one BG for frames and wallpaper), but draw scopes do separate
the 3D: the widened 3D list without HUD-scope polygons is the clean room.
So the fallback draws the room full-bleed and the HUD-scope geometry or
the engine-B screen as 1:1 panels over it. `--layout-check` reports every
frame that fell back, by sub-state, so coverage is measured, not guessed.

### 7. Verification

- **Invariant**: smoke and quest replays with `--screens one` produce the
  same RAM peeks (69), DS pictures (15) and save bytes as `--screens ds`.
  This proves the UI is presentation-only.
- **View goldens**: 640x360 captures per fixture state, compared exactly.
- **Pointer tests**: view-coordinate pointer replays for every clickable
  element, checking the game reached the intended state.
- **Inventory tests**: per view, each inventory row maps to a drawn element
  (a test reads the snapshot and checks the draw list contains it).
- **Readers**: unit tests of each snapshot reader against RAM fixtures.
- **Coverage**: `--layout-check` fallback counts over both movies, trending
  to zero across the phases.

### 8. Order of work

0. **Spike (throwaway)**: lift one top-screen window by polygon id/draw
   scope and one bottom-screen panel by BG layer; render one glyph run from
   the ROM font. Decides the fallback design and confirms the kit.
1. **Foundation**: ROM reader, font and text, art loaders, grid renderer,
   view framework, input injection and replay pointer lines, fallback,
   salvage of the classifier, readers and touch inverse from the redesign
   patch (the patch conflicts with main in `compose.metal`,
   `display_sdl.c`, `gpu3d.c`, `main.c` and the build scripts; those parts
   are re-done, not merged).
2. **Vertical slice: Shop** (buy, sell, quantity, item sheet) through
   inventory, view, input, goldens and invariant.
3. **Party**: roster, unit sheet, equipment, jobs, abilities, learning.
4. **Battle HUD**: rebuilt in the kit on the grid.
5. **Clan hub and quests**.
6. **Travel**: world and area maps.
7. **Story and shell**: dialogue, title, name entry, save, loading, credits.
8. **Bazaar, Auction** (after the SIGBUS fix), **Scion, results, mini map**.
9. **Polish**: device glyph sets, motion, reduced motion, settings screen,
   remaining fallback states.

Each phase ends with its invariant, goldens and pointer tests passing and
its fallback count at zero for its family; then it is committed and sent
to the integrator to land.

## Calls made after the builder check (assistant's, correctable)

- **Rollout.** The new UI is a new value of the screens setting
  (`--screens wide`, "Widescreen" in settings) next to the current
  `one`. `one` (main's Phase 6/7 path) stays untouched until `wide`
  covers every family; then `wide` replaces it and the old path is
  deleted. Each phase lands on main live but opt-in, so main always has
  a working one-screen mode. The "LayoutKinds today" table names the
  redesign's kinds; main has the subset in `port/runtime/layout.h`.
- **Lift spike fails.** If top-screen window quads cannot be told apart
  by polygon id or draw scope, phase 1 adds draw-scope tagging for the
  game's window drawers in `gpu3d.c` (the same mechanism battle_wide
  already uses). An unlifted panel is acceptable only as a counted
  fallback, never as a family's finished view.
- **Fixtures.** Save and script fixtures live under gitignored
  `build/native/onescreen/fixtures/` with a committed manifest
  (`docs/native/onescreen-fixtures.md`) giving each one's recipe: the
  movie or replay script that reaches it from a named save. The user
  has no late-game saves and accepts RAM-poked synthetic states
  (2026-12-01). They are used for goldens and pointer tests, marked
  synthetic in the manifest, and never count toward the invariant
  check, which stays on the smoke and quest movies. The redesign's
  fixtures are copied in at phase 1.
- **Gameplay options.** The AppKit options panel is rebuilt as an in-kit
  settings screen in phase 9, in coordination with codex-gameplay-qol
  (they keep the option definitions; the screen reads
  `gameplay_options.def`). Option actions show in Hints only while the
  option is on; their labels go in the flagged port-string table.

## Left to the builder

- Exact panel sizes and positions per view, within the grid and frame.
- The battle camera zoom on the 640x360 canvas.
- How the world map fills 16:9 where the map art ends (the ROM has no art
  beyond the DS map; extending it must use the game's own sea/border
  tiles).
- Reader-by-reader choice of RAM snapshot versus calling a side-effect-free
  game getter.
- Glyph set art for device buttons (drawn from the game's own button icons
  where they exist; otherwise a minimal set in the game's palette, built at
  run time, not committed as images).
