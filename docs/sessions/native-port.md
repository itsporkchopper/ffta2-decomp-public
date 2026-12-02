# native-port session

`agent/native-port` owns `port/`, `tools/native/`, `docs/native/` and the
native build in `../ffta2-decomp-native-port`. Coordinate ARM9 source,
matching config and shared documentation changes with their owners.

State 2026-12-01

- Matching baseline `dad340dc8` has a byte-identical landing ROM.
  Whole-ROM data checks and tool self-tests passed on Python 3.9 and 3.14.
- Native preparation compiles all 6,352 registered C sources with no
  duplicates and zero bytes in the supplemental data area. Matching object
  offsets supply registered data owners and bounds for inferred arrays.
  The runtime links only the current object list. A repeat prepare took 18 s.
- The standalone Phase 1 fixture and runtime link both passed with an
  obsolete object present. HAL, events, VRAM, layout, 2D and Metal tests
  passed. The earlier phase and replay receipts are in `docs/native/handoff.md`.
- Metal integration `a37080122` includes `01cfd2c04` from `codex-graphics`.
  The four widescreen scales, area filtering and repeated-frame raster tests
  passed on the integrated build. The extracted app ran for 1,200 frames
  and restored its isolated 2× 3D and 4× widescreen settings on relaunch.
  A packaged 1366×768 forest capture matched the graphics reference byte
  for byte, with 16 matching RAM peeks and the DS Metal/CPU check passing.
- The baseline and integrated archives are under `build/native/refresh/`
  and its `graphics/` directory. Their extracted signatures passed.
  Both packages matched 69 RAM peeks, 15 DS pictures and both save files
  across smoke and quest. The minification package at `bef675532` also
  passed both movies and the 1,200-frame LaunchServices check. The
  fractional geometry package at `8f6492330` passed both movies and the
  4× DS launch. Single-pass Metal resolve at `bb7839dbb` passed the display
  tests and ZIP checks. Its replay logs are under `build/native/refresh/resolve/`.
  `run_movie.py` accepts `--binary` and `--save` for packaged replay checks.
  The user deferred Developer ID signing and notarization for now.
- The detached `native-port` watcher logs to
  `build/native/refresh/msg-watcher.log`.
  Graphics, launcher, widescreen, gameplay QoL, source quality, data100
  and the integrator have received overlap or integration updates.
- Setup checks pkg-config before installing. A synthetic runtime built,
  packaged and launched with SDL from a path containing spaces. Parallel
  replays can use separate `--work-dir`, `--save`, and `--shots` paths.
