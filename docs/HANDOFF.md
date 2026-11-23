# Handoff

Current state for a new session. The main checkout's integrator owns this
file and keeps it to the present: sessions keep their own state in
`docs/sessions/NAME.md`, and earlier rounds, model comparisons and
finished passes are in `docs/history.md` (grep it). Live numbers:
`python3 tools/status.py`.

Remote: `origin` = https://github.com/joe-b-coleman/ffta2-decomp (private).

## Where things stand

- 98.1% of functions (7483/7626) and 98.6% of code bytes match
  (2026-11-23; `tools/status.py` for current figures). `ninja` rebuilds
  a ROM with the original SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- 143 functions are unmatched: 142 hand-written assembly
  (`tools/asm_functions.txt`: 124 routines and the 18 Thumb `svc` BIOS
  stubs at 0x02000000, listed 2026-11-23), and one
  C draft, func_ov003_0213a300 (score 3; claim 1148, Codex
  codex-version-c since 2026-11-17, no session running: ask the user
  before taking it). What is known about it is under "Current round".
- One source holds two functions and defines data:
  `src/main/func_020aa33c.c` (with func_020aa2b8; .data
  0x0211d2ac-0x0211d2e8, .bss 0x02130174-0x021301bc). Its delinks entry
  and the two bounding symbols were written by hand; `match.py add`
  writes .text only, so do not `remove` and re-`add` it.
- Game code (main >= 0x0201d9d0 and the overlays) was built without loop
  rotation: write loops as for/while under `#pragma opt_rotateloops off`
  (`docs/research/game-build-flags.md`; the guide's "Loop shape").
- Model: Claude batch agents at effort max; Opus by the written rule,
  Fable when the user allows it (2026-11-23: Fable matched all 8 drafts
  that several Opus passes had left; `docs/history.md`).
- Compiler: mwccarm 2.0/sp1p5, except the functions in
  `tools/compiler_overrides.txt` (six: five need sp1p6, the NitroSDK
  printf func_0201149c sp1p2). Our wibo starts it at 53-bit x87 precision
  as Windows does (`tools/wibo/x87-precision.patch`, 2026-10-26): with a
  stock 64-bit wibo, func_0201368c's switch builds wrong. Precision-only
  experiments: `WIBO_X87_PRECISION=64`; caches key on it.
- Headless player works on the original and the rebuilt ROM (Playing,
  below). Native macOS target (spec Task 6) not started.

## Current round

- Stopped at the user's 19:00 limit on 2026-11-23. Batches 1188-1195
  (one function each) matched all 8 drafts claude owned; all landed, no
  agent running, no claude claim open. Round notes: `docs/history.md`.
- func_ov003_0213a300 (the last C draft, not claude's): `blockmodel.py
  post` shows no order difference left, only two swapped registers at
  0x238/0x23c (r1/r2) and the compare direction at 0x248 that follows
  from them; `alias.py bases` finds no section-base word; `sweep.py`
  finds no compiler version or pragma change that helps. `renumber.py`:
  the model is exact; numbering `w` (v172) after the `q->w48` load
  (v173) on line 93 gives the ROM's registers at both loads and the
  store, but the source must also produce the mirrored compare
  (`cmp q->w48, w` + `strlt`); `if (q->w48 < w)` alone scores 4.
- Tools written on 2026-11-23 from the agents' private scripts, each
  validated against real compiles (docstrings say what is exact):
  `sweep.py` (compiler versions and pragma changes for a draft),
  `spill.py` (block loop weights, spill costs L/D/C, picks, cost
  what-ifs), `blockmodel.py` (first-schedule picks, 100-pcode cuts,
  post-allocation replay with the ROM's registers), `alias.py` (memory
  aliases, overlap queries, section-base scan), `renumber.py` (is the
  colour model exact; vreg renumberings that give the ROM's registers;
  the ordering spec to write source against).
- Not done: a first-schedule what-if (reordered statements, moved cut)
  in `blockmodel.py`; `match.py add` for a file with data sections.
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
