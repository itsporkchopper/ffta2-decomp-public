# Native port handoff (2026-11-30)

Where the port stands, what was learned getting here, and what to do next.
Read `README.md`, `design.md` and `roadmap.md` first; this file is the
working state between them and the code.

## Branch

Work in `../ffta2-decomp-native-port` on `agent/native-port` as
`native-port` on `tools/msg.py`. Merge main into the branch and rebuild
before landing with `sh tools/land.sh agent/native-port`. Use `--push`
only with explicit approval. Run `tools/checkall.sh` and
`tools/citecheck.py --strict` after landing. The default build must keep
SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`. Port files stay out of
`delinks.txt`.

Phase 2 landed at `ba0d85cf1`. The merged smoke and ROM SHA-1 gate
passed. Claude-3 was asked to release
`Scene3D_UpdateWeatherAndBackdropState.c`, `atan2.c`, `fmod.c`, `pow.c`,
and `Battle_RunUnitCommandSelection.c`.

## Build

```
sh tools/native/setup.sh                         # check tools and install pycparser in the native venv
extern/native-venv/bin/python tools/native/prepare.py --objects -j 2
sh tools/native/build_runtime.sh                 # compile port/ and link build/native/ffta2-native
```

Preparation uses matching ARM9 objects to recover data owners and array
bounds. Use matching objects built from the current source registrations.
Preprocessing and the native object cache track Clang's version and
their respective compiler flags. The object cache also tracks compatibility
headers. The caches detect edits that preserve the modification time.
Preparation regenerates unreadable preprocessed entries when needed.
Each object enters the cache after compilation succeeds.

`build_runtime.sh` links the object list from the latest successful full
`prepare.py --objects` run. Preparation and runtime builds take turns
using the shared build directory. A successful link replaces the
launcher executable in one step. After a change to
`abi_repairs.tsv`, `abi_manual.tsv` or the rewriter, run `prepare.py
--objects` first. After a main merge also run `abi_evidence.py -j 2`,
`void_results.py`, `abi_repairs.py`. Use
`/Users/jocole/.pyenv/versions/3.14.4/bin/python3` (the pyenv shim is slow);
tools must still run on Python 3.9 (`sh tools/selftest.sh`).

## Phase 2 (runtime and boot)

The smoke movie matches all eight melonDS checkpoints, including
`area_map` and `save_done`. Use a fresh `--work-dir` for each replay so
its `ffta2.sav` starts empty.

```sh
port_root=$PWD
replay_dir="$port_root/build/native/smoke-run"
IO_GUARD_QUIET=1 FFTA2_VBLANK_BASE=20 /Users/jocole/.pyenv/versions/3.14.4/bin/python3 \
  "$port_root/tools/native/run_movie.py" smoke --trace "$port_root/build/native/smoke.snd.tsv" \
  --reads "$port_root/build/native/smoke.reads.jsonl" --card "$port_root/build/native/smoke.card.txt" \
  --work-dir "$replay_dir" --shots "$replay_dir/shots" --frames 50000
```

To check an extracted package, pass its `Contents/MacOS/ffta2-native`
executable with `--binary`. Pass `--save` to select a cartridge file
outside the replay directory. `--shots` requires `--trace` and accepts
paths with spaces. A successful replay writes a fresh, nonempty screenshot
file for each checkpoint. A failed capture leaves its previous PNG intact.
The trace supplies inputs and sound player status by `gFrameCounter`. The
replay also holds each logged ARM9 read of the ARM7 VBlank count until the
game consumes it. See `phase2-ram.md` for the checkpoint comparison and
the remaining RAM differences.

For live gates, run the generated `build/native/smoke.counter.script`
and `build/native/smoke.cardgates` directly with `ffta2-native --script`
and `--card-gates`, plus `--by-counter --frames 50000` and a separate
`--save` path. Each gate row contains a hexadecimal address and a
decimal count. The runtime reports malformed rows and stops the replay.
Set `FFTA2_TRACE_GATES=1` and redirect the binary's stderr to a log.
`run_movie.py` captures that stream. `--script` and `--card-gates` accept
regular files, including symlinks to them. The frame-script reader reports
malformed commands with their line number and exits with code 2. Dumps
and replay writes check that the full memory range is accessible.
Register dumps read the stored I/O register bytes. The replay tools check
each requested dump's address and byte count, and fail on duplicate tags or
malformed records. Replay commands run in file order, including when a
register write triggers an interrupt and another replay poll.

A repeat read of `0x00a65400` at count 27999 used to wait for a read
recorded at count 29017. The per-address matcher now skips candidates
more than 60 counts ahead and leaves them queued. With that fix, the
battle RNG and remaining units matched at victory. The victory event
also waits for its streamed audio to drain. Native ARM7 sound alarms
now deliver the timed PXI replies that drive the ARM9 refills.

Other loose ends:

- `AuctionSub_Main` passes `AuctionSub_RunFollowupChoiceSequence` two
  arguments where the port's version reads four (r2, r3 are scratch from
  earlier calls in a loop: no provable value). Not on the smoke path.
- `prepare.py` prints "abi_repairs.tsv has rows the sources no longer
  match" for the evidence's own stale rows; manual rows are now exempt.

## Phase 3 (picture)

- The SSEQ estimator was tested with `smoke.trace.tsv`, the VBlank read
  trace and card gates, sampling `0x0211ede4` on each count without the
  recorded status feed. All 32 gameplay peeks matched and the save was
  identical to the status-fed native run. The player status matched
  melonDS on 34,358 of 37,189 sampled counts. Full sound reproduction is
  Phase 4.
- The RGB666 compositor matches every pixel of the title's top 2D screen.
  On the bottom 3D screen, the number of pixels with a channel more than
  eight levels away from melonDS fell from 10,528 to 3,859 against the
  previous renderer.
- The forest backdrop sits on the far clip plane. Geometry Z now
  quantizes to `0xfffe00` there while maximum clear Z is `0xffffff`.
  `sh port/tests/gpu3d_test.sh` covers the clip planes and equal-depth
  tolerance. The forest's bottom screen went from 11,640 pixels more
  than eight levels from melonDS to 6,842. The top screen still matches
  exactly.
- SDL GPU presents through Metal. A windowed smoke replay passed its
  first 16 RAM peeks and produced PNGs identical to the headless run
  through the forest battle. The keyboard, gamepad and mouse control
  the game in a live window. A scripted window takes game input from
  the movie and accepts Escape or a window close. The display and its
  settings overlay accept window-scoped SDL events for the display window.
  Run `sh port/tests/keyboard_test.sh` to check the Select aliases and
  keyboard taps queued between samples. If the latest press ends before
  sampling, the next sample uses the keys held at that press.
  The controller's left stick also drives directions. The D-pad takes
  priority on each axis. `sh port/tests/gamepad_test.sh` checks the
  button taps, stick thresholds, D-pad priority, disconnect and focus
  with a virtual controller. If the latest digital button press ends
  between frames, the next sample uses the buttons held at that press.
  Controller controls held when focus returns or settings close become
  active after release and a new press.
  `sh port/tests/mouse_touch_test.sh` checks that a mouse tap queued within
  one frame reaches the touch sampler once and held drags keep updating.
- The CPU renderers handle HBlank events, LCDC capture, mosaic, fog,
  edge marking, shadow masks and anti-aliasing. Use
  `sh port/tests/events_test.sh`, `sh port/tests/gpu2d_test.sh` and
  `sh port/tests/gpu3d_test.sh` for focused checks.
- Full smoke and quest passed all 32 and 37 RAM peeks. Quest applies
  the movie's law-change write after the `battle_begun` checkpoint.
  The privilege-loss warning clears DISPCNT_B window bits with one
  32-bit read-modify-write. The rewriter previously wrote its entire
  register view and now accesses only the bit-field's storage unit.

### Picture verification

The reference PNGs are written by `tools/smoke.py run`. For quest, generate
the sound status trace with `tools/smoke.py trace quest OUT.tsv --word
0211ede4` and the card trace with `tools/native/card_log.py quest OUT.txt`.
Use the smoke command above with the quest name and these files, a fresh
save directory, and `--frames 71000`. The replay tool generates the VBlank
read trace if the file passed to `--reads` is absent.

The captures are in `build/native/phase3-texture-{smoke,quest}/shots`.
Every top screen is exact. The picture check allows eight channel levels
and one pixel of movement in both directions on the same screen. Each
screen may have up to 245 unmatched pixels out of 49,152 (0.5%). Use
`tools/native/shotdiff.py NATIVE.png REFERENCE.png --tolerance 8 --radius 1
--allow-pixels 245`. The largest observed count was 93 in `area_map`,
followed by 55 in `law_violated`.

The title animation is further along at the same game count in the native
run. The comparison uses an additional `983 shot PATH` line in the
counter script, before the `title` RAM checkpoint at count 985. That
frame had 200 bottom pixels beyond eight levels at the same coordinates
and 16 after spatial tolerance. The raw count-985 capture had 2,477 and
1,400 respectively. The save screen's remaining visible difference is
playtime text, with 21 pixels beyond eight levels at the same coordinates.

## Phase 4 (sound)

The window plays audio through SDL, caps its input queue at 125 ms,
and retries failed playback once per second. A failed attempt releases the
window's SDL audio reference before the next attempt. Removal of the logical
playback device triggers the same retry. SDL handles default output switches.
Run `sh port/tests/audio_test.sh` to check startup and stream recovery
with SDL's dummy playback driver. A headless run with `--audio FILE.wav`
runs the same native driver and writes 32,728 Hz stereo PCM16. The
recorder publishes the WAV on successful exit in the directory opened at
capture start, even if that directory is renamed. A recording error retains
the previous file and returns a failure status. Headless runs without
`--audio` can still use the replay-driven status and alarm
model. Use `FFTA2_NATIVE_SOUND=1` to run the native driver without a file.

The interpreted original driver is in revision `df95a9109`. It loads the
FFTA2 ARM7 sound segment from the user's ROM and runs `SND_Init(6)`.
The C driver uses the same NitroSDK protocol and reads its tables from
that segment. Playback, timing, mixing and WAV capture are shared.

The comparison records in `build/native/phase4-bootstrap/smoke` match
at startup, 149,450 alarm ticks, 3,211 ARM9 words and 11,503 ARM7
replies. The records include shared work, player and track state,
SPU registers and channel state. The production file in
`build/native/phase4-final/smoke.wav` matched all 23,524,002 stereo
samples. The WAV payload SHA-256 is
`82481051dd4e8225d13219d748aeaec982728f7dad038aa34eff6f33861a5ce7`.
All 32 smoke RAM peeks and the save matched.

Reproduce the audio replay with a fresh save path. Remove the
`sndstatus` and old screenshot commands from the generated counter
script so the driver supplies its own status.

```sh
awk '$2 != "sndstatus" && $2 != "shot"' build/native/smoke.counter.script > build/native/sound.script
IO_GUARD_QUIET=1 FFTA2_VBLANK_BASE=20 build/native/ffta2-native \
  --rom baserom.nds --frames 43000 --save build/native/sound.sav \
  --script build/native/sound.script --by-counter \
  --card-gates build/native/smoke.cardgates --audio build/native/sound.wav
```

## Phase 5 (Metal renderer)

The window defaults to 2× internal 3D resolution (512×384 per DS
screen). `--render-scale 1` through `--render-scale 4` select
256×192, 512×384, 768×576 or 1024×768. The options preserve the DS
aspect ratio and the native pixel grid for 2D layers. Metal retains
fractional viewport positions for 3D geometry at 2×–4×. The 1× view
uses the same integer viewport positions as the DS reference.
`--wide-render-scale 1` through `--wide-render-scale 4` select
342×192, 682×384, 1024×576 or 1366×768 for the widescreen battle
view. The default is 3×. At higher resolutions, Metal
samples rectangular textures at pixel centers and blends opaque
texels within each polygon's texture region. When an output pixel spans
several texels, Metal samples across that footprint. Axis-aligned
rectangles carry precomputed corners and a density bound. Pixels next to
transparent texels and alpha-indexed textures use nearest sampling.
The CPU still samples every scanline and handles LCDC capture.
Headless DS shots use the CPU reference.

Metal reuses the submitted 3D texture while the raster serial holds.
The window composes the current 2D layers for presentation. Hidden
and minimized windows skip staging and presentation. The Metal
rasterizer writes the resolved pixel in one pass when edge marking
is off. Edge marking uses a second pass to compare neighboring
polygon IDs and depth. The Metal raster test checks edge marking
changes, canceled submissions and renderer resets.
Scene uploads include the captured texture banks and the active
polygons with their shadow runs. The median scene in the boot and
forest replay used 189 of the 2,048 polygon slots and uploaded 775 KB
of scene data, down from 2.27 MB.

The window averages the covered source pixels at fractional sizes.
Integer enlargement copies the source colors exactly. Run
`sh port/tests/present_test.sh` to verify both paths, downscaling and
panel boundaries. The Metal tests regenerate the embedded shaders
from the current sources before compiling.

Run `sh port/tests/gpu3d_test.sh --metal` for focused 3D comparisons
covering fog, shadows, anti-aliasing and compressed textures. Add
`--gpu-check` to a replay to compare each shot with Metal. The eight
smoke and seven quest captures matched the shared compositor exactly.
The raster check permits two RGB666 levels and the combined check
permits nine RGB888 levels. A physical-frame boot run with
`--frames 1200 --shot 900:FILE --shot 1070:FILE --gpu-check`
verified all 192 3D scanlines in each shot. The comparison logs are in
`build/native/phase5-hd/`.

## Phase 6 (one screen)

The window defaults to `--screens ds`. It stacks the two original
256×192 screens in a 2:3 view and keeps each screen at 4:3 when resized.
`--screens one` places the main view and secondary panel according to
game scene and mode. Mouse touch follows the physical bottom DS screen
of the last submitted frame, even if the engines swap. A resize or a
change to the submitted touch mapping clears pending and held mouse
gestures. Touch resumes with a new press. The dual-screen 3D
effect joins the one-screen panels for the duration of the effect.

Run `sh port/tests/layout_test.sh` to check the panel rectangles and
inverse touch mapping. Add `--layout-check` to log scene transitions
and fail on an unknown layout, with or without a window. The full
smoke and quest check logs are in `build/native/phase6/`. All 32 smoke
and 37 quest RAM peeks matched. Twelve layouts appeared across the two
movies, from boot and name entry through the save and quest result.
A 2,300-frame Metal window run exercised the layout through name entry.

## Phase 7 (widescreen battles)

One-screen battles have a 1024×576 view at three pixels per DS pixel.
The second screen sits beside the battle. Mouse input follows the
centered HUD strip at the selected widescreen raster scale and maps it
to the original DS coordinates. The native world projection widens its
horizontal clip and terrain cull and preserves fractional positions
for terrain and units. Deferred actor commands carry their draw
scope through GX FIFO DMA. The original geometry list still supplies
DS display capture and screenshot checks.

Add `--wide-shot FRAME:PATH` to capture the wide view at a physical
frame at the selected widescreen render scale. Use the same counter
script and card gates as the replay.
`build/native/phase7/quest/62700.png` shows the HUD with the wider
terrain. Frame 65400 admitted 24 extra terrain bounds and drew 4,050
pixels of actor polygon 7 beyond the DS view. All three quest captures
used 192 Metal scanlines. The live forest run covered 19,000 frames at
59.6 fps and matched the first 16 smoke RAM peeks. Both full replays
matched all 69 peeks and 15 DS pictures.

## Phase 8 (macOS app)

Build with `sh tools/native/build_runtime.sh`, then run
`sh tools/native/package_app.sh build/native/mac-app`. The output is
`FFTA2 Native.app` and a ZIP for Apple Silicon. The bundle declares
macOS 26.0 or the higher minimum required by the executable or its
bundled SDL. Its first launch opens the system ROM picker and checks
the selected USA ROM before starting the game.
The packager takes the arm64 slice of universal inputs and verifies the
executable's SDL dependency resolves inside the app.

The app keeps `Settings.plist` and the raw 64 KiB `FFTA2.sav` in
`~/Library/Application Support/FFTA2/Native/`. To use a copied DS
save, quit the game and place the copy there or pass `--save FILE`.
The executable's `--app` mode persists `--screens ds|one`,
`--render-scale 1–4`, `--wide-render-scale 1–4`, `--volume 0–100`
and `--gamepad-mappings FILE`. Use
`--app --screens ds` to switch a saved one-screen preference to DS.
Use a regular file in SDL's gamepad mapping format. The display reports
an unreadable mapping file and continues with SDL's available mappings.
`--app --rom FILE` selects a different ROM. `FFTA2_PREFS_DIR` selects a separate settings and
save directory. The headless runner still accepts `--rom` and `--save`.
The launcher shows an alert for settings, ROM, or display startup
errors. When `Settings.plist` is unreadable or has an unsupported format,
the launcher preserves it and runs with temporary settings. It also
uses temporary settings when the write lock is busy. Gameplay options
can be saved again once the lock is available. A failed or canceled
launch releases the profile lock so a retry can start immediately.

The extracted archive opened from LaunchServices with a blank
settings directory and a system-only PATH. The native picker accepted
the matching ROM and reached the title. The picker also passed cancel
and invalid-ROM checks. A copied save appeared in the load menu, and
the full packaged smoke run produced the same 64 KiB save, all 32
RAM peeks and all eight DS pictures. `sh port/tests/events_test.sh`
checks that the cartridge loader rejects named pipes without blocking.
A failed save write preserves the cartridge bytes in memory and on disk.
The test also checks that an explicit retry persists the data.

For a release, pass a Developer ID Application identity and an existing
notary keychain profile. This invocation submits the signed app to Apple.

```sh
FFTA2_CODESIGN_IDENTITY='Developer ID Application: …' \
FFTA2_NOTARY_PROFILE='notary-profile' \
sh tools/native/package_app.sh build/native/mac-release
```

The command prints Apple's submission ID and status. After acceptance,
it staples the app and recreates the ZIP, then checks the signature,
ticket and Gatekeeper policy on the extracted app. Use
`xcrun notarytool log ID --keychain-profile PROFILE` to read the service
log. On a fresh Mac, extract the downloaded ZIP, launch the app in
Finder and select the user's ROM.

The packager extracts the app from the ZIP and verifies its signature
before publishing either artifact. Each output directory is reserved
for one packaging process at a time, and publication requires vacant
app and ZIP paths. Canceling during signing, notarization, or ZIP
verification stops the local tool and clears staging for a retry.
If the archive move fails, the packager moves its published app back
to staging. The app's ad-hoc signature passed
verification. Gatekeeper assessment rejected it. The notarization
workflow has been exercised with test responses. Submission with real
credentials and the fresh-Mac download test are still pending.

## Debugging recipes that worked

- Compare a word over the whole movie: `python3 tools/smoke.py trace smoke
  OUT.tsv --word ADDR ...` (melonDS, one row per frame; zsh: pass the
  `--word` pairs as separate arguments) against native `G dump ADDR LEN
  NAME` script lines built from `run_movie.counter_script(...)`.
- melonDS writers: `tools/play.py watch ADDR LEN [--pc LO-HI] [--read]`,
  then `hits` (pc, lr, stack per access). Replay helpers must keep a
  press's held keys when a stop frame cuts it.
- Native writers: lldb driven from Python (`lldb -b -o "script
  exec(open(DRIVER).read())"`, SB API in sync mode). Set
  `platform.plugin.darwin.ignored-exceptions EXC_BAD_ACCESS|EXC_BAD_INSTRUCTION`
  and SIGSEGV/SIGBUS/SIGILL to not stop: the runtime traps I/O through
  faults. Break at `window_map`, read `khdays_window` for the base, watch
  base + DS address; gate breakpoints on a count via a breakpoint on
  `gpu3d_vblank`. With `FFTA2_FAULT_ABORT=1` a crash stops with its stack.
- Set `FFTA2_WATCHDOG="SECONDS ADDR:LEN ..."` to stop a stuck run with
  exit code 4. The timeout prints the frame, available thread state,
  and requested memory ranges. It reports broken guest thread links and
  native backtrace frames, then continues with the requested dumps,
  skipping unreadable ranges.
- Script VM: the ops (`ScriptOp_*`, ITCM 0x01ff8678-0x01ff9218) can be
  traced on melonDS with a pc-filtered watch over main RAM and natively
  with breakpoints on each op; the two sequences line up one to one.
- Never wait with `until ! pgrep -f` loops (they match themselves); use
  background jobs and their notices.
