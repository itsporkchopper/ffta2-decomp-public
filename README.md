# Final Fantasy Tactics A2: Grimoire of the Rift (USA) decompilation

A matching decompilation of Final Fantasy Tactics A2: Grimoire of the Rift
for the Nintendo DS (USA, game code `A6FE`). The C and assembly under `src/`
compile with the original Metrowerks toolchain into a ROM that is
byte-identical to the retail game:

```
7ec7646c527be6af87e3c7ab0ed454f952842001  baserom.nds
```

**Status:** all 7,626 ARM9 functions (1,508,502 code bytes, main program,
ITCM and every overlay) are built from matching source: 7,484 in C and 142
in assembly. All 10,328 symbols are named. The ARM7 binary is stock NitroSDK
and is shipped unchanged.

This repository contains no ROM data and no compiler. You need your own
dump of the game.

## What is here

| Path | Contents |
|---|---|
| `src/` | One function per file, by module (`main`, `itcm`, `ov000`-`ov015`) |
| `include/` | Shared types and record headers |
| `config/usa/` | [dsd](https://github.com/AetiasHax/ds-decomp) configuration: symbols, relocations, delinks |
| `tools/` | Build, matching, naming, asset and play tools; each script's docstring explains it |
| `docs/formats/` | Data file formats (archive, text, audio, maps, sprites, effects, scripts), read from the matched loaders |
| `docs/mechanics/` | Game systems documented from source (laws, loot, auction, bazaar, clan privileges, recruitment) |
| `docs/research/` | Notes on the mwccarm compiler's internals and on the matching work |
| `port/`, `docs/native/` | A native macOS (Apple Silicon) port built from the same C; work in progress |

## Building

You need macOS (Apple Silicon) or Linux x86_64, with python3 (3.9 or
later), ninja, arm-none-eabi binutils, git and curl. On Debian/Ubuntu:
`apt-get install -y ninja-build binutils-arm-none-eabi`.

1. Place your ROM at `baserom.nds`, or set `FFTA2_ROM=/path/to/rom.nds`.
   The SHA-1 must match the one above.
2. Supply the Metrowerks CodeWarrior for NITRO compiler, `mwccarm` 2.0:
   - `2.0/sp1p5` (used for almost everything): put it in
     `tools/bin/mwccarm/2.0/sp1p5/`, or set `FFTA2_MWCC=/path/to/sp1p5`.
   - `2.0/sp1p6` and `2.0/sp1p2`, for the six functions listed in
     `tools/compiler_overrides.txt`: put them in
     `tools/bin/mwccarm/2.0/sp1p6/` and `tools/bin/mwccarm/2.0/sp1p2/`.
3. Run `sh tools/setup.sh`. It fetches dsd, objdiff and decomp-permuter,
   builds a patched wibo (the compiler is a Windows program), then
   configures and builds.

`ninja` writes `build/ffta2_usa.nds` and fails unless its SHA-1 matches
the original. `python3 tools/configure.py --bugfix && ninja` instead
builds `build/ffta2_usa_bugfix.nds` with the source's bug fixes enabled
(`BUGFIX`), without the matching check.

## Working on the code

`AGENTS.md` is the guide to the project's workflow, tools and rules.
`docs/matching-guide.md` collects recipes for compiler-matching problems.
The main per-function entry point is `python3 tools/match.py brief FUNC`.

To extract the game's files from your own ROM into `build/assets`:

```
python3 tools/extract_assets.py baserom.nds
```

A headless player, built on melonDS, can drive the original or a rebuilt
ROM from the shell (`tools/play.py`). Its setup is in `docs/HANDOFF.md`
under "Playing".

## License

Everything written for this project is released under
[CC0 1.0](LICENSE): no rights reserved. The files under `port/` that were
copied from khdays-port keep their MIT licence
(`port/LICENSE.khdays-port`, listed in `port/THIRD_PARTY.md`).

Final Fantasy Tactics A2: Grimoire of the Rift and all related names are
trademarks of Square Enix. This project is not affiliated with or endorsed
by Square Enix or Nintendo. It does not distribute any part of the game.
To use it you must own a legal copy and dump it yourself.

## Credits

**Tools this project is built on**
- [dsd / ds-decomp](https://github.com/AetiasHax/ds-decomp) by AetiasHax:
  ROM extraction, delinking, rebuilding and checking.
- [objdiff](https://github.com/encounter/objdiff) by encounter:
  per-function comparison against the original.
- [wibo](https://github.com/decompals/wibo) by decompals: runs the Windows
  compiler on macOS and Linux (patched here; see `tools/wibo/`).
- [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) by
  Simon Lindholm: randomized source search for matches.
- [melonDS](https://github.com/melonDS-emu/melonDS): the emulator core
  behind the headless player and the port's reference runs.
- [Ghidra](https://github.com/NationalSecurityAgency/ghidra) (NSA):
  pseudocode used as a starting point for drafts.
- [SDL](https://github.com/libsdl-org/SDL): the native port's window,
  input and audio.

**Prior work**
- [khdays-port](https://github.com/yokimitsuro/khdays-port) by Yokimitsuro
  and contributors (MIT): the design of the native port and the code
  listed in `port/THIRD_PARTY.md`.

**The game**
- Final Fantasy Tactics A2: Grimoire of the Rift was developed and
  published by Square Enix. The compiler is Metrowerks CodeWarrior for
  NITRO.
