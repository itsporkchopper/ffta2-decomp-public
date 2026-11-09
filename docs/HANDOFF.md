# Handoff

Current state for a new session. The main checkout's integrator owns this
file and keeps it to the present: sessions keep their own state in
`docs/sessions/NAME.md`, and earlier rounds, model comparisons and
finished passes are in `docs/history.md` (grep it). Live numbers:
`python3 tools/status.py`.

Remote: `origin` = https://github.com/joe-b-coleman/ffta2-decomp (private).

## Where things stand

- 96.8% of functions and 91.9% of code bytes match (2026-11-09;
  `tools/status.py` or `tools/progress.py` for the current figures).
  `ninja` rebuilds a ROM with the original SHA-1
  `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- 246 functions are unmatched; 124 of them are hand-written assembly
  (`tools/asm_functions.txt`). The best drafts of the rest sit
  unregistered in `src/`; the next agent on a function starts from its
  draft and its `docs/attempts.tsv` row (`match.py brief FUNC`).
  `tools/census.py` splits them by kind: 56% of the bytes are schedule
  differences, 17% registers.
- Large functions hold much of the unmatched bytes: in the 2026-10-30
  batches, the 9 functions of 0x800 bytes or more are 33% of them.
- Game code (main >= 0x0201d9d0 and the overlays) was built without loop
  rotation: write loops as for/while under `#pragma opt_rotateloops off`
  (`docs/research/game-build-flags.md`; the guide's "Loop shape").
- Model: Claude batch agents run on Opus at effort max (A/B in
  `docs/history.md`; `docs/agent-prompt.md`).
- Compiler: mwccarm 2.0/sp1p5, except the functions in
  `tools/compiler_overrides.txt` (func_0206e8f8 needs sp1p6, the NitroSDK
  printf func_0201149c sp1p2). Our wibo starts it at 53-bit x87 precision
  as Windows does (`tools/wibo/x87-precision.patch`, 2026-10-26): with a
  stock 64-bit wibo, func_0201368c's switch builds wrong. Precision-only
  experiments: `WIBO_X87_PRECISION=64`; caches key on it.
- Headless player works on the original and the rebuilt ROM (Playing,
  below). Native macOS target (spec Task 6) not started.

## Current round

- Batches 1059-1068 (2026-11-04): near 1059, mid 1060-1062, far
  1063-1064, far-big 1065-1066, then two targeted ones, cut 1067
  (100-pcode cuts) and spill 1068 (spill costs). All done and landed
  except far 1063, which Codex A still holds.
- The user paused Codex A, Codex B and mwccarm-rnd on 2026-11-05; each
  waits for the user's explicit resume. Do not assign them work before
  that. Their state: `docs/sessions/`.
- Codex A (`agent/codex-a`, `../ffta2-decomp-codex-a`) and Codex B
  (`agent/codex-b`, `~/.codex/worktrees/7053/ffta2-decomp`, its own
  `build/`) take batches with `claim.py next --as NAME`; queue:
  `python3 tools/claim.py list`.
- R&D: mwccarm-rnd (compiler model, coordinated by claude); rnd and
  pikmin are out of usage. Findings in `docs/research/`.
- What is left is near the tools' limit: the 2026-11-04 batches matched
  3 of the 60 functions tried (all in mid 1061-1062), and every
  straggler (score 3-6) has had several agents and searches. New
  matches came from a new cause (cut position, spill alias edges,
  narrow types), not from more search time.
- Due: fold the board posts since 2026-10-27 into the guide (it is 55
  bytes under its budget, so merge text first), `board.py clear`,
  `records.py prune`, then a `batches_by_score.py` run above 1069
  (skipping 1063).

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
