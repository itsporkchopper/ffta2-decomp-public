# The UI kit (`port/kit`)

A set of primitives for composing new UIs from the game's own assets. A
ROM file goes in, pixels come out: the kit reads nothing from the running
game and links without the runtime, so the same code runs inside the
native port, in a test, or in a command-line tool.

It sits on the ROM-only part of `port/ui` (`romfs`, `canvas`, `font`,
`text`, `art`, `dsl`, `glyphs`) and adds everything else. Every primitive
takes a canvas, a clip, canvas coordinates and the values that decide its
look (size, palette bank, tint, alpha, flip, scale, tick), so each can be
restyled without touching the kit.

## 16:9

The canvas is 640 x 360. The DS drew on two 256 x 192 screens; no kit
draw call clips to or assumes that size. The tests draw every window,
widget, layout, sub-screen scene, display instance and unit sprite at the
far side of the canvas and require the same pixels as near the origin.

Some art was authored against the DS screen's edges, and drawn raw on a
wide canvas it shows that: a banner's bars end about 350 pixels out and its
words slide in from 256 pixels away, so they would start in mid-canvas; a
sub-screen scene carries filler rows below row 192; a layout's panels sit
at DS-screen positions. `kit_view.h` handles these. It draws the content
as on its own screen, cut at that screen's edges, and places the screen in
any area: 1:1, a whole multiple, contained, stretched, or covering the area
(a banner run edge to edge across the 16:9 canvas).

`kit_screen.h` is what a widescreen composition needs on top of that:

| Need | Call |
|---|---|
| Put a box at a corner, edge or the centre | `kit_place`, `KIT_AT_*` |
| Fit 4:3 art into a 16:9 area | `kit_fit` (contain, cover, stretch, whole multiples) |
| A game-shaped screen somewhere on the canvas | `kit_ds_screen`, `kit_ds_pair` |
| Game-shaped content (banner, scene, layout) fitted into an area | `kit_view`, `kit_view_display`, `kit_view_scene`, `kit_view_layout` |
| Columns, rows, a side panel | `kit_columns`, `kit_rows`, `kit_split` |
| Fill the canvas from small or 4:3 art | `kit_backdrop` (cover, contain, stretch, tile, extend, mirror) |
| The game's window slides from the canvas edge | `kit_slide_in`, `kit_slide_out` |
| 720p, 1080p, 4K output | `kit_output_scale`, `kit_canvas_write_png_scaled` |

Data that is in DS-screen coordinates stays data: layout element
positions, `SubResPos.bin` values, a display instance's game origin
(`KitDisplayInfo.origin_x/y`). The caller chooses where the DS screen's
top-left is (`kit_layout_draw`'s OX, OY) or draws relative to the layout's
own origin (`kit_layout_draw_at`).

## Modules

| Header | What it gives |
|---|---|
| `kit.h` | Open a ROM (`kit_open`), static data by DS address (`kit_static`), language (`kit_set_language`), the UI colour table (`kit_color`) |
| `kit_draw.h` | Blit with tint, alpha, flip and scaling; nine-slice; fills, outlines, gradients, lines; dim and brightness; layers; owned bitmaps; PNG output |
| `kit_screen.h` | The 16:9 helpers above |
| `kit_view.h` | Game-shaped content fitted into a 16:9 area |
| `kit_anim.h` | The game's motion as pure functions of a tick: image wave, transitions and their presets, sequence tweens, window open and close scale, slides, cursor bobs, blink, unit picture frames, fades, counting numbers, key repeat, text reveal |
| `kit_text.h` | Text in the game's font: encoded bytes, messages by id, or markup; palette block or own colours; alignment, wrapping, pages, reveal, shadow, alpha; inline button and icon graphics |
| `kit_window.h` | Window frames in the five styles with palette, vertex colour, alpha and scale; the event message frame; list headers; window titles; choice indicator; "more" marker; scrollbar; screen dim and overlays |
| `kit_layout.h` | The game's 592 UI layouts as editable instances: all four element kinds, visibility groups, number groups, texts, lists with a cell callback, selection and scrollbar, per-element rect, palette, tint, opacity, dimming, width percent, position and size |
| `kit_widgets.h` | Composed pieces: message window with face, text box, list window, gauges (flat and the game's art), numbers from the digit sets, faces, unit pictures, item and status icons, any texture rect, three-slices, cursors and arrows, button glyphs for keyboard and four pad layouts, hint bar, tabs, label and value |
| `kit_assets.h` | Enumeration of every asset: all 178 UI textures with their rect tables and palette banks in any language, `.tex` files, world map areas, node graphics and hidden-node patches, palette files, cel files, digit sets, named icons, status icon table, counts |
| `kit_nc.h` | Sub-screen resources: palettes, characters, tilemaps, sprite lists, composed scenes, `SubResPos.bin` positions, keyed curves, job labels |
| `kit_display.h` | Display instances (`.ebn`/`.obn`): banners, indicators, numeric displays, animated by tick |
| `kit_sprite.h` | Unit sprite sets: frames, palettes, animations with layers, drawing with facing |
| `kit_sound.h` | The menu sound ids by purpose and a hook for the host to play them |
| `kit_scene.h` | A UI as a text file, one primitive per line |
| `kit_template.h` | Scenes filled in from host variables and tick expressions (`$name`, `$(ease(-240, 16, tick, 24))`) |
| `kit_record.h` | Animated PNG output, a frame at a time |
| `kit_theme.h` | One record of style choices (frame style, palette, tint, alpha, font blocks by role, bar and gauge colours) with five presets and constructors that fill the option structs from it |
| `kit_textfit.h` | One line fitted to its box: ellipsis at a glyph boundary, or a marquee that scrolls by the tick |
| `kit_fx.h` | Screen effects: crossfade, wipe, iris and mosaic between two pictures; blur, desaturate, tint, vignette and scanlines on what is drawn; drop shadow and outline for an image; shake and flash |
| `kit_vfx.h` | Visual effects over a composition, all pure functions of the tick: glow, ring, shockwave, turning rays, a blade's slash, a lightning bolt, bloom; a camera (zoom, chromatic aberration, speed lines); nine kinds of particles (sparkle, embers, motes, rain, snow, confetti, heal, burst, dust); pop-up numbers and words |
| `kit_actor.h` | A unit sprite dressed: ground shadow, outline, hit flash, zoom and squash, lift, afterimages, grey (stone) and dissolve, with the motions that drive them (hop along a path, landing squash, hit recoil, bob) |
| `kit_ui.h` | Interaction state with no drawing: input edges and key repeat, menus (keys, pointer, wheel, grids, disabled items), window open and close, tweens, typewriter, counter, modal stack, focus between rects |
| `kit_motion.h` | Keyed motion in a caller-owned store: a value that eases to wherever it is sent, fades, a sliding selection bar, and a reduced-motion switch that makes them jump |
| `kit_paper.h` | A parchment made from the grain of any picture, and a feathered-edge blend of one picture into another |
| `kit_map.h` | Battle-map textures as images: the 89 `MapCtrl.bin` records, their texture and palette tables, and each texture decoded with any palette variant (textures only: no geometry or 3D scene) |
| `kit_event_text.h` | Event-script messages (`event/rom/ev_msg*.pak`) as the same encoded text the kit's text calls draw |
| `kit_worldmap.h` | World-map data: the area under a map position (world and mini maps), and the route graphs (world, ship line, 20 areas) with the game's spline along each route |
| `kit_efx.h` | The pictures inside the game's effect files (.efx): textures, sprite frames cropped from them, OAM sprites and BG3 screens. Pictures only: the effect programs are not run |

## Using it

In C:

```c
#include "kit.h"
#include "kit_screen.h"
#include "kit_widgets.h"

static Canvas canvas;

kit_open("baserom.nds");
UiRect panel = kit_place(200, 120, kit_canvas(), KIT_AT_TOP_RIGHT, 8, 8);
KitFrame frame = kit_frame_default();
frame.title = 2;
kit_frame(&canvas, KIT_ALL, panel, KIT_FRAME_FRAMED, &frame);
KitTextStyle style = kit_text_style(KIT_INK_SELECTED, KIT_CENTER);
kit_text_markup(&canvas, KIT_ALL, kit_frame_content(panel, KIT_FRAME_FRAMED), "Press {A}", &style);
kit_canvas_write_png(&canvas, KIT_ALL, "out.png");
```

Without C, as a scene file (`port/kit/examples/*.kit`; the commands are
listed in `kit_scene.h`):

```
sh tools/native/kit_build.sh
build/native/kit/kit_compose baserom.nds port/kit/examples/widescreen.kit out.png 0 3
```

The last two arguments are the tick and the output scale (3 gives
1920 x 1080).

A scene is also a template: `$name` takes a value from the host (or from a
`name=value` argument of `kit_compose`) and `$(...)` computes a whole
number from the tick, so one file covers every state and every frame
(`lerp`, `ease`, `back`, `ping`, `loop`, `step`, and for motion `wave`,
`hop`, `rand` and `shake`; the list is in `kit_template.h`).
Two more arguments, a frame count and a tick step, write an animated PNG:

```
build/native/kit/kit_compose baserom.nds port/kit/examples/motion.kit out.png 0 2 75 2 name=Adelle gil=1840
build/native/kit/kit_compose baserom.nds port/kit/examples/battle.kit battle.png 0 2 150 2
build/native/kit/kit_compose baserom.nds port/kit/examples/parade.kit parade.png 0 2 120 2 set=8 anim=1
build/native/kit/kit_compose baserom.nds port/kit/examples/themed.kit themed.png 0 2 1 2 theme=dusk
```

A scene reaches every picture family: `image X Y KIND ...` takes UI
textures, menu scenes and sprites, and also `maptex REC TEX [VARIANT]`
(battle-map textures), `efxtex FILE TEX`, `efxsprite FILE SPRITE FRAME`,
`efxoam FILE SPRITE FRAME` and `efxbg FILE INDEX` (effect pictures; FILE is
a file number or the game's path). `text`, `textbox`, `messagebox` and
`dialogue` take `event=FILE:INDEX` or `book=quest|rumor|notice:ENTRY:INDEX`
in place of their text, in the kit's language. Decoded pictures are cached
(32 pictures, 8 MB). `port/kit/examples/title.kit` composes a title screen
from the title effect file's art; its layout is the example's, not the
game's.
Limits: `say` takes no event or book text, `efxsprite` draws the first
record of a frame, and `efxoam` puts the picture's corner at X, Y (the
sprite's origin is not used).

To compose by editing and watching, open a live window (needs SDL3, as
the port does):

```
build/native/kit/kit_preview baserom.nds port/kit/examples/menu.kit
build/native/kit/kit_preview baserom.nds port/kit/examples/command.kit menu_items=5 menu_disabled=0x10
```

The second runs a menu in a window by the game's own rules (`kit_ui.h`:
key repeat, wrap on a fresh press only, confirm refused on a disabled
item, open and close) and gives the scene its state as `menu_*` variables.
It redraws every frame, reads the file again when it changes on disk, and
gives the scene the keys and pointer as variables (`count_v`, `press_a`,
`mouse_x`, ...; the list is at the top of `port/kit/tools/kit_preview.c`),
so a scene file alone can be a working menu. Space pauses, `,` and `.`
step a tick, R restarts, P saves a PNG.

To see everything there is to compose with:

```
sh tools/native/kit_build.sh catalog     # build/native/kit/catalog/index.html
```

The catalog holds game art. It is written under `build/`, which git
ignores; do not commit or publish it.

Inside the native port the kit is compiled with the runtime
(`tools/native/build_runtime.sh`); a view includes the headers and draws on
the shared canvas. For sound, the host calls `kit_sound_set_player` once
with a function that calls the game's `Sound_PlayMenuEffect`.

## Coverage

Counts are what the tests enumerate from the ROM. "Oracle" is an
independent Python decoder the C is compared with.

| Asset or behaviour | Count | Kit | Checked by |
|---|---|---|---|
| Font glyphs and palette blocks | 191 glyphs, 20 blocks | `kit_text.h`, `kit_glyph_image` | `font_test` (oracle), `kit_core_test` |
| Messages | all tables, 4 languages | `kit_text_message`, `{msg:ID}` | `kit_core_test` |
| Inline graphics (buttons, elements, item icons) | 28 | `kit_inline_graphic`, markup tags | `kit_core_test` |
| UI textures | 178 files, 785 bank images, 2874 rects | `kit_texture_*`, `kit_piece`, `art_ui_texture*` | `kit_assets_test` (oracle; pixel-equal with `art_ui_texture`) |
| UI colour table | 54 | `kit_color` | `kit_core_test`, `kit_assets_test` |
| UI layouts | 592 (148 x 4 languages), 10140 elements | `kit_layout.h` | `kit_core_test`: zero failed elements; default draw equals `dsl_draw_image` (itself oracle-checked by `dsl_test`) |
| Window frames | 5 styles | `kit_frame` | `kit_core_test` |
| Message window, titles, indicator, marker, scrollbar | 12 titles | `kit_window.h` | `kit_core_test` |
| Faces | 283 | `kit_face` | `art_test` (oracle), `kit_core_test` |
| Item icons | 768 | `kit_item_icon` | `art_test` (oracle) |
| Menu unit pictures | 261 entries, 1305 images | `kit_unit_picture` | `art_test` (oracle) |
| Status icons | 22 rects, 23 table rows | `kit_status_icon`, `kit_status_icon_for_flag` | `kit_assets_test` |
| Digit sets | 6 | `kit_number`, `kit_digit_image` | `kit_core_test`, `kit_assets_test` |
| Named icons (gauges, cursors, range tiles, marks) | 20 | `kit_icon`, the widget gauges and cursors | `kit_assets_test` |
| Button glyphs | 12 buttons x keyboard and 4 pads | `kit_button`, `kit_hint_bar` | `kit_core_test` |
| Sub-screen scenes | 23 a language, 92 | `kit_nc_scene`, `kit_nc_scene_draw` | `kit_nc_test` (oracle) |
| Sub-screen sprite lists | 7 entries, 1272 lists, 10701 parts | `kit_nc_sprite` | `kit_nc_test` (oracle) |
| Sub-screen positions and curves | 16 sections, 153 keys | `kit_nc_subres_value`, `kit_curve_eval` | `kit_nc_test` (oracle) |
| Job labels | 256 a language | `kit_nc_job_label` | `kit_nc_test` (oracle) |
| Display instances (banners, indicators, numbers) | 12 a language | `kit_display.h`, `kit_view_display` | `kit_display_test` (oracle for English and German; all four languages open), `kit_core_test` |
| Unit sprite sets | 324 sets, 6947 frames, 17642 layers | `kit_sprite.h` | `kit_sprite_test` (oracle) |
| World map areas, node graphics, patches | 20, 138, 13 | `kit_worldmap_area`, `kit_node_gra`, `kit_worldmap_patch` | `kit_assets_test` (own Python reading, not independent) |
| `.tex` and palette files | 35, 11 | `kit_memtex`, `kit_palette_file` | `kit_assets_test` (as above) |
| Cel files | 12 files, 156 frames | `kit_cel` | `kit_assets_test` (as above) |
| Motion | wave, transitions, slides, bobs, fades | `kit_anim.h` | `kit_core_test` |
| Menu sounds | 15 ids | `kit_sound.h` | none (ids from call sites; playing is the host's) |
| 16:9 | every module | `kit_screen.h`, `kit_view.h` | each module's test draws past x 256 and y 192; `kit_core_test` checks every fit of a view |
| Templates and recording | | `kit_template.h`, `kit_record.h` | `kit_template_test` (needs no ROM but for the examples) |
| Themes | 5 presets | `kit_theme.h` | `kit_theme_test`; `build/native/kit/themes.png` shows them side by side |
| Fitted text | | `kit_textfit.h` | `kit_textfit_test` |
| Screen effects | 12 | `kit_fx.h` | `kit_fx_test` (no ROM): ends of each transition, clip and rect bounds over extreme geometry, premultiplied in and out; `build/native/kit/fx.png` |
| Visual effects | 7 lights, 3 camera effects, 9 particle kinds, 4 pop-up kinds | `kit_vfx.h` | `kit_vfx_test`: each is the same for the same tick, stays in its clip and reach, only adds light, ends when its life does; extreme arguments; `build/native/kit/vfx.png` |
| Dressed sprites | | `kit_actor.h` | `kit_vfx_test`: every sprite box in the ROM (all sets, animations, facings) fits the actor's 192 x 192 box; a plain actor is `kit_sprite_draw`'s picture exactly for 100 sets and facings; each dressing changes only what it says (outline leaves the sprite alone, flash keeps its shape, dissolve only removes texels) |
| Interaction state | | `kit_ui.h` | `kit_ui_test`: the game's list, window and message rules cited in the header (wrap only on a fresh press, confirm refused on a disabled item, content only while open) |
| The reference's other pieces | 11 | `kit_motion.h`, `kit_paper.h`; status strip, dialogue with the face beside the box, eye-line face crop and sampled pad-button colours in `kit_widgets.h`; per-glyph text and icon-free labels in `kit_text.h`; soft edge extension in `kit_screen.h`; rebox in `kit_layout.h`; `kit_hit` in `kit_draw.h` | `kit_pieces_test`: soft extension and parchment pixel-identical to a straight port of the reference code; each piece goes red when its feature is removed; `build/native/kit/pieces.png` |
| Battle-map textures | 89 records, 268 textures, 426 texture and variant images | `kit_map.h` | `kit_map_test`: every record field, descriptor and decoded pixel (CRC) against `tools/ffta2map.py`; truncated and corrupted copies |
| Event messages | 1116 files and 23154 messages per language, 4 languages | `kit_event_text.h` | `kit_event_text_test`: every message's length and CRC and each file's count against `tools/ffta2text.py` |
| Quest briefings, rumours, notices | 3 books, 4 languages, 3072 entries | `kit_book_message` in `kit_event_text.h` | `kit_book_text_test`: every entry's count and every message's length and CRC against `tools/ffta2text.py` |
| Unit shadows | 2 files | `kit_cel` (`char/NaShadow.bin`, `char/NaXLShadow.bin`) | `kit_assets_test`, with the other SpriteFrame files |
| A unit's face and menu picture | 113 templates, 163 types | `kit_sprite_unit_art` | `kit_sprite_test`: every record against the oracle; red with a wrong offset |
| Every file the game names | 137 path strings in `src/` | `port/kit/inventory.tsv` | `kit_inventory_test`: no path without a row, no row without a path, each loader's source names its file |
| World-map lookups and routes | 2 lookup maps, 22 route graphs | `kit_worldmap.h` | `kit_worldmap_test`: every field and 21984 spline samples against an independent Python decode; nodes fall in their own areas; truncated and edited copies |
| Effect pictures | 421 files: 2020 textures, 1851 sprites (5193 frame crops), 174 OAM sprites, 192 BG3 screens | `kit_efx.h` | `kit_efx_test` (52188 checks): files, keys, texture fields and every texture's pixels against `tools/ffta2efx.py`; sprite crops, OAM and BG3 against a second decode written for the test; truncated and corrupted copies |
| Files no path list names | 21 UI textures, 18 display files | `kit_texture_at`, `kit_obn_open`, `kit_ebn_open` | `kit_reach_test` |
| The new loaders from a scene | 5 image kinds, 2 text sources | `kit_scene.h` | `kit_compose2_test` (148 checks): each pixel-identical to the direct call; 37 bad lines fail; the picture cache stays in its bounds over 2020 textures; red when the cache does not evict, hit or flush |
| Robustness | | every module | `kit_fuzz_test` (138416 checks, fixed seed): generated, mutated and random scene text over every scene command; every primitive with `INT_MIN`/`INT_MAX` geometry through a small clip, checked for writes outside it; bad indices on every accessor; mutated ROM files; no ROM, truncated and corrupted ROMs; re-opening a ROM |

Run them all, build the tools and render every example with:

```
sh tools/native/kit_check.sh
```

## Not in the kit

| Left out | Why |
|---|---|
| Effect motion (`efx` programs) | The effect files' pictures load (`kit_efx.h`); their programs, a VM of its own, are not run |
| 3D map backdrops, weather | Drawn by the port's 3D renderer from map data |
| World map routes and hit maps | Data, not pictures |
| Sound decoding and playback | The port's sound driver plays; the kit names the ids and calls a hook |
| Rotation and scaling of sub-screen affine sprites and of unit sprites | Parts are drawn untransformed |
| Runtime palette and tilemap patches of sub-screen scenes | Listed per scene in `kit_nc.h`; the kit draws the stored data |

## Every file the game opens

`port/kit/inventory.tsv` lists every file path the game's code names with
what the kit does with it: loaded, partly loaded, not loaded by design
(script programs, audio, game data), or open. `kit_inventory_test` fails
when the code names a path with no row. The 137 path strings in `src/` are
exactly the 137 in the ARM9 and overlay binaries.

Counted from the ROM side: the ROM's own file table (NitroFS) names 19 files, the two archive files, `master/effect_file.bin` and 16 audio
streams, all with inventory rows. `python3 tools/native/kit_rom_census.py` puts
each of the 1285 files of `master/pc.bin` in exactly one class by its
content (the repo's parsers as validators; formats with no signature by
the game's real path plus a layout check) and names the kit loader for the
class. 1284 are classified:

| what | files | kit |
|---|---|---|
| formats the kit decodes (UI textures, `.tex`, palettes, cels, node and patch pictures, icons, display files, layouts, fonts, sprite sets, menu resources, map textures, text tables, world-map data, effect pictures) | 963 | the loader the tool prints for each class |
| audio archives and their containers | 139 | not loaded, by design |
| script programs (.sbn) and script containers | 98 | not loaded, by design |
| weather and backdrop command streams | 75 | not read: they place the weather textures in the 3D scene |
| game-data containers (`sysdata`, `entrydata`) | 4 | the kit reads the `sysdata` tables its loaders need |
| effect keyframe files | 2 | not loaded: no pictures |
| empty files | 3 | nothing to load |
| unidentified (2028 bytes, no path, no reader in `src/`) | 1 | not loaded |

No classified file is a picture or interface format without a kit
decoder. Some files the kit decodes have no name in any list: 21 UI
textures (15 weather textures, `com_key` in three languages, an unused
staff roll page, two unnamed) load through `kit_texture_at`, and 18 display
files no code names (`Title_Engage`, `Title_Free`, `Law_Ihan` without a
language folder) through `kit_obn_open` and `kit_ebn_open` by path
(`kit_reach_test`). Writing the inventory found families the kit could not
reach, now loaded: quest, rumour and notice text, the unit shadows, the
world-map lookup maps and route graphs, and the effect pictures.

Still open or not established:

- `event/shadow_alpha.ntft` and `.ntfp` are named only in an allocation
  table no traced code reads. The names hash to two effect files `kit_efx`
  reads; that they are these files is not established.
- Effect pictures are the stored images. Vertex geometry, record colour,
  blending and the OAM affine matrix are not applied, and which effect
  numbers the game requests is not established.
- The weather textures load, but their placement comes from the command
  streams.
- How an area graph's node positions map onto the area picture.

## Against the onescreen reference

An audit of `agent/onescreen`'s `port/ui` (every function its headers
declare, every asset kind its views load, every reusable piece its views
draw) found a kit path for every ROM asset kind the views load, and eleven
reusable pieces the kit lacked or only partly had; those are now in (the
row "The reference's other pieces" above). What the reference does that the
kit does not, by design:

- It lifts pictures from the running game's frame (`lift_layers`) and reads
  game memory (`textwin_read`, the live brightness and transition state,
  input steering). The kit reads the ROM only.
- Composite screens (`clan_card_draw`, `battle_draw_results`) are views, not
  primitives; they compose from kit calls.

For the pictures the reference lifts, the ROM sources are: the title upper
screen (`kit_nc` scene 15), Item Info (scenes 21 and 22 with sprites 0x2b
and the job labels), the auction hall board (scenes 17 and 18), the story
screens (`cha_make` layouts and textures), the auction field (its `.tex`
files, `auc_auction` layout, palettes and unit sprites) and the territory
map (`mini_map` layouts, textures and `.plt` palettes). The kit scenes named
"auction" and "mini world map" are the sub-screen token screen and the
auction board, not the bidding field or the territory map. The clan menu's wallpaper is on the 3D layer; the menu's
event script requests map 6003, whose one texture (`kit_map_find(6003)`,
`kit_map_texture`) is parchment panels with a winged emblem, but that the
wallpaper is that map's quads is inferred, not traced. The story screens'
narration is in the event messages (`kit_event_text.h`). The title logo,
the Scion screen and the map cursors are effect files. `kit_efx.h` loads
the title's pictures from `effect/common/c_all_title.efx`; which effect
files hold the Scion and cursor pictures is not identified. Motion is not
reproduced. None of the kit's scenes apply the game's run-time
tilemap and palette patches.

Map textures: only the three DS formats the maps use are decoded
(256-colour, A3I5, A5I3); the image holds the rows the game uploads, which
can be fewer than the declared height; per-quad alpha is not applied. Event
entries of type 7 give no messages (what the game shows for them is not
established).

A3I5 alpha is widened two ways: `kit_map` uses the hardware's 5-bit rule,
`kit_efx` and `kit_assets` multiply by 255/7, so middle alphas differ
slightly between them.

Known limits, from the fuzz work: a C caller's `length` and array
arguments are trusted (a length past its buffer, or NULL rows with a
positive count, is not guarded); `kit_gauge` values above 2^32 can
overflow; and after re-opening a different ROM the decoded-art caches keep
the first ROM's content, and each re-open leaks the earlier decoded
pixels. Lists nested in list cells draw four levels deep at most.

The visual effects (`kit_vfx.h`), the sprite dressing and motions
(`kit_actor.h`) and the template functions are the kit's own: the game's
battle effects (its efx scripts) and actor movement are not reproduced.
The themes other than `game` are the kit's own arrangements of the game's
art (a frame style, a tint, font blocks), not looks the game has. The
screen effects are the kit's own too: the DS did its mosaic, brightness and
blending in hardware, and `kit_draw.h` and `kit_anim.h` hold the game's
own versions of those.

## Not established

- Which unit sprite animation id is which action; only 0, 1 and 0x19 (the
  lineup) and the "base" ids 0-5 and 0x11 are known from code.
- Where the game puts a face inside the event message window, and its
  window's y for each placement: `kit_message_window` puts the window at
  its area's top or bottom edge and the face in the 0x40 columns the text
  leaves.
- The meaning of `Sound_PlayMenuExtEffect` and `Sound_PlayMenuHenseiEffect`
  ids (shop and party menus); only `Sound_PlayMenuEffect`'s are named.
- The `.tex`, node graphic, patch and cel decoders have no independent
  oracle: the Python they are compared with was written from the same
  code.
- Display instances: the game sorts a display's nodes by depth; the kit
  draws them in tree order, and the order of equal depths is not known.
  Text bound to a display (the quest title's words) is not drawn, so that
  banner shows its bars only. Indicators are timed at one step a tick; the
  game's variable step is not modelled. The vertex colour formula is the
  DS hardware's as documented, not taken from the game's code.
- Which sprite set a unit uses when the game overrides the default, and
  what cel texture kinds 1 and 2 mean.
- Sub-screen scenes are the stored data: palette and tilemap changes the
  game makes at run time are listed in `kit_nc.h` and not applied.
- Each module's header lists its own open points next to the data they
  concern.
