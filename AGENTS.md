# ffta2-decomp

Matching decompilation of Final Fantasy Tactics A2 (Nintendo DS, USA). The
goal is C source under `src/` that rebuilds a ROM byte-identical to the
original (SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`).

Read `docs/HANDOFF.md` first (current state and round), then run
`python3 tools/status.py` for live numbers: progress, landings, agent
branches, the batch queue and running processes.

## Layout

- `src/<module>/<func>.c`: one function per file (`main`, `itcm`,
  `ov000`-`ov015`; Thumb functions use `.thumb.c`). Unregistered drafts of
  unmatched functions live here too.
- `config/usa/arm9/`: dsd config. `symbols.txt` and `relocs.txt` describe
  the ROM; `delinks.txt` lists registered (matched) sources.
- `include/types.h`: shared types (u8/u16/u32/s8/s16/s32/BOOL/fx32).
- `tools/`: each tool's docstring says what it does and how to call it.
  Matching: `match.py` (check/score/add plus brief, lines, regs, args,
  diff, siblings), `search.py` (variant search; shared history in
  `searchhist.py`), `permute.py`, `ghidra_export.py` (pseudocode cache
  in `build/ghidra/c/`). Coordination: `claim.py` (batch queue),
  `status.py` (project state), `msg.py` (messages), `board.py` (confirmed
  fixes), `worktree.sh`, `land.sh`. Records: `ingest.py`, `records.py`.
  Planning: `census.py` (unmatched code by kind of difference),
  `regions.py` (split a large function between agents),
  `batches_by_score.py`. Data: `renames.txt` (runtime helper names),
  `asm_functions.txt` (hand-written asm, never decompile).
- `docs/`: `HANDOFF.md` (current state, integrator-owned), `sessions/`
  (one current-state note per working session), `history.md` (earlier
  rounds; grep it), `matching-guide.md` (recipes by symptom and the
  "Still open" list), `batch-log.md` (per-batch lessons archive),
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
python3 tools/match.py brief FUNC     # start here: score, diff kind, guide sections, attempts, board posts, calls, siblings
python3 tools/match.py asm FUNC       # ROM disassembly
python3 tools/match.py args FUNC      # per call: registers the ROM sets vs what the callee reads and we pass
python3 tools/match.py diff FUNC      # kind of difference left: size, pool, registers, slots, schedule, mixed
python3 tools/match.py lines FUNC     # source lines whose code differs; aim edits and search.py --focus there
python3 tools/match.py regs FUNC      # variables in a different register than the ROM uses
python3 tools/xray.py FUNC            # why each value got its register (the compiler's allocator), what-ifs
python3 tools/match.py align FUNC     # instructions only one side has (registers ignored): size gaps
python3 tools/match.py siblings FUNC  # matched functions with similar callees, shape
python3 tools/match.py check FUNC     # compile, diff against the ROM
python3 tools/match.py score FUNC [variant.c]   # one number; 0 = match
python3 tools/search.py FUNC          # pragma/type/order/declaration/rewrite search -> build/search/FUNC/best.c
python3 tools/match.py add FUNC       # register; refuses unless it matches
cat build/ghidra/c/FUNC.c             # Ghidra pseudocode of the original (tools/ghidra_export.py builds it)
```

For a structurally wrong draft or a function written from scratch, read the
Ghidra pseudocode first: control flow, calls, constants and field offsets
(skill: `.claude/skills/using-ghidra-pseudocode`, also linked from
`.agents/skills`). It is not source: keep this project's types and names.

Before working on a function run `match.py brief FUNC` (it includes the
function's `attempts.tsv` row, board posts and batch-log mentions), and
read `docs/matching-guide.md` (recipes by symptom) once per session.
`grep` `docs/batch-log.md` and `docs/history.md` for a function or
pattern; they are too long to read whole.

## Rules

- A match is byte-identical, with every relocation pointing at the same
  target. `check` must print MATCH; the full build is the final proof.
- Register only with `match.py add` (or `remove`). Never edit `config/` by
  hand.
- One function per file, named exactly as in `symbols.txt`; declare
  callees and data as `extern` with their `symbols.txt` names. No inline
  asm. No game text, dialogue or asset bytes in source files.
- The compiler is mwccarm 2.0/sp1p5 with the flags in `tools/configure.py`.
  `tools/compiler_overrides.txt` lists the few functions built with another
  version (sp1p6, sp1p2); the build, `match.py`, `search.py` and
  `permute.py` all honour it, and `blobs/` has those compilers. Add an
  entry only for a function that matches under that version and not under
  sp1p5 (check with `MWCC=2.0/sp1p2 python3 tools/match.py check FUNC`).
- Skip functions listed in `tools/asm_functions.txt`.
- Commit messages are terse conventional plain English (`src:`, `tools:`,
  `docs:`, `config:`). Commit `tools/` and `docs/` changes separately from
  `src/` matches. No co-author or attribution lines.
- The tools must run on Python 3.9 (macOS `/usr/bin/python3`) and newer.
  Run `sh tools/selftest.sh` before committing a change to `tools/`.

## Branches, landing and records

Every agent, Claude or Codex, works in its own worktree on its own branch,
never in the main checkout:

```
sh tools/worktree.sh NAME     # ../ffta2-decomp-NAME on branch agent/NAME, shares the ROM, toolchain and build/ cache
```

Take work from the batch queue rather than from chat messages:

```
python3 tools/claim.py next --as NAME [--group far-big]   # claim the next open batch; prints its file and prompt variant
python3 tools/claim.py done NNN --as NAME                 # after writing build/reports/NNN.json
python3 tools/claim.py release NNN --as NAME              # giving it back unfinished
python3 tools/claim.py list [--as NAME]                   # queue state; --as shows your open claims (resume with these)
```

Out of work: `claim.py next` then messages the coordinator for you; wait
with `msg.py wait --as NAME`. Never start unclaimed work or make batches.

Sessions talk through `tools/msg.py` (shared by every worktree). The
Claude integrator is `claude`; Codex sessions use their branch name
(`codex-a`, `codex-b`). Run `msg.py read --as NAME` when you start, before
each batch and before going idle, and answer what is addressed to you:

```
python3 tools/msg.py read --as NAME              # unread messages to NAME or to all
python3 tools/msg.py send TO "text" --as NAME    # TO: a session name or all
python3 tools/msg.py wait --as NAME [SECONDS]    # block until a message arrives
```

Commit drafts and matches on that branch as you go (`match.py add` updates
the branch's `delinks.txt`). Agents never run the full build or push.

The integrator lands branches on main through the SHA-1-gated build:

```
sh tools/land.sh --push agent/NAME...   # merge in the landing worktree, build, fast-forward main, push
```

`delinks.txt`, `docs/attempts.tsv`, `docs/batch-log.md` and
`tools/asm_functions.txt` merge with git's union driver, so parallel
branches that each append registrations or records merge cleanly. The main
checkout belongs to the integrator and stays clean; `land.sh` cannot
fast-forward it over local edits to the landed files.

Records have one writer, the integrator. When a batch is done, write
`build/reports/NNN.json` (format in `docs/agent-prompt.md`) instead of
editing `docs/attempts.tsv` or `docs/batch-log.md`; the integrator folds it
in with `python3 tools/ingest.py NNN`. A session that coordinates its own
workers (a Codex session) also ingests its reports on its branch.

`docs/HANDOFF.md` belongs to the main checkout's integrator; sessions do
not append to it. A long-running session keeps its state in
`docs/sessions/NAME.md`: what it owns, what is in progress, where its
evidence is, what comes next. Overwrite it to describe the present (40
lines at most); do not append a log. Finished-round history goes to
`docs/history.md`. `tools/selftest.sh` enforces size budgets on the docs
every agent reads whole (`HANDOFF.md`, `matching-guide.md`, `AGENTS.md`):
when one is over, merge or move text, do not raise the budget.

The integrator procedure is `.claude/skills/running-matching-batches/
SKILL.md`; batch agent prompts are in `docs/agent-prompt.md`. Batch agents
never run git (except committing on their own branch when the integrator
asks), ninja, configure or dsd, and never edit `config/`, `tools/` or
`docs/`. The machine has 10 cores: run 4-6 agents at most, with
`search.py -j 2` each.
