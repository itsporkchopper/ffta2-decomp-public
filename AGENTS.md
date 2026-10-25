# ffta2-decomp

Matching decompilation of Final Fantasy Tactics A2 (Nintendo DS, USA). The
goal is C source under `src/` that rebuilds a ROM byte-identical to the
original (SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`).

Read `docs/HANDOFF.md` first: progress, round status, open problems and
next steps.

## Layout

- `src/<module>/<func>.c`: one function per file (`main`, `itcm`,
  `ov000`-`ov015`; Thumb functions use `.thumb.c`). Unregistered drafts of
  unmatched functions live here too.
- `config/usa/arm9/`: dsd config. `symbols.txt` and `relocs.txt` describe
  the ROM; `delinks.txt` lists registered (matched) sources.
- `include/types.h`: shared types (u8/u16/u32/s8/s16/s32/BOOL/fx32).
- `tools/`: `match.py` (per-function check/score/register), `search.py`
  (variant search), `callargs.py` (`match.py args`), `batches_by_score.py`
  (batch generation), `integrate.sh` (full build + SHA-1 gate),
  `records.py`, `ingest.py` (folds batch reports from build/reports/ into
  the records), `diffkind.py` and `siblings.py` (`match.py diff`,
  `match.py siblings`), `mkelf.py` and `ghidra_export.py` (symbolised ELFs
  of the original code; Ghidra pseudocode cache in `build/ghidra/c/`),
  `board.py` (shared feed of confirmed fixes for agents
  running at the same time), `permute.py`, `configure.py`, `renames.txt` (runtime
  helper names), `asm_functions.txt` (hand-written asm, never decompile).
- `docs/`: `HANDOFF.md` (state), `matching-guide.md` (recipes by symptom
  and the "Still open" list), `batch-log.md` (per-batch lessons archive),
  `attempts.tsv` (what was tried on each unmatched function),
  `agent-prompt.md` (batch agent prompts).
- `blobs/`: compressed ROM and compiler, used by `tools/setup.sh`.
- Gitignored: `build/` (`batches/`, `search/`, `asm_ref/`, the ROM build),
  `extern/` (decomp-permuter, melonDS), `tools/bin/`.

## Setup

`sh tools/setup.sh` (macOS arm64 or Linux x86_64) fetches wibo, dsd and
objdiff, unpacks the ROM and mwccarm 2.0/sp1p5 from `blobs/`, configures
and builds. Needs python3, ninja, arm-none-eabi binutils, git, curl.

## Matching one function

```
python3 tools/match.py info FUNC      # module, address, size, mode, source path
python3 tools/match.py asm FUNC       # original disassembly
python3 tools/match.py args FUNC      # per call: registers the ROM sets vs what the callee reads and the draft passes
python3 tools/match.py diff FUNC      # kind of difference left: size, pool, registers, slots, schedule, mixed
python3 tools/match.py siblings FUNC  # matched functions with similar callees and shape
python3 tools/match.py check FUNC     # compile and diff against the ROM
python3 tools/match.py score FUNC [variant.c]   # one number; 0 = match
python3 tools/search.py FUNC          # pragma/type/order/declaration/rewrite search -> build/search/FUNC/best.c
python3 tools/match.py add FUNC       # register; refuses unless it matches
cat build/ghidra/c/FUNC.c             # Ghidra pseudocode of the original (python3 tools/ghidra_export.py builds the cache)
```

For a structurally wrong draft or a function written from scratch, read the
Ghidra pseudocode first: control flow, calls, constants and field offsets
(skill: `.claude/skills/using-ghidra-pseudocode`, also linked from
`.agents/skills`). It is not source: keep this project's types and names.

Before working on a function: `grep FUNC docs/attempts.tsv`, and read
`docs/matching-guide.md` (recipes by symptom). `grep` `docs/batch-log.md`
for a function or pattern; it is too long to read whole.

## Rules

- A match is byte-identical, with every relocation pointing at the same
  target. `check` must print MATCH; the full build is the final proof.
- Register only with `match.py add` (or `remove`). Never edit `config/` by
  hand.
- One function per file, named exactly as in `symbols.txt`; declare
  callees and data as `extern` with their `symbols.txt` names. No inline
  asm. No game text, dialogue or asset bytes in source files.
- The compiler is mwccarm 2.0/sp1p5 with the flags in `tools/configure.py`.
  Only that version is in `blobs/`; there is no per-file override.
- Skip functions listed in `tools/asm_functions.txt`.
- Full build: `sh tools/integrate.sh` applies `tools/renames.txt`,
  configures, runs ninja, and exits non-zero unless the OK SHA-1 line
  prints. It takes 6-15 minutes; never run two at once.
- Commit only after a passing build, with terse conventional messages
  (`src:`, `tools:`, `docs:`, `config:`). Commit `tools/` and `docs/`
  changes separately from `src/` matches. No co-author or attribution
  lines. Push only to `origin main`.

## Running batches of parallel agents

The integrator procedure is `.claude/skills/running-matching-batches/
SKILL.md`; the agent prompts are in `docs/agent-prompt.md`. Batch agents
never run git, ninja, configure or dsd and never edit `config/`, `tools/`
or `docs/`; the integrator builds, commits and keeps the docs and
`docs/attempts.tsv` current. The machine has 10 cores: run 4-6 agents at
most, with `search.py -j 2` each.
