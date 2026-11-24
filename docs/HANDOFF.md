# Handoff

Current state for a new session. The main checkout's integrator owns this
file and keeps it to the present: sessions keep their own state in
`docs/sessions/NAME.md`, and earlier rounds, model comparisons and
finished passes are in `docs/history.md` (grep it). Live numbers:
`python3 tools/status.py`.

Remote: `origin` = https://github.com/joe-b-coleman/ffta2-decomp (private).

## Where things stand

- Every C function matches: 7485/7626 functions (98.2%), 98.7% of code
  bytes (2026-11-23; `tools/status.py` for current figures). `ninja`
  rebuilds a ROM with the original SHA-1
  `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- The 141 unmatched functions are hand-written assembly
  (`tools/asm_functions.txt`: 124 routines, one already built from an
  assembly source, and the 18 Thumb `svc` BIOS stubs at 0x02000000).
  Bringing them in as assembly sources is in progress: "Next steps", 1.
- 247 symbols have descriptive names (2026-11-23), applied with
  `tools/rename.py` and recorded in `tools/renames.txt`: NitroSDK/MSL
  names as in the SDK (`MI_CpuFill8`, `OS_DisableInterrupts`), game code
  as `Module_VerbNoun` (`Task_Create`, `Mem_Free`, `Pad_GetPressed`),
  globals as `gCamelCase` (`gPad`, `gAuction`). Everything else is
  still `func_ADDR` / `data_ADDR`. Docs keep the old names:
  `python3 tools/rename.py which NAME` resolves either way.
- One source holds two functions and defines data:
  `src/main/func_020aa33c.c` (with func_020aa2b8; .data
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

Paused by the user on 2026-11-23 (evening). Nothing is running, no claim
is open, main is clean and pushed. Round notes: `docs/history.md`.

### Next steps, in order

1. Finish the assembly sources (the only way to 100%).
   - Proven: an assembly source builds through the `mwasm` rule in
     `tools/configure.py` and passes the gated build. The first one,
     `src/main/DC_WaitWriteBufferEmpty.s` (the old func_02007ba0), is
     on main; its delinks entry was written by hand.
   - Unlanded work: branch `agent/asmsrc` (worktree
     `../ffta2-decomp-asmsrc`, one commit `72aa5aa5`, cut BEFORE the
     renames). It has `tools/asmsrc.py` (gen / check / add / show; its
     docstring is the spec), edits to `tools/match.py` and
     `tools/configure.py`, 130 generated `.s` files and their delinks
     entries. `asmsrc.py check --all` printed MATCH for all 130 there;
     the 12 without a source are Thumb `svc` stubs the agent had not
     reached. Nothing of it has been through the link.
   - Do NOT merge that branch: its sources, file names and delinks
     entries use pre-rename names, and main's `match.py` changed since
     (`build_asm_ref`, `registered_files`). Instead, in a fresh worktree
     of main: copy `tools/asmsrc.py`; port its `match.py` and
     `configure.py` hunks by hand (`git diff main...agent/asmsrc --
     tools/`); run `asmsrc.py gen --all` (names come from the config by
     address, so it regenerates with the new names), `check --all`,
     `add --all`; `sh tools/selftest.sh` (read the exit status); land
     with `tools/land.sh`. If the gated build fails, register the
     families one at a time (CP15/cache, memory fill/copy, OS context,
     matrix, soft float, crt0, itcm, `svc` stubs in the secure area,
     then the two compiler-shaped ones) to find the one that breaks.
   - Then finish the 12 `svc` stubs, add `asmsrc.py` to selftest and
     AGENTS.md, and delete the `agent/asmsrc` branch and worktree.
   - Triage of the routines: `build/research/asm-triage-20261123.md`
     (local). Four are compiler-shaped but use `clz`, `mov sp` or `msr`,
     which C cannot express without inline asm: they stay assembly.
2. More names. `docs/research/names/` holds 707 proposals; the 258
   "high" rows are done (247 applied, 2 dropped as not established,
   the rest were overlay descriptions). Medium (265) and low (202) rows
   are NOT verified. Procedure that worked: split rows into files of
   about 60, one read-only agent per file with
   `build/research/names/verify/PROMPT.txt` (keep / fix / drop per
   row), then `rename.py apply OUT.tsv` in a worktree, selftest, land.
   Most 3D drawing, sound and effect code has no proposal yet, and
   func_020672ec / data_02129a74 (849 references; a battle-process
   state block) still need a name.
3. Native target and the rest of the plan (Tasks 5-6 of
   `docs/superpowers/plans/2026-10-12-ffta2-decomp.md`): not started;
   ask the user before starting.

### Tools written on 2026-11-23

Each has a docstring that says what is exact and what is approximate.
`sweep.py` (compiler versions and pragma changes for a draft),
`spill.py` (block loop weights, spill costs, picks, cost what-ifs),
`blockmodel.py` (first-schedule picks, 100-pcode cuts, post-allocation
replay with the ROM's registers; no what-if mode yet), `alias.py`
(memory aliases, overlap queries, section-base scan), `renumber.py`
(vreg renumberings that give the ROM's registers), `rename.py`.
`match.py asm` rebuilds the full ROM disassembly (`build/asm_ref`) when
it is missing; delete it after any rename.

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
  then mostly the link (40-80 s, longer under heavy load); a cold build is
  about 10 minutes. Never run two at once (`land.sh` holds a lock). A run
  can fail once when it catches an agent mid-write.
- `Undefined : "_fxxx"` at link: the compiler called a runtime helper the
  ROM still names `func_XXXXXXXX`; `python3 tools/fix_undefined.py`
  renames it. Named so far: see `tools/renames.txt`. Still unnamed:
  func_02017f20.
- SHA-1 breaks after a landing: on the branch, `match.py remove FUNC` the
  new registrations one at a time until it returns.
- `dsd` sometimes splits a function's epilogue into its own symbol:
  `python3 tools/find_fragments.py` lists them, `--merge` folds them back
  (21 merged; 7647 -> 7626 functions). Rerun it if symbols are added.
- `-nodead` in the link flags is required (ov015 is unreferenced).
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
python3 tools/play.py stop
```

Needs `extern/melonDS` (melonDS 1.1) built with `cmake -S tools/headless
-B build/headless -G Ninja -DCMAKE_BUILD_TYPE=Release && ninja -C
build/headless ffta2-play`. Savestates in `build/` (local only):
`st_named`, `st_class`, `st_portal`, `st_forest`, `st_battle1`. RTC fixed
to 2008-06-24 12:00, JIT off: runs are deterministic. RAM addresses:
`docs/ram-map.md`, `tools/ram_map.json`.

## Spec

`docs/superpowers/specs/2026-10-12-ffta2-decomp-design.md`; plan
`docs/superpowers/plans/2026-10-12-ffta2-decomp.md` (Task 4 is the
matching loop; Tasks 5-6 not started).
