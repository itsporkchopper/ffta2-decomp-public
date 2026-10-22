# Handoff

State as of commit `src: match partial batches 012-024 (ov004-ov007)`.

## Where things stand

- Matching decomp: 348/7629 functions (4.6%), 55,156/1,508,502 bytes (3.7%).
  `ninja` rebuilds a ROM with the original SHA-1
  `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- Per module (`python3 tools/progress.py`):

  | module | funcs | notes |
  |---|---|---|
  | main | 0/6246 | not started; holds game code plus NitroSDK and MSL runtime |
  | itcm | 47/60 | |
  | ov000 | 47/81 | |
  | ov002 | 0/1 | |
  | ov003 | 66/116 | |
  | ov004 | 97/157 | |
  | ov005 | 49/74 | |
  | ov006 | 18/37 | |
  | ov007 | 22/295 | first pass in progress |
  | ov008-ov015 | 2/562 | not started (ov011 has 2) |

- 133 unregistered drafts sit in `src/` (files whose function is not yet
  marked `complete`). They are not built. Each is the best attempt so far;
  the next agent on that function should start from it.
- Headless player works on the original and the rebuilt ROM (see Playing).
- Native macOS target (spec Task 6) not started.

## Setup on a fresh checkout

`sh tools/setup.sh` (macOS arm64 or Linux x86_64) downloads wibo 1.2.0,
dsd v0.12.1 and objdiff-cli v3.8.2 into `tools/bin/`, clones
decomp-permuter with its venv into `extern/`, checks the ROM SHA-1, then
runs `configure.py` and `ninja`. Two inputs are not in git and must be
supplied: the ROM (`baserom.nds`, or `FFTA2_ROM=/path`) and the compiler
directory `tools/bin/mwccarm/2.0/sp1p5/` (or `FFTA2_MWCC=/path`). System
packages: python3, ninja, arm-none-eabi binutils, git, curl
(Debian: `apt-get install -y ninja-build binutils-arm-none-eabi`).

The headless player additionally needs `extern/melonDS` (melonDS 1.1 clone):

```
cmake -S tools/headless -B build/headless -G Ninja -DCMAKE_BUILD_TYPE=Release
ninja -C build/headless ffta2-play
```

On macOS wibo is x86_64 and runs under Rosetta 2. No Wine.

## The matching loop

Per-function workflow and compiler idioms: `docs/matching-guide.md`. Read
all of it, including "Lessons from earlier batches"; every batch has added
to that list.

Orchestration (what the previous sessions did):

1. `python3 tools/batches.py` writes `build/batches/NNN.txt` (unmatched
   functions over 4 bytes, grouped per module, max 40 functions or 0x1800
   bytes). It deletes the old batch files and renumbers, so regenerate only
   between rounds, never while agents are running.
2. Dispatch one background agent per batch (sonnet; up to 8 at once) with
   the prompt in `docs/agent-prompt.md`, substituting the batch number.
3. When an agent reports: `sh tools/integrate.sh`. It applies
   `tools/renames.txt`, regenerates `build.ninja`, builds, and prints the
   SHA-1 line plus the progress total. Expect `OK build/ffta2_usa.nds ...`.
4. Commit: `git add -A && git commit -m "src: match batch NNN (<module>)"`.
5. Append any reusable lesson from the agent's NOTES to the end of
   `docs/matching-guide.md`.
6. Start the next batch in the freed slot.

If the SHA-1 breaks after an integration: remove that batch's new
`delinks.txt` entries one at a time (`python3 tools/match.py remove FUNC`)
until it returns.

If the link fails with `Undefined : "_fxxx"`: the compiler called a runtime
helper the ROM still names `func_XXXXXXXX`. `python3 tools/fix_undefined.py`
finds the original target, renames it in `symbols.txt` and sources, and
appends to `tools/renames.txt`.

### Permuter

`python3 tools/permute.py sweep SECONDS JOBS FUNC...` sets up
`build/permuter/FUNC/` from the current draft (target object assembled from
the dsd disassembly) and runs decomp-permuter time-boxed per function. A
score-0 output in `build/permuter/FUNC/output-0-*/source.c` still has to pass
`match.py check FUNC that/source.c`; then clean it up into `src/` and `add`.
Only the integrator runs it (CPU heavy); batch agents are told not to.

### Batches left unfinished

The last session ended with 8 agents mid-run on old batches 012, 013 (ov004),
017, 018, 020 (ov005), 021 (ov006), 023, 024 (ov007). Their registered
matches were integrated and committed; their unmatched work survives as
drafts. Regenerating batches puts the remaining functions back into new
batches automatically.

Suggested order: finish ov007 (273 left), then ov008-ov015, ov011 (235),
then `main`.

## Known failure patterns (open problems)

- Register allocation only. Most unmatched drafts have correct structure
  and scheduling but a different register assignment (callee-saved order,
  ip vs r2, etc.). Agents tried declaration-order permutation scripts
  (`match.py check FUNC /path/variant.c` checks an alternate file) with
  partial success. Not tried yet: decomp-permuter (cloned into
  `extern/decomp-permuter`, not wired up; it needs a compile script that
  calls wibo+mwccarm and a scorer reading `match.py check`'s diff count).
- Switch decision trees: `switch` on {1,4,5,12,13} compiles to a split at
  12, while the ROM splits at 5 (`func_ov004_0213b380`,
  `func_ov005_02137160`, `func_ov005_021376b8`). No case order or compiler
  version tried so far reproduces it. Possibly a different source form
  (nested switch or if-chain around a switch); unresolved.
- Conditional-move order (`movmi #0` before `movpl #1`) and abs/sign
  sequences (`func_ov004_02132fe0`, `func_ov004_021369a4`,
  `func_ov004_02136d70`).
- Large functions (e.g. `func_ov004_02134948` at 0xc80,
  `func_ov004_0213d284` at 0x9e0) have full drafts that differ
  in stack spill layout.

## Symbol-table fixes

`dsd` occasionally splits a function's epilogue (`add sp; pop` after a
backward `b` loop) into its own symbol, which makes the function impossible
to match. `python3 tools/find_fragments.py` lists them;
`--merge` folds them back. 18 were merged already (total function count went
from 7647 to 7629). Rerun it if new symbols are added.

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

Savestates in `build/` (gitignored, local only): `st_named` (after name
entry), `st_class`, `st_portal`, `st_forest`, `st_battle1` (first battle
command menu). The RTC is fixed to 2008-06-24 12:00 and the JIT is off, so
runs are deterministic. Known RAM addresses: `docs/ram-map.md` and
`tools/ram_map.json`.

Use the player to check that the rebuilt ROM still plays after large
integrations; the SHA-1 check already proves byte identity.

## Other notes

- REA (reverse-engineer-anything): the MCP `binary_session` hung twice;
  the CLI (`npx -y rea-agents@6.4.0`) works but has no usable engine here.
  Ghidra is not installed. Hopper opens via a symlink
  `/Applications/Hopper Disassembler.app` -> `~/Applications/...` (created
  last session; delete it to undo) but makes no procedures from ELF symbols.
  It was never needed: `match.py asm` gives the disassembly.
- `-nodead` in the link flags is required: ov015 is unreferenced and would
  be stripped.
- `tools/fix_header.py` fills the secure-area CRC (guarded by the
  secure-area SHA-1) and header CRC.
- Spec: `docs/superpowers/specs/2026-10-12-ffta2-decomp-design.md`.
  Plan: `docs/superpowers/plans/2026-10-12-ffta2-decomp.md` (Task 4 is the
  matching loop above; Tasks 5-6 not started).
