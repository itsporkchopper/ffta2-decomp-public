# Native port design

Status: approved direction (user, 2026-11-28): follow khdays-port's design;
target one 16:9 screen with a widened HD battle view and the DS's 2D UI as
a HUD; first single-screen milestone is layout only.

## Goal

FFTA2 playable natively on macOS arm64 from this repository's C, using the
user's own ROM for data, on one 16:9 window:

1. Layout: both DS screens composed into one 16:9 picture, arranged per
   situation (battle, menus, world map, events).
2. Widescreen: the battle's 3D drawn at the window's resolution with a
   wider camera; the 2D UI drawn over it as pixel-art HUD panels.

Non-goals for now: other platforms (the design should not block Linux or
Windows), wireless play (ov013 is stubbed), HD asset packs, mods.
Redesigning menus (level 3) became Phase 9 on 2026-12-01: every screen
designed for one 16:9 display, in
`docs/superpowers/specs/2026-12-01-onescreen-ui-design.md`.

Anti-goals: anything that edits `src/<module>/` or `config/`, puts game
data in git, or changes the matching ROM.

## What "proven" covers

khdays-port runs Kingdom Hearts 358/2 Days end to end on Windows x64. Its
design is proven there only. For macOS arm64 these parts are new work:

- its rewriter preprocesses with MSVC `cl /E` and models MSVC x64 layout
  (`port/tools/references/{preprocess,layout}.py`);
- its ABI repairs assume Win64 calling conventions and use a Ghidra scan of
  the KH ROM (`port/tools/abi_repair.py`, `port/abi/ghidra_abi.txt`);
- memory, faults, contexts, clock and linking use Win32 APIs and x64 MASM
  (`port/runtime/core/memory.c`, `port/host/app/context_x64.asm`);
- its shaders build to MSL and the SDL3 GPU device accepts it, but only
  Direct3D 12 and Vulkan have run.

## Build: the rewriter

The game's C is compiled for the host after a build-time rewrite into
`build/native/gen/`, as khdays-port does (`port/tools/prepare.py`,
`docs/BUILD.md`). Differences:

- **Inputs come from the build config, not a pinned copy.** The file list
  is each module's `delinks.txt` at build time; symbols and relocations
  come from `config/usa/arm9/**`. `src/` changes daily (grouping, local
  renames), so nothing keys on source text.
- **Overrides are per function, by symbol name.** khdays-port's one-line
  text hooks fail hard when their text moves. Ours replace or wrap a whole
  function (`tools/native/overrides/<Symbol>.c`, or a hook table naming
  the symbol), so a rename by the source-quality passes breaks a hook
  loudly at the symbol lookup, and a local rename does not break it.
- **Preprocess with `clang -E`**, parse with pycparser (as khdays-port),
  in a venv under `extern/` like decomp-permuter's. Python 3.9+.
- **Pointers become 4-byte references** (the DS address, `u32`), deref
  through the window base. Locals, statics and function pointers are
  references too. Rewritten C is compiled by clang for arm64.
- **Layout**: with every pointer 4 bytes, `long` mapped to 32 bits (30 uses
  in `src/`) and enums int-sized, arm64 clang's natural alignment should
  equal the ARM EABI layout mwcc used. The size-asserted headers
  (`include/*.h`) check that; a census of every struct's size and member
  offsets, compiled for armv5te and for the host, checks the rest.
- **ABI repair data from our own tools**, not Ghidra: every source declares
  its callees as `extern`, so a caller-prototype versus definition census
  (clang AST) finds mismatched calls; `tools/match.py args` gives ROM
  argument registers where the C is silent. Variadic calls get the
  4-byte-slot block ABI (Apple arm64 passes variadics on the stack).
- **Hardware registers**: literal `0x04xxxxxx` accesses (at least 80
  files) and registers reached through absolute symbols are rewritten to
  the I/O model (`khdays_io_*` in khdays-port, `port/runtime/core/io.h`).
- **Assembly**: the 142 `.s` routines (`tools/asm_functions.txt`: OS
  context switch, MTX/MI/DC math and copies, IRQ, crt0) get C versions in
  `port/hal/`, as khdays-port's `port/hal/`.
- **Overlays**: all linked into one executable. ov003-ov016 share one
  load address, so calls and function references there go through
  thunks that pick the loaded overlay (khdays-port `prepare.py` overlay
  thunks, `port/runtime/core/overlays.c`).
- **Data**: initialised data is copied from the user's ROM image into the
  DS addresses at boot and on overlay load, and C initialisers the port
  owns are applied over it (`port/runtime/core/data_init.c`). Mach-O
  sections replace MSVC `#pragma section` for the generated tables.

## Where we depart from khdays-port

Improvements made while porting its pipeline (user, 2026-11-28: improve
on it where we can):

- Inputs from `delinks.txt`/`symbols.txt` at build time and overrides by
  symbol, so `src/` can keep moving.
- Registers: volatile and constant-I/O accesses routed by the emitter
  (types known), including computed addresses and register bit-fields,
  instead of a regex pass over the source.
- No plugin routes: direct calls.
- Data from the matching ROM image: no initializer images (our build is
  byte-identical, so the ROM's .data is the initialisers); statics placed
  at their DS addresses from the matching build's objects.
- ABI evidence from our own tools (`match.py args`, ROM asm), per call
  site, into a reviewed table; unprovable sites trap by name.
- Layout census against a DS reference, not only size asserts.

## Runtime

- **Memory**: one reserved window (`mmap` of 4 GB, `PROT_NONE`), DS
  regions committed inside it at their DS addresses: main RAM 4 MB and its
  mirrors (`mach_vm_remap`), ITCM, DTCM, shared/ARM7 WRAM, palettes, VRAM
  banks, OAM, the I/O register model. Faults go to a Mach exception or
  signal handler for diagnostics.
- **Threads**: the SDK scheduler is decompiled C and runs unchanged;
  `OS_SaveContext`/`OS_LoadContext` become cooperative stack switches
  (a small arm64 assembly file in place of `context_x64.asm`). Native
  stacks are rounded up to the host's page size, with a protected page
  below each stack. The pool reuses released stacks of the requested
  size. When the arena has no room for a fresh allocation, it reuses
  the smallest available stack large enough for the request. A task
  releases its native record on return, a terminal yield, or after its
  old coroutine is discarded for restart.
  Host work that differs with the run mode does not run on a game
  context's stack: game code reads locals it never sets
  (`UiWindow_StartChoiceRequest`'s `choiceRow.a` goes into the list
  window), and on a shared stack the bytes it found differed between
  `--screens ds` and `wide`. VBlank work (present, views, captures) and the
  widened polygon pass run through `context_call_apart` on a context whose
  stack is taken from the top of the stack area (so no game context's stack
  moves), and polygon emission's region of the game stack is zeroed after
  each emitting command (`gpu3d.c` scrub_emit_stack). Zeroing every game
  local instead (`-ftrivial-auto-var-init=zero`) was tried and dropped: it
  changed the game's own Scion picture (2026-12-01).
- **Time**: no main loop of our own; the game's `main` runs on a context.
  Time advances at wait points (`OS_Halt`, `SVC_WaitVBlankIntr`, hooked
  spin loops); VBlank, timers and alarms come from the host clock locked
  to the display's refresh (`CVDisplayLink`/`CAMetalDisplayLink` in place
  of DWM). Halt scheduling includes interrupts from cascaded timer overflows.
  Spin waits poll at event boundaries, including timer overflows when the
  CPU can take the interrupt. A poll handles pending sources in priority
  order and defers a reasserted source to the next poll.
  Timer advances compute the overflow count in one step and pass the full
  count through cascaded timers.
  DMA reads use the memory and I/O bus paths and preserve the CPU polling
  counter. Timed card DMA can complete on the same cycle as HBlank.
  Stopping a DMA channel or changing its start mode cancels its queued card
  request. The card data remains available to the CPU.
  With card timing enabled, CPU reads consume words once the data-ready flag
  is set. Early reads return the unavailable value and leave the transfer queued.
  The VBlank callback sees the new scanline and display status. The runtime
  raises the LCD interrupts for that edge after the callback and GPU handoff.
- **Beyond khdays-port: per-line effects and capture.** FFTA2 uses HBlank
  interrupts and per-line register changes (`GX_HBlankIntr`,
  `Graphics_ConfigureDualScreenHBlankLayerSplit`,
  `EfxElement_UpdateHBlankWave`) and display capture
  (`DualScreen3D_SetCaptureBlendCoefficients`). khdays-port draws the
  whole frame at VBlank and halts on HBlank DMA. We run the HBlank
  handler per line in the frame description (192 register snapshots
  where a frame changes them) and model capture into VRAM.
- **ARM7 services** answered on the host per PXI tag (khdays-port
  `port/runtime/core/arm7.c`): RTC from the clock, touch from the mouse,
  backup memory to a save file written atomically, card reads from the
  ROM, sound (below), wireless refused.

## Rendering

- 2D: at VBlank (and per line where changed) the display registers, VRAM,
  palettes and OAM are described and composed; one compositor in C shared
  with the GPU shader (khdays-port `port/gfx/{describe.c,compose.h}`,
  `port/shaders/compose2d.hlsl`). The CPU composer is the reference.
- 3D: the DS geometry engine in software in DS fixed point
  (`port/gfx/g3d*`), polygons drawn by the GPU; a software rasterizer as
  the reference.
- Host: SDL3 window, SDL3 GPU on Metal; shaders HLSL -> SPIR-V -> MSL at
  build time (dxc, spirv-cross), committed as generated headers if the
  tools are not installed.

## Sound

Two stages, as khdays-port did:

1. The ROM's own ARM7 sound driver runs in an ARM7 interpreter on a
   thread; the port provides the SPU channels and mixer.
2. The driver rewritten in C (khdays-port `port/sound/snd7_*.c` is the
   starting point if FFTA2's ARM7 carries the same NitroSDK driver:
   unchecked), verified step-for-step against stage 1, then the
   interpreter is removed.

## One screen

- Level 1 ports khdays-port's one-screen pass (`port/gfx/onescreen.h`,
  `port/host/render/onescreen.c`, the `screens = one` setting): shape
  records place rectangles of each DS screen in one 16:9 picture. The
  situations (which layout applies) are FFTA2's own, classified from
  loaded overlays, scene/task state and named globals.
- Level 2 hooks the battle camera's projection (by symbol) to widen the
  view to 16:9 and raises the 3D render resolution; tile and unit culling
  outside the DS view has to be found and widened (unchecked). The 2D
  layers stay at DS pixel size, scaled by whole numbers as HUD panels.

## Verification

- The reference is the original game in claude-2's headless melonDS player
  (`tools/play.py`, `tools/smoke.py`): deterministic, with input movies
  from power-on (`tools/movies/smoke.jsonl`, `quest.jsonl`), golden screen
  hashes and RAM peeks at checkpoints.
- The native build reads the same movies and writes the same checkpoint
  peeks; RAM at each checkpoint is compared with melonDS's (main RAM,
  DTCM, named globals), then screens with a tolerance.
- Per-component: the CPU composer and rasterizer against melonDS
  framebuffers; the C sound driver against the interpreted one.

## Open questions (checked as the roadmap reaches them)

- Is FFTA2's ARM7 sound driver the same as KH Days'? (sound stage 2)
- Do khdays-port's git history and docs keep its removed ARM7/ARM9
  interpreters? (sound stage 1)
- How widespread are caller/definition prototype mismatches?
- Does the battle code cull tiles/units outside the DS view? (level 2)
- Is any action touch-only? (mouse covers it either way)
