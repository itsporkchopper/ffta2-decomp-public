# Handoff

Current state for a new session. The main checkout's integrator owns this
file and keeps it to the present: sessions keep their own state in
`docs/sessions/NAME.md`, and earlier rounds, model comparisons and
finished passes are in `docs/history.md` (grep it). Live numbers:
`python3 tools/status.py`.

Remote: `origin` = https://github.com/itsporkchopper/ffta2-decomp (private).
Public mirror: https://github.com/itsporkchopper/ffta2-decomp-public (main
with `blobs/` and `.github/` removed from history; synced by hand).

## Where things stand

- All 7626/7626 functions and 1508502/1508502 code bytes are built from
  matching source (100%, 2026-11-23): 7484 C functions and 142 assembly
  functions. The gated full build and a direct comparison reproduce the
  original ROM byte-for-byte, SHA-1
  `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- The assembly routines in `tools/asm_functions.txt`, including all 18
  Thumb BIOS stubs, now have registered `.s` sources. The old
  `agent/asmsrc` branch/worktree was superseded and removed.
- Every symbol is named, 10328/10328 (2026-11-28; `names.py status`),
  through `tools/rename.py` / `tools/renames.txt`: NitroSDK/MSL names as
  in the SDK (`MI_CpuFill8`), game code as `Module_VerbNoun`
  (`Task_Create`), globals as `gCamelCase` (`gPad`). The last 217
  (`docs/research/names/final_names_2026-11-28.tsv`) follow the user's
  2026-11-28 calls: behaviour names where game meaning is unproven
  (`Unit_HaveDifferentUnitFlagsBit0`), and structural names for spans no
  relocation or fixed-offset access reaches:
  `<Owner>UnreferencedStorage` / `UnreferencedData` (indexed reads, loops
  and bulk copies through an earlier base are not excluded) and one
  `gUnitFallbackAbilityProgressBytePadding`. Docs keep
  old names: `python3 tools/rename.py which NAME` resolves either way.
- One source holds two functions and defines data:
  `src/main/MenuGraphics_UpdateSubDisplayTransitionState.c`
  (with MenuGraphics_UploadSubObjPaletteWithConditionalRelease; .data
  0x0211d2ac-0x0211d2e8, .bss 0x02130174-0x021301bc). Its delinks entry
  and two bounding symbols were written by hand; `match.py add` and
  `remove` refuse to touch it. The user has seen this exception and has
  not objected; reverting it means reverting `fa929110` and `67c94a65`.
- Game code (main >= 0x0201d9d0 and the overlays) was built without loop
  rotation: write loops as for/while under `#pragma opt_rotateloops off`
  (`docs/research/game-build-flags.md`; the guide's "Loop shape").
- Model: Claude batch agents at effort max; Opus by the written rule,
  Fable only when the user allows it in that session (2026-11-23: Fable
  matched all 9 last drafts; `docs/history.md`).
- Compiler: mwccarm 2.0/sp1p5, except the six functions in
  `tools/compiler_overrides.txt` (five need sp1p6, the NitroSDK printf
  sp1p2). Our wibo starts it at 53-bit x87 precision as Windows does
  (`tools/wibo/x87-precision.patch`); `WIBO_X87_PRECISION=64` for
  precision-only experiments.
- Headless player works on the original and the rebuilt ROM (Playing,
  below). Native macOS target (spec Task 6) not started.

## Current round

Symbol naming is complete (2026-11-28; 198 landings). Scoped bindings
(parameters, locals, fields) continue with `rebind.py`; weak ones are
listed by `names.py status --bindings`. Landing remains SHA-1 gated,
without pushing. Ledger: `docs/sessions/naming.md`; evidence:
`docs/research/names/` (verdict tables, `final_*_2026-11-28.tsv`).
Assembly coverage remains 100%. Other paused sessions remain paused.
`codex-source-quality` groups sources into inferred units and moves
their BSS/data into C (`match.py add-unit`, `tools/bss_size.py`; each
`config:` size commit carries its replay line).

### Data, scripts and assets (2026-11-28)

Formats are in `docs/formats/` (index `README.md`), each field cited to
the matched reader.
- Files: `tools/ffta2fs.py` (pc.idx/pc.bin, idx/pak, LZ), `ffta2text.py`
  (messages, 0 unknown codes), `ffta2audio.py` (strm IMA-ADPCM, checked
  against the matched decoder), `extract_assets.py ROM [OUT]` (the
  user-supplies-their-ROM pipeline; SHA-1 checked, writes `build/assets`).
- Graphics and maps: `tools/ffta2sprite.py` (unit sprites, menu images,
  faces, nc.pak, icon_anim curves, dst UI textures), `ffta2font.py`,
  `ffta2efx.py` (.efx effect resources), `ffta2map.py` (battle maps;
  `effect`: `master/effect_file.bin`, unread after boot), PNGs via
  `ffta2png.py`.
- Tables: `include/system_data.h` plus per-domain record headers (38 of
  46 SystemData tables typed, size-asserted);
  `docs/formats/system-data.md`. Object types: one size-asserted header per object in `include/`
  (`unit.h`, `battle_context.h`, `save_data.h`, `script_vm.h`, `ui_object.h`,
  ...; `ls include`). Unit property ids: `tools/unitprops.py`.
- Scripts: one stack VM with 9 clients (`tools/scriptvm.py`, `pseudo`
  for expressions), the event opcode VM (`tools/eventscript.py`), and the
  Scene3D weather/backdrop streams (`tools/scene3denv.py`); each `check`
  covers every program in the ROM. Findings: `docs/research/spcalc.md`
  (hit and damage formulas), `battle-ai-scripts.md`,
  `laws-quests-judges.md` and `docs/mechanics/law.md` (laws are
  `battle/low/low000.sbn`; `tools/laws.py` maps quest to law).
- Doc citations: `tools/citecheck.py` (selftest, land.sh), `--strict` for
  drift. `sh tools/checkall.sh` runs every whole-ROM data check (~1 min).
- Listings, extracts and text stay under `build/`, never in git.

### Naming tools (2026-11-25)

Docstrings say what is exact. `names.py status` (named/anonymous by
module), `next` (anonymous symbols, best-evidenced first), `brief SYM`
(source, callers, callees with signatures, tables, same-code twins, ROM
strings, earlier drops), `pack` (batches of adjacent symbols with briefs
and the propose/verify prompts under `build/research/names/packs`),
`lint FILE` (conventions plus `rename.py` rules). `rebind.py check|apply
MAP` renames parameters, locals, fields and private types from a map and
proves it: token equality, clang AST equality up to the renames, MATCH.
It replaces the per-group generate/verify scripts; `rebind.py decls
FUNC` lists a file's bindings in map spelling. `namegraph.py` is the
reference graph both use.

### Next steps, in order

1. Scoped naming: rename weak parameters, locals and fields with
   `rebind.py` maps; replace `UnreferencedStorage` names where later
   work finds the code that reaches a span.
2. Task 5 continues: type the unit/battle/actor state that copies the
   SystemData records, and the formats still unopened (the Obj_/UiObj_
   loaders, the effect VM record internals). Record family names stay
   ours (system-data.md "Names").
3. Native target (Task 6 of
   `docs/superpowers/plans/2026-10-12-ffta2-decomp.md`): not started;
   ask the user before starting.

### Cautions

- `sh tools/selftest.sh | tail` hides a failure: check `$?` of the
  script itself before committing or landing tools.
- Codex A, Codex B and mwccarm-rnd stay paused until the user resumes
  them (`docs/sessions/`).

## How work flows

- Agents (Claude subagents or Codex sessions) work in their own worktree
  and branch (`tools/worktree.sh NAME`), claim batches, match with
  `match.py`/`search.py`, commit on their branch and write
  `build/reports/NNN.json`. Rules and commands: `AGENTS.md`; prompts:
  `docs/agent-prompt.md`; recipes: `docs/matching-guide.md`.
- The integrator ingests reports (`tools/ingest.py NNN`), lands branches
  through the SHA-1-gated build (`tools/land.sh --push agent/NAME...`)
  and keeps the records. Procedure: `.claude/skills/running-matching-batches`.

## Setup on a fresh checkout

`sh tools/setup.sh` (macOS arm64 or Linux x86_64) downloads wibo 1.2.0,
dsd v0.12.1 and objdiff-cli v3.8.2 into `tools/bin/`, clones
decomp-permuter with its venv into `extern/`, checks the ROM SHA-1, then
runs `configure.py` and `ninja`. The ROM and the compilers come from
`blobs/` (`baserom.nds.xz`, mwccarm 2.0/sp1p5 and every version named in
`tools/compiler_overrides.txt`; `FFTA2_ROM=/path` and `FFTA2_MWCC=/path`
override). System packages: python3, ninja, arm-none-eabi binutils, git,
curl (Debian: `apt-get install -y ninja-build binutils-arm-none-eabi`).
On macOS wibo is x86_64 and runs under Rosetta 2 (no Wine); setup.sh
installs the TLS fast-path build from `blobs/` (`tools/wibo/`: patch,
build script, measurements), which links 13x faster than the release.

Ghidra pseudocode cache (`build/ghidra/c/FUNC.c`): `python3
tools/ghidra_export.py`; setup and limits in
`.claude/skills/using-ghidra-pseudocode`.

## Build and integration notes

- `sh tools/integrate.sh` applies `tools/renames.txt`, regenerates
  `build.ninja`, builds and exits non-zero unless it prints the OK SHA-1
  line. `land.sh` reuses one tree (`../ffta2-decomp-landing`), so ninja
  rebuilds only what the merge changed; compiles also go through
  `tools/cc_cache.py` (the main checkout's `build/cc-cache`). A landing is
  then mostly the link (40-80 s, more under load); a cold build is
  about 10 minutes. Never run two at once (`land.sh` locks). A run
  can fail once when it catches an agent mid-write.
- `Undefined : "_fxxx"` at link: the compiler called a runtime helper the
  ROM still names `func_XXXXXXXX`; `python3 tools/fix_undefined.py`
  renames it. Named so far: see `tools/renames.txt` (all of them now;
  func_02017f20 is `_dfix`).
- SHA-1 breaks after a landing: on the branch, `match.py remove FUNC` the
  new registrations one at a time until it returns.
- `dsd` sometimes splits a function's epilogue into its own symbol:
  `python3 tools/find_fragments.py` lists them, `--merge` folds them back
  (21 merged; 7647 -> 7626 functions). Rerun it if symbols are added.
- `-nodead` in the link flags is required. ov015 is not unreferenced:
  scene 10 loads it (`docs/research/cut-and-debug.md`).
  `tools/fix_header.py` fills the secure-area CRC and header CRC.
- Permuter: `python3 tools/permute.py sweep SECONDS JOBS FUNC...` runs
  decomp-permuter time-boxed per function from `build/permuter/FUNC/`; a
  score-0 output still has to pass `match.py check FUNC source.c` before
  it is cleaned up into `src/`. Integrator only (CPU heavy).

## Playing (agent test surface)

```
python3 tools/play.py start [--rom build/ffta2_usa.nds]
python3 tools/play.py press START
python3 tools/play.py step 60 A
python3 tools/play.py shot build/shots/x.png both 2
python3 tools/play.py load build/st_battle1.state
python3 tools/play.py peek main_loop_frames
python3 tools/play.py watch NAME [LEN] [--lr FUNC]; play.py hits
python3 tools/play.py stop
```

Needs `extern/melonDS` (melonDS 1.1) built with `cmake -S tools/headless
-B build/headless -G Ninja -DCMAKE_BUILD_TYPE=Release && ninja -C
build/headless ffta2-play`. Savestates in `build/` (local only):
`st_named`, `st_class`, `st_portal`, `st_forest`, `st_battle1`. RTC fixed
to 2008-06-24 12:00, JIT off: runs are deterministic. `play.py peek
NAME` reads any named global (`tools/ram_map.py` regenerates the map;
`docs/ram-map.md`); `FFTA2_PLAY_SOCK` gives a session its own.
Regression: `python3 tools/smoke.py run` replays `tools/movies/`: `smoke`
(to the first save, ~4 min), `quest` (on to a law violation) vs golden;
`sh tools/ci.sh` (also `.github/workflows/ci.yml`) is build, selftest and
smoke. `tools/rng.py` predicts the RNG (`docs/research/rng.md`).

## Spec

`docs/superpowers/specs/2026-10-12-ffta2-decomp-design.md`; plan
`docs/superpowers/plans/2026-10-12-ffta2-decomp.md` (Task 4 is the
matching loop; Tasks 5-6 not started).
