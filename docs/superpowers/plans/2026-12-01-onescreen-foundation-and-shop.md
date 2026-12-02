# One-screen UI: foundation and Shop slice Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** A `--screens wide` mode that draws a 640x360 canvas from the game's own font and art, with the view framework, input injection, fallback and invariant check in place, and the Shop as the first fully designed scene.

**Architecture:** All 2D UI is rasterized on the CPU into a 640x360 RGBA canvas (deterministic, testable headless, byte-exact goldens), uploaded once per presented frame and drawn at an integer scale over an optional GPU 3D backdrop. Game data comes from the user's ROM through a C port of `tools/ffta2fs.py`; the Python tools are the test oracles. Views read game RAM, never write it, and drive the game only with DS input injected at the latch.

**Tech Stack:** C11 (clang, arm64 macOS), SDL3 GPU on Metal, existing `port/` runtime; Python 3.9+ tools as oracles.

**Spec:** `docs/superpowers/specs/2026-12-01-onescreen-ui-design.md`

Later families (Party, Battle HUD, Clan hub, Travel, Story/shell, Bazaar/Auction/Scion, Polish) get one plan each after this one lands, because each starts from an inventory built with this plan's tools.

## Global Constraints

- Canvas 640x360 logical pixels; one DS pixel = one logical pixel; presented at the largest integer scale that fits; remainder filled with the scene backdrop, never black.
- 8-pixel layout grid, 8-pixel outer margin, 4-pixel gutters.
- No edits to `src/` or `config/`. No game art, text or asset bytes in git (do not carry over `port/host/art/shop-summary-plaque.png`).
- No system fonts on screen. Port-only strings live in one flagged table (`port/ui/strings.c`).
- `--screens ds` stays the default; `--screens one` (Phase 6/7) stays untouched; the new mode is `--screens wide`.
- Views never write game RAM and never call game functions that write; DS input only, injected at the input latch and recorded like physical input.
- With `--screens wide`, smoke and quest replays give the same 69 RAM peeks, 15 DS pictures and save bytes as `--screens ds`.
- Tools run on Python 3.9; `sh tools/selftest.sh` before committing `tools/` changes. Commit messages: `port:`, `tools:`, `docs:`; no attribution lines.
- Worktree `/Users/jocole/misc-repos/ffta2-decomp-worktrees.noindex/onescreen`, branch `agent/onescreen`. The ROM is `baserom.nds` (shared via the worktree). The redesign salvage is `/Users/jocole/misc-repos/ffta2-decomp/build/onescreen-salvage/` (`redesign-tracked.patch`, `redesign-untracked.tar`).

## Review Focus

1. Window sizes that are not 16:9 or smaller than 640x360 (half-screen, portrait, 800x600): the canvas must stay whole and centred with a backdrop fill; below 640x360 it scales down by area filtering, never crops. Test in Task 7.
2. Retina windows (pixel size twice the point size): mouse coordinates must be converted to pixels before mapping to the canvas. Test in Task 9.
3. A ROM file missing or truncated in the reader (bad offsets, LZ8 overruns): the reader returns NULL and the view falls back; it never reads past the ROM. Test in Task 2.
4. Scene changes mid-click (press on a shop row, release after the scene changed): the injected input is cancelled, not delivered to the new scene. Test in Task 9.
5. Text longer than its box (long item names, other languages): glyph runs clip to their rectangle and never draw outside. Test in Task 3.

---

### Task 1: Spike — layer lifting (throwaway)

**Files:**
- Create: `build/native/onescreen/spike/` (scratch, not committed)
- Create: `docs/native/onescreen-spike.md` (committed findings, 40 lines at most)

**Interfaces:**
- Produces: findings that set the fallback design: (a) whether engine-B panels lift cleanly by BG layer mask from `gpu2d_compose_frame`; (b) whether top-screen (engine A) window quads are distinguishable from scene 3D by the polygon id carried in `ComposePixel.geometry` bits (see `port/host/display_sdl.c` around the geometry read) or need draw-scope tagging in `port/runtime/gpu3d.c`.

- [ ] **Step 1:** Build the runtime (`sh tools/native/build_runtime.sh`) after `python3 tools/native/prepare.py --objects` if `build/native/obj/objects.txt` is missing.
- [ ] **Step 2:** Run the smoke movie to the shop/clan menu capture frames used by the redesign (`build/native/redesign/stock-panels/*.script` in the redesign worktree), dumping `gpu2d_compose_frame` with a temporary `F dump`-style hook into `build/native/onescreen/spike/`.
- [ ] **Step 3:** Write a scratch C program that renders each BG layer and the OBJ pixel of each engine separately to PNGs; inspect which layers carry window frames, text and wallpaper.
- [ ] **Step 4:** For engine A, histogram polygon ids over the window rectangle versus the scene; record whether the window frame quads have ids distinct from the scene.
- [ ] **Step 5:** Write `docs/native/onescreen-spike.md` with the answer to (a) and (b) and the layer masks per scene seen. Commit: `docs: record one-screen layer lifting spike`.

### Task 2: ROM reader

**Files:**
- Create: `port/ui/romfs.h`, `port/ui/romfs.c`
- Create: `port/tests/romfs_test.c`, `port/tests/romfs_test.sh`, `tools/native/romfs_oracle.py`
- Modify: `tools/native/build_runtime.sh` (compile `port/ui/*.c`, add `-Iport/ui`)

**Interfaces:**
- Consumes: `card_rom(unsigned int *size)` (`port/runtime/card.h`).
- Produces:
  - `int romfs_open(const unsigned char *rom, unsigned int size);` 0 on success.
  - `const unsigned char *romfs_file(const char *path, unsigned int *size);` NitroFS file bytes in the ROM image, or NULL.
  - `unsigned char *romfs_read(const char *path, unsigned int *size);` resolves NitroFS first, then `pc.idx`/`pc.bin` by path hash, decodes LZ8/RL8 as `ffta2fs.py` does; returns a `malloc`ed buffer the caller frees, or NULL.
  - `unsigned char *romfs_pak_entry(const char *idx_path, const char *pak_path, int index, unsigned int *size);` same ownership.
  - `unsigned char *romfs_lz8(const unsigned char *src, unsigned int size, unsigned int *out_size);`

- [ ] **Step 1: Oracle.** `tools/native/romfs_oracle.py ROM OUT.tsv` writes `path<TAB>size<TAB>sha1` for: every NitroFS file, the four `menu/font/*` files, every `menu/dst_bin` texture `ffta2sprite.py` names, and pak entries 0-9 of `face.pak`; uses `tools/ffta2fs.py` classes (`NitroFS`, the pc reader, `Pak`).
- [ ] **Step 2: Failing test.** `romfs_test.c` reads the TSV and the ROM (paths from argv), asserts every row's size and SHA-1 match (`CC_SHA1` from CommonCrypto), and asserts that a ROM truncated to 1 MiB makes `romfs_open` fail or every later read return NULL without crashing (run under `-fsanitize=address`). `romfs_test.sh` runs the oracle then the test; it exits 0 with "skipped: no ROM" when `baserom.nds` is absent.
- [ ] **Step 3:** Run `sh port/tests/romfs_test.sh`; expect link failure (functions undefined).
- [ ] **Step 4:** Implement `romfs.c` from `docs/formats/archive.md` and `compression.md`, mirroring `ffta2fs.py` (`NitroFS._walk`, `hash_path`, the pc bucket walk, `uncompress_lz8`, `uncompress_rl8`). Every offset is bounds-checked against the ROM size.
- [ ] **Step 5:** Run the test; expect all rows PASS and the truncated case PASS under ASan.
- [ ] **Step 6:** Add `port/ui/*.c` and `-Iport/ui` to `build_runtime.sh`; build. Commit: `port: read NitroFS, pc.bin and pak files from the ROM`.

### Task 3: Font and text

**Files:**
- Create: `port/ui/font.h`, `port/ui/font.c`, `port/ui/text.h`, `port/ui/text.c`
- Create: `port/tests/font_test.c`, `port/tests/font_test.sh`, `tools/native/font_oracle.py`

**Interfaces:**
- Consumes: `romfs_read`; `Canvas`, `canvas_*` from Task 4 (font tests link Task 4's canvas; do Task 4 first if run in order — the two are one review unit).
- Produces:
  - `int font_load(void);` loads `menu/font/UseMoji_image.bin`, `FontWidthTable.bin`, `fontpalette.bin` per `docs/formats/font.md`.
  - `int font_glyph_width(unsigned int glyph);`
  - `int font_measure(const unsigned char *encoded, int length);` advance in pixels.
  - `int font_draw(Canvas *canvas, UiRect clip, int x, int y, const unsigned char *encoded, int length, int palette);` returns the advance; never writes outside `clip`.
  - `const unsigned char *text_message(int table, int id, int *length);` encoded bytes from the game's message tables per `docs/formats/text.md` (English).
  - `int text_encode_ascii(const char *ascii, unsigned char *out, int capacity);` for port-only strings, using the character list.

- [ ] **Step 1: Oracle.** `font_oracle.py ROM OUT/` writes each glyph's 16x16 index bitmap and width (from `tools/ffta2font.py` internals) and three rendered messages (`ffta2text.py` decode of known ids) as raw index rasters.
- [ ] **Step 2: Failing tests.** `font_test.c`: every glyph's indices equal the oracle's; widths equal; `font_measure` of the three messages equals the oracle's advance; drawing a message into a 40-pixel clip leaves every pixel outside the clip untouched (canvas pre-filled with a sentinel).
- [ ] **Step 3:** Run; expect failure.
- [ ] **Step 4:** Implement `font.c` (glyph records, blank-row nibbles, 2bpp rows, width index) and `text.c` (table layout, glyph and control-code walk; control codes other than line break are skipped by `font_draw`).
- [ ] **Step 5:** Run; expect PASS. Commit: `port: draw the game's font from the ROM`.

### Task 4: Canvas

**Files:**
- Create: `port/ui/canvas.h`, `port/ui/canvas.c`, `port/tests/canvas_test.c`, `port/tests/canvas_test.sh`

**Interfaces:**
- Produces:
  - `enum { UI_W = 640, UI_H = 360 };`
  - `typedef struct { int x, y, w, h; } UiRect;`
  - `typedef struct { unsigned int px[UI_H][UI_W]; } Canvas;` RGBA8, alpha in the top byte, premultiplied.
  - `typedef struct { int w, h; const unsigned int *px; } UiImage;` RGBA8.
  - `void canvas_clear(Canvas *c, unsigned int rgba);`
  - `void canvas_fill(Canvas *c, UiRect r, unsigned int rgba);` alpha-blended.
  - `void canvas_blit(Canvas *c, UiRect clip, int x, int y, const UiImage *img, UiRect src);`
  - `void canvas_nine(Canvas *c, UiRect dst, const UiImage *img, UiRect src, int border);` corners kept, edges and centre tiled (not stretched).
  - `void canvas_dim(Canvas *c, UiRect r, int alpha);`
  - `int canvas_write_png(const Canvas *c, const char *path);` (zlib, already linked).
  - `unsigned int ui_rgb555(unsigned int bgr555);` DS colour to RGBA8.

- [ ] **Step 1: Failing tests.** Blend arithmetic on known values; `canvas_blit` clips to `clip` and to the canvas; `canvas_nine` on a 24x24 source into 64x40 keeps corners byte-identical and tiles edges with period 8; PNG round-trip size check.
- [ ] **Step 2:** Run; expect failure.
- [ ] **Step 3:** Implement.
- [ ] **Step 4:** Run; expect PASS. Commit: `port: add the 640x360 UI canvas`.

### Task 5: Game art

**Files:**
- Create: `port/ui/art.h`, `port/ui/art.c`, `port/tests/art_test.c`, `port/tests/art_test.sh`, `tools/native/art_oracle.py`

**Interfaces:**
- Consumes: `romfs_read`, `romfs_pak_entry`, `UiImage`.
- Produces:
  - `int art_ui_texture(const char *name, UiImage *out);` a `menu/dst_bin` UI texture as RGBA (`docs/formats/sprites.md` "UI textures by name").
  - `int art_face(int face_id, UiImage *out);` from `face.pak`.
  - `int art_window_skin(int style, UiImage *out, UiRect *src, int *border);` the frame texture `Obj_DrawWindowFrame` (`src/main/Obj_DrawWindowFrame.c`) uses, for `canvas_nine`.
  - Images are cached; callers do not free.

- [ ] **Step 1: Oracle.** `art_oracle.py ROM OUT/` exports, via `tools/ffta2sprite.py`, 5 named dst textures and faces 0-4 as raw RGBA.
- [ ] **Step 2: Failing test.** Byte equality with the oracle for each; `art_window_skin(0, ...)` returns a non-empty image whose `src` lies inside it.
- [ ] **Step 3:** Run; expect failure.
- [ ] **Step 4:** Implement; find the window frame texture by reading `Obj_DrawWindowFrame.c` and the textures it binds (record the finding in a comment with the file:line).
- [ ] **Step 5:** Run; expect PASS. Commit: `port: load UI textures, faces and window frames from the ROM`.

### Task 6: Frame widgets

**Files:**
- Create: `port/ui/widgets.h`, `port/ui/widgets.c`, `port/ui/strings.c`, `port/ui/strings.h`, `port/tests/widgets_test.c`, `port/tests/widgets_test.sh`

**Interfaces:**
- Consumes: canvas, font, text, art.
- Produces:
  - `void ui_panel(Canvas *c, UiRect r, int style);` nine-slice window skin.
  - `void ui_label(Canvas *c, UiRect r, const unsigned char *encoded, int length, int align, int palette);` align: 0 left, 1 centre, 2 right; clipped.
  - `typedef struct { int date_message, place_message; int gil, cp; } StatusInfo;`
  - `void ui_status_strip(Canvas *c, const StatusInfo *s);` the 16-pixel top band.
  - `typedef enum { UI_DEVICE_KEYBOARD, UI_DEVICE_XBOX, UI_DEVICE_PLAYSTATION, UI_DEVICE_SWITCH } UiDevice;`
  - `typedef struct { unsigned int ds_button; int label_message; const char *port_label; } UiHint;` exactly one of `label_message` (>= 0) or `port_label` is used.
  - `int ui_hint_bar(Canvas *c, UiDevice device, const UiHint *hints, int count, UiRect *hit_out);` the 16-pixel bottom band; writes one hit rect per hint; returns the count drawn.
  - `const char *ui_string(int id);` the flagged port-string table.

- [ ] **Step 1: Failing tests.** Hint bar with 4 hints writes 4 non-overlapping hit rects inside y 344..359 and x 8..631; a status strip draws nothing below y 16; panel corners match the skin.
- [ ] **Step 2:** Run; expect failure. **Step 3:** Implement. **Step 4:** Run; expect PASS.
- [ ] **Step 5:** Commit: `port: draw status strip, hint bar and panels in the game's art`.

### Task 7: Wide presentation mode

**Files:**
- Create: `port/ui/present_fit.h`, `port/ui/present_fit.c`, `port/tests/present_fit_test.c` (add to `present_fit_test.sh`)
- Modify: `port/runtime/main.c` (`--screens wide`, `--view-shot FRAME:PATH`), `port/host/display_sdl.c` (canvas texture upload and draw), `port/host/compose.metal` (a `present_canvas` fragment: nearest sampling at integer scale, area filtering below 1x), `port/host/launcher_sdl.c` / settings (`Widescreen` value)

**Interfaces:**
- Produces:
  - `typedef struct { int scale; UiRect area; } UiFit;` scale 0 means "below 1x, area-filtered".
  - `UiFit ui_fit(int window_w, int window_h);` largest integer scale with 640x360 inside the window, centred; scale 0 when smaller than 640x360, then `area` keeps 16:9 and fits.
  - `Canvas *ui_canvas(void);` the frame's canvas, built by Task 8's `ui_frame()` before presentation.
  - `int ui_backdrop_wants_3d(void);` set by the active view; when true the wide 3D is drawn first, filling the window, then the canvas over it.

- [ ] **Step 1: Failing tests.** `ui_fit(1280,720)` = {2, {0,0,1280,720}}; `(1920,1080)` = 3; `(2560,1440)` = 4; `(3840,2160)` = 6; `(1440,900)` = {2, {80,90,1280,720}}; `(800,600)` = {1, {80,120,640,360}}; `(600,400)` = {0, area inside 600x400 with 16:9 ratio, centred}.
- [ ] **Step 2:** Run; fail. **Step 3:** Implement `ui_fit`; wire `--screens wide` (window opens 1280x720), upload `ui_canvas()` each presented frame, draw backdrop (3D or the canvas's own backdrop colour) to the full window then the canvas into `area`; `--view-shot` writes the canvas PNG with `canvas_write_png` at the physical frame, headless (no window needed).
- [ ] **Step 4:** Run tests; launch `build/native/ffta2-native --rom baserom.nds --window --screens wide --frames 600` and confirm it shows the fallback (Task 8) without errors. Commit: `port: present the 640x360 canvas in a wide screens mode`.

### Task 8: Scenes, views and fallback

**Files:**
- Create: `port/ui/scene.h`, `port/ui/scene.c` (salvaged classifier), `port/ui/view.h`, `port/ui/view.c`, `port/ui/view_fallback.c`, `port/ui/lift.h`, `port/ui/lift.c`
- Create: `port/tests/scene_test.c`, `port/tests/lift_test.c`, `port/tests/ui_views_test.sh`
- Modify: `port/runtime/main.c` (`--layout-check` reports fallback frames per sub-state in wide mode)

**Interfaces:**
- Consumes: `gpu2d_compose_frame`, `gpu2d_top_engine()`, `window_host` RAM reads (as `port/runtime/layout_game.c` does), Task 1 findings.
- Produces:
  - `typedef struct { int scene, submode, overlay, event_mode; int family; int substate; } SceneState;` `family` is one of `UI_FAMILY_{SHELL,STORY,TRAVEL,CLAN,PARTY,COMMERCE,BATTLE}`.
  - `SceneState scene_read(void);` from the salvaged `identify`, `event_layout`, `map_layout`, `in_battle`, `in_shop`, `in_bazaar`, `active_list` (redesign `port/runtime/layout_game.c`, in `redesign-tracked.patch`).
  - `typedef struct View { const char *name; int (*match)(const SceneState *); void (*build)(const SceneState *, Canvas *); void (*input)(const SceneState *, const UiEvent *); } View;`
  - `void ui_register_view(const View *v);` `const View *ui_active_view(void);` `void ui_frame(void);` (classify, pick the first matching view or the fallback, build into `ui_canvas()`).
  - `int ui_fallback_frames(int family, int substate);` counter for `--layout-check`.
  - `void lift_layers(Canvas *c, int engine, UiRect src, int x, int y, unsigned int mask);` copies the selected layers (`LIFT_BG0..BG3`, `LIFT_OBJ`, `LIFT_3D`) of one DS screen region at 1:1, transparent elsewhere.

- [ ] **Step 1: Failing tests.** `scene_test.c` feeds RAM fixtures (the globals' addresses and values for title, area map, shop, battle captured with `F dump` from the smoke movie) and asserts `family`; `lift_test.c` builds a synthetic `ComposeFrame` with BG1 opaque red and BG3 opaque blue, lifts `LIFT_BG1` and asserts red where BG1 is set and alpha 0 elsewhere.
- [ ] **Step 2:** Run; fail. **Step 3:** Implement. The fallback view (per `docs/native/onescreen-spike.md`) asks for the 3D backdrop with HUD scope dropped when a map is loaded, draws engine A's HUD-scope geometry and the engine-B screen as 1:1 panels, plus the status strip and a hint bar with the stock buttons. In wide mode `ui_frame()` and the wide list run every VBlank, windowed or headless, and `--layout-check` prints the count of view builds so the invariant check can assert it equals the frame count.
- [ ] **Step 4:** Run tests; run the smoke movie with `--screens wide --layout-check --view-shot` at the 8 smoke shot frames and look at each PNG. Commit: `port: classify scenes and present unknown ones on the canvas`.

### Task 9: Input

**Files:**
- Create: `port/ui/input.h`, `port/ui/input.c`, `port/tests/input_test.c` (in `ui_views_test.sh`)
- Modify: `port/host/display_sdl.c` (route events to `ui_input_*` in wide mode), `port/runtime/main.c` (replay line `F pointer X Y | -` in canvas coordinates)

**Interfaces:**
- Produces:
  - `typedef struct { int kind; float x, y; int button; unsigned int keys; } UiEvent;` kinds: `UI_POINTER_DOWN`, `UI_POINTER_MOVE`, `UI_POINTER_UP`, `UI_KEYS`.
  - `int ui_window_to_canvas(UiFit fit, float pixel_x, float pixel_y, float *cx, float *cy);` input in window pixels (callers convert SDL point coordinates with `SDL_GetWindowPixelDensity`).
  - `void ui_input_event(const UiEvent *e);` hands to the active view; a view requests DS input with:
  - `void ui_inject_touch(int ds_x, int ds_y, int frames);` `void ui_inject_buttons(unsigned int keys, int frames);` applied at the next input latch, recorded in the replay log as `touch`/`keys` lines; pending injections are cancelled when `scene_read()`'s `(family, substate)` changes before delivery.

- [ ] **Step 1: Failing tests.** `ui_window_to_canvas` with fit {2,{0,0,1280,720}} maps (2,2)->(1,1); with pixel density 2 (window 1280x720 points, 2560x1440 pixels, fit scale 4) the caller-converted point (640,360) maps to (320,180); a touch injected then a substate change before the latch delivers nothing.
- [ ] **Step 2:** Run; fail. **Step 3:** Implement. **Step 4:** Run; PASS. Commit: `port: route wide-mode input through views as DS input`.

### Task 10: Invariant check

**Files:**
- Create: `tools/native/onescreen_check.sh`
- Modify: `docs/native/handoff.md` (a "Widescreen UI" section with the commands)

**Interfaces:**
- Consumes: `tools/native/run_movie.py` (accepts `--binary`, `--save`; see `docs/native/handoff.md`).

- [ ] **Step 1:** Write the script: run `run_movie.py` for `smoke` and `quest` twice (`--screens ds` and `--screens wide`), collect RAM peeks, DS shots and the save, and fail on any difference; print fallback counts from `--layout-check`.
- [ ] **Step 2:** Run it; expect 69 peeks, 15 pictures and saves identical. Commit: `tools: check the wide UI leaves the game unchanged`.

### Task 11: Shop inventory

**Files:**
- Create: `docs/native/views/shop.md`

- [ ] **Step 1:** Build shop fixtures: copy the redesign's shop/clan-shop scripts and saves into `build/native/onescreen/fixtures/shop/` and list them in `docs/native/onescreen-fixtures.md` (recipe per fixture; synthetic ones marked).
- [ ] **Step 2:** Capture DS shots for every shop sub-state (lobby choice, buy list per category tab, sell list, quantity editor, confirm, insufficient gil, bazaar-ingredient warning, item info sheet) with `--shot`.
- [ ] **Step 3:** Write the inventory table: sub-state | information on top screen | on bottom screen | actions (buttons and touch targets with DS hit rects from `HitRects_FindAt` users) | destination region in the frame (Navigate/Subject/Detail/Hints/Modal). Commit: `docs: inventory the shop screens`.

### Task 12: Shop view

**Files:**
- Create: `port/ui/view_shop.c`, `port/ui/read_shop.h`, `port/ui/read_shop.c`, `port/tests/shop_view_test.c` (in `ui_views_test.sh`), `tools/native/onescreen_goldens.sh`

**Interfaces:**
- Consumes: everything above; the redesign's `hud_read_shop_stock` and `native_hud.c` readers (salvage, audited: any game function they call must be shown write-free, else replaced by RAM reads).
- Produces:
  - `typedef struct { int substate; int tab, cursor, top, count; struct { int item, price, held, rank; } rows[16]; int gil, quantity, total; int item_sheet, warning; } ShopSnapshot;`
  - `int shop_read(ShopSnapshot *s);`
  - `extern const View view_shop;`

- [ ] **Step 1: Failing tests.** From RAM fixtures of the shop sub-states: `shop_read` fields equal the values visible in the DS captures (Task 11 table); the view's build puts every inventory row's element in its region (each region's rect checked for non-backdrop pixels; text rows checked by rendering the expected message into a scratch canvas and comparing the sub-rectangle).
- [ ] **Step 2:** Run; fail. **Step 3:** Implement: Navigate = stock list with category tabs; Subject = item sheet (icon, name, description, stats); Detail = transaction (owned, price, quantity, total, gil after); Modal = quantity and confirm; backdrop = the shop's 3D scene when the spike allows, else its wallpaper; Hints from the inventory. Input: row clicks inject the row's stock touch target; tabs inject L/R; quantity uses Up/Down.
- [ ] **Step 4:** `onescreen_goldens.sh` runs each shop fixture with `--screens wide --view-shot` and compares to `build/native/onescreen/goldens/shop/*.png` (created on first run with `--update`); add pointer replays (`F pointer`) that buy one item and back out, asserting the gil change by RAM peek.
- [ ] **Step 5:** Run tests, goldens and `onescreen_check.sh`; expect PASS and shop fallback count 0. Commit: `port: design the shop for one screen`.

### Task 13: Docs and landing

**Files:**
- Modify: `docs/native/design.md` (menu redesign moves from non-goal to the one-screen UI; link the spec), `docs/native/roadmap.md` (Phase 9: one-screen UI, with this plan's exit test), `docs/sessions/onescreen.md` (session note, 40 lines at most), `docs/HANDOFF.md` untouched (integrator-owned).

- [ ] **Step 1:** Write the docs. **Step 2:** `sh tools/selftest.sh`; PASS. **Step 3:** Commit `docs: describe the one-screen UI foundation`; message `claude` (integrator) to land.

## Execution

Native execution by the integrator session, with fresh Opus subagents for tasks that are independent once Task 4's interfaces exist (2, 3, 5 in parallel), and one whole-branch review on Opus before landing.
