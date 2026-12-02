# Native port roadmap

Phases run in order; each ends with a test that passes or the phase is not
done. Sizes: S = days, M = weeks, L = months. Status is kept here.

## Phase 0: groundwork (S) -- done 2026-11-28

- Toolchain: SDL3 (Homebrew 3.4.18 present), clang 21, cmake, a venv with
  pycparser under `extern/`; `tools/native/setup.sh` checks all of it.
- Census tool `tools/native/census.py`: compiles every delinked source for
  armv5te and arm64 (syntax only) and reports errors by kind.
  First run (2026-11-28, before any rewrite): armv5te 0 errors with
  `-fdeclspec` and int-conversion/return-mismatch/implicit-declaration
  warnings; arm64 165 errors in 153 files (155 size asserts failing on
  8-byte pointers, 10 non-constant initialisers). Syntax-clean is not
  layout-clean: unasserted structs with pointers move silently.
- Exit: setup and census run from a clean worktree.

## Phase 1: the rewriter (M) -- done 2026-11-29

- Exit: all sources compile; layout census explained; the function table
  covers every function symbol; rewritten game code runs on the window.

Result (`tools/native/prepare.py --objects`, `layouts.py`,
`phase1_test.sh`):
- khdays-port's rewriter on clang (`tools/native/references/`, MIT import
  4a72f00ec, our changes after it). All 6,222 delinked C sources rewrite
  and compile to arm64 objects; no duplicate definitions; the data area
  is empty (every object and static at its DS address).
- Layout census: 14,982 records, 6 differences, all explained. RandState
  and OSi_SetTimer's timer: 64-bit members aligned to 4 by mwcc (RandState's
  .bss is 28 bytes at 0x02126004), 8 by clang's EABI reference, so the
  host (`-fpack-struct=4`) is right. `UiListGridHitGeometryPrefixView.rest`
  (a bit-field nothing reads). Two matcher artifacts (nested unnamed
  records). Register bit-fields checked against the ROM:
  Graphics_ConfigureDisplayLayout's DISPCNT/BGxCNT masks and access widths
  equal clang's layout.
- Function table (`build/native/gen/ds_functions.c`): 7,626 functions,
  7,484 with native code; the 142 without are the assembly routines.
- ABI: narrow parameters/results cross as words with each side's own
  casts; struct-return mismatches (4) adapted; block-ABI functions
  (`references_block_abi.txt`, 24 at 2026-12-01) are entered from the
  table through register-ABI adapters, the variadic-defined ones too since
  2026-12-01 (no function pointer type in the game's C is variadic; 23
  table rows; `sprintf`, renamed `khdays_ds_sprintf`, keeps its block
  entry); `long` is 32 bits; game C-runtime names
  (`memcpy`, `strlen`, ...) renamed so libc keeps its own.
- Per-call-site census (`references_abi_sites.txt`): 838 sites where the C
  leaves a register implicit, classified from the ROM
  (`abi_evidence.py`, `void_results.py`) into the reviewed table
  `tools/native/abi_repairs.tsv`: 120 `entry`, 149 `prev-r0`, 298 reads of
  89 void functions that return their final call's result; 271 sites trap
  with their name if reached (source fixes or review).
- `phase1_test.sh`: every game object linked with the window; the RNG via
  a main RAM mirror, VEC_CrossProduct by reference, FX_Div through the
  divider registers, a function reference, a register write: all pass.
- 110 undefined symbols remain, the Phase 2 work list
  (`build/native/undefined.txt`).

## Phase 2: runtime core and boot (M-L) -- done 2026-11-30

- Window memory and regions, ROM loading (user's ROM, SHA-1), crt0's
  autoload/decompression done natively, overlay loading.
- HAL: C for the 142 assembly routines; contexts (arm64 stack switch),
  IRQ dispatch, wait points, VBlank/timers/alarms, DMA, I/O model.
- ARM7 services: RTC, touch, backup save, card, and timed sound alarms
  for stream buffer refills. Audio output stays silent until Phase 4.
- Headless runner that reads `tools/movies/*.jsonl`.
- Exit passed: the headless smoke replay matched all 32 RAM peeks across
  eight checkpoints, from `boot` through `save_done`. It also wrote the
  cartridge save. See `phase2-ram.md` for the whole-RAM comparison and
  the remaining timing-dependent differences.

## Phase 3: picture (M) -- done 2026-11-30

- CPU reference: 2D describe/compose, per-line state and HBlank handler,
  display capture, 3D geometry engine and software rasterizer.
- SDL3 window, input (keyboard, gamepad, mouse as touch), present via SDL3
  GPU on Metal.
- Exit passed. All 15 checkpoint top screens matched melonDS exactly.
  The bottom screens passed the picture tolerance, with at most 93
  pixels per screen differing by more than eight channel levels
  after one pixel of spatial tolerance in both directions. The title
  comparison aligned the effect animation two counts earlier.
  The Metal window replay reached the forest battle with all 16 peeks
  correct and four screenshots identical to the headless run.
- Started 2026-11-29 (while Phase 2 waited on ABI fixes): VRAM banks as
  shared-memory objects remapped by VRAMCNT (`port/runtime/vram.c`,
  `port/tests/vram_test.sh`); the 2D engines drawn line by line and the 3D
  engine's geometry and rasterizer (`port/runtime/gpu2d.c`, `gpu3d.c`);
  `--shot` and `tools/native/shotdiff.py` to compare frames.
- RGB666 composition keeps the title's 2D screen pixel-identical.
  At an eight-level tolerance, the title's 3D screen went from 10,528
  differing pixels to 3,859. Quantizing Z restored the forest backdrop
  and reduced 3D differences at the same tolerance to 6,842 pixels.
- Window input supports the keyboard, a gamepad and mouse touch. The
  CPU renderers implement HBlank DMA and interrupts, LCDC capture,
  BG and OBJ mosaic, fog, edge marking, shadows and anti-aliasing.
  DS fixed-point clipping and viewport projection and integer texture
  sampling restored the forest and battle-start images to within
  five color levels at the same pixel coordinates.
- Smoke passed 32/32 RAM peeks. Quest passed 37/37 after the replay
  applied its law-change RAM write and the rewriter limited MMIO
  bit-field stores to their register's storage unit.

## Phase 4: sound (M) -- done 2026-11-30

1. ARM7 interpreter running the ROM's sound driver; SPU channels and mixer.
2. Compare the ARM7 driver with khdays-port's `snd7_*`; port or rewrite in
   C; step-equal to stage 1; remove the interpreter.
- Exit passed. The C driver matched all 164,165 event records from
  the interpreted ROM driver across the full smoke replay, including
  startup, FIFO words and replies, and alarm ticks. The stereo PCM was
  byte-identical across 23,524,002 sample pairs. The production WAV and
  all 32 RAM peeks matched with no recorded sound status. The live
  Metal window plays sound through SDL. The interpreter remains in the
  comparison revision and has been removed from the runtime.

## Phase 5: GPU renderer (M) -- done 2026-11-30

- Compose shader (shared with the CPU composer), GPU 3D raster, HD 3D
  resolution; CPU paths kept as checks.
- Exit passed on eight smoke and seven quest captures. The shared Metal
  compositor matched its CPU inputs exactly. The Metal rasterizer stayed
  within two RGB666 levels and the combined 1× images stayed within nine
  RGB888 levels. Two physical-frame captures also exercised all 192 3D
  scanlines in the combined renderer.
- The live window rasters 3D at 512×384 and composes both screens on Metal.
  A 19,700-frame run reached the forest at 59.7 fps and matched all 16
  RAM peeks. The CPU reference remains available for display capture,
  screenshots and verification.

## Phase 6: one screen, level 1 (M) -- done 2026-11-30

- Port the one-screen pass and setting; FFTA2 situation classifier;
  layouts for battle, menus, world map, events, title.
- Exit passed. The full smoke and quest replays exercised 12 named
  layouts with zero unknown scenes and all 69 RAM peeks matching.
  Touch uses the same fitted rectangles as the renderer. The live
  Metal window switched through boot, title, events and name entry.
  The app defaults to the stacked DS layout and offers the one-screen
  layout as a setting.

## Phase 7: widescreen, level 2 (M) -- done 2026-11-30

- Hook the battle projection to 16:9; find and widen culling; HUD panel
  placement and integer scaling.
- Exit passed. The first quest battle played through the law violation
  and privilege loss in a 1024×576 battle view with the HUD at integer
  scale. The last capture admitted 24 additional terrain bounds and
  drew 4,050 pixels of actor polygon 7 outside the DS viewport.
- The full smoke and quest replays passed all 69 RAM peeks and all 15
  Metal checks. Their DS screenshots were byte-identical to Phase 6.
  The live widescreen forest run matched all 16 RAM peeks at 59.6 fps.

## Phase 8: polish (S-M) -- local app verified, signed download pending

- Save files, settings, controller mapping, app bundle with a ROM picker.
- The extracted Apple Silicon app reached the title from a blank
  settings directory using the native ROM picker. The archive bundles
  SDL, and the app launches with a system-only PATH. The full packaged
  smoke replay matched all 32 RAM peeks, eight pictures and the 64 KiB
  save byte for byte. Settings and a copied save survived relaunch.
- The package command can submit a Developer ID-signed ZIP to Apple,
  staple the ticket and check the extracted release. Local tests covered
  accepted and rejected service responses.
- Exit pending. Gatekeeper rejected the ad-hoc app. The signed download
  needs a Developer ID Application identity, real notarization and a
  launch check on a fresh Mac with the user's ROM.

## Phase 9: one-screen UI, level 3 (L) -- in progress

- Spec `docs/superpowers/specs/2026-12-01-onescreen-ui-design.md`; plan
  `docs/superpowers/plans/2026-12-01-onescreen-foundation-and-shop.md`.
  `--screens wide` draws a 640x360 canvas from the game's own font, art
  and layouts (read from the ROM at run time) over the widened 3D scene,
  one designed view per scene family; undesigned states fall back to
  the Phase 6/7 layout and are counted.
- Foundation done: ROM reader, font and message tables, UI textures,
  faces, item icons, window skins, DSL layouts, canvas presentation,
  view framework, DS input injection, draw-scope 3D rooms without menus.
- Views on `agent/onescreen` (2026-12-01): shop, auction hall, bazaar,
  auction, story, battle, party, title, name entry, save/load, credits,
  world and area map, clan menu and card, pub, Scion. Undesigned frames
  pass through (`view_scene.c`) and are counted by `--layout-check`.
  Remaining fallbacks and gaps: `docs/sessions/onescreen.md`.
- Exit (per family): `tools/native/onescreen_check.sh` (smoke and quest
  identical in `ds` and `wide`, classifier parity) and
  `tools/native/onescreen_goldens.sh` (whole-RAM parity, expected view per
  check frame, goldens, pointer replays) pass, and the family's fallback
  count is zero on its fixtures.
