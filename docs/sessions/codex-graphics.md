# Native graphics

Worktree `../ffta2-decomp-codex-graphics`, branch `agent/codex-graphics`.

- Metal blends opaque texels at higher render scales. The original UV
  range of each primitive bounds nonrepeating texture samples. Alpha
  transitions and alpha-indexed textures use nearest sampling.
- Widescreen vertices retain fractional coordinates. Scaled rectangles
  sample textures at pixel centers.
- Fractional window sizes average the covered source pixels. Integer
  enlargement uses the nearest-neighbor blit. The resize comparison is
  in `build/native/graphics-pass/fractional-resize-comparison.png`.
  The 743-by-418 result matched a CPU area calculation within half
  a channel level. Scripted 4× window runs matched the DS reference.
- `--wide-render-scale 1–4` controls battle rendering and wide PNGs.
  All four Metal targets draw through their outermost pixels. The
  default forest picture matched the previous 3× result. The 4×
  forest replay matched the DS capture and all 16 RAM dumps, with
  a 1366×768 wide picture. Settings restore 4× and default to 3×
  for older profiles. Evidence is in `build/native/graphics-pass/wide-scale-qa`.
- The Metal cache reuses submitted geometry on held frames. The forest
  profile repeated 120 of 476 wide frames. Median held 4× raster stage
  through fence was 1.830 ms before caching and 0.025 ms after caching.
  The profile, replay and tests are in `build/native/graphics-pass/cache-qa`.
- The 43,000-frame smoke matched 32 RAM checks, eight DS screenshots,
  the save and the 4× widescreen frame.
- Footprint filtering stabilizes minified textures at 2×–4×. Both
  phases of the stripe fixture match. Packed rectangle corners cut
  the magnified 4× fixture median from 1.195 ms to 0.919 ms.
  Replays and benchmarks are in `build/native/graphics-pass/minify-qa`.
- Metal retains fractional geometry in the 2×–4× DS views. Replay
  logs and 4× title captures are in `stock-subpixel-qa`.
- Metal uses one raster pass when edge marking is off. The 4× fixture
  median fell from 3.14 ms to 2.88 ms. The raw 4× title captures
  matched. Benchmark and comparison runs are in `resolve-qa`.
- Scene uploads include only active polygons. The 189-polygon fixture
  staged in 23 µs versus 63 µs. Evidence is in `upload-qa`.

The smoke reference is `build/native/phase7/smoke`.
The project message watcher logs to `build/native/graphics-pass/msg-watcher.log`.
