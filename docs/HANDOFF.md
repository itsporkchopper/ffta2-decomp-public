# Handoff

State as of commit `docs: update handoff for cloud continuation` (2026-10-22).
Remote: `origin` = https://github.com/joe-b-coleman/ffta2-decomp (private).

## Where things stand

- Matching decomp: 594/7629 functions (7.8%), 94,804/1,508,502 bytes (6.3%).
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
  | ov004 | 98/157 | |
  | ov005 | 51/74 | |
  | ov006 | 19/37 | |
  | ov007 | 232/295 | first pass nearly done (batches 025-027 were cut short) |
  | ov008 | 32/70 | first pass in progress (batches 028-032 were cut short) |
  | ov009-ov015 | 2/492 | not started (ov011 has 2) |

- 193 unregistered drafts sit in `src/` (files whose function is not yet
  marked `complete`). They are not built. Each is the best attempt so far;
  the next agent on that function should start from it. Most differ only
  in register allocation.
- Headless player works on the original and the rebuilt ROM (see Playing).
- Native macOS target (spec Task 6) not started.

## Setup on a fresh checkout

`sh tools/setup.sh` (macOS arm64 or Linux x86_64) downloads wibo 1.2.0,
dsd v0.12.1 and objdiff-cli v3.8.2 into `tools/bin/`, clones
decomp-permuter with its venv into `extern/`, checks the ROM SHA-1, then
runs `configure.py` and `ninja`. The ROM and the compiler come from
`blobs/baserom.nds.xz` and `blobs/mwccarm-2.0-sp1p5.tar.xz` (committed;
`FFTA2_ROM=/path` and `FFTA2_MWCC=/path` override). Only mwccarm 2.0/sp1p5
is in `blobs/`; other compiler versions exist only on the original Mac. System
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

The 2026-10-22 session was paused with agents mid-run on batches 025, 026,
027 (ov007) and 028-032 (ov008). Their registered matches were integrated and
committed; their unmatched work survives as drafts. Regenerate batches
(`python3 tools/batches.py`) before the next round; it puts the remaining
functions back into new batches automatically. Batches 000-017 of that round
were leftovers from earlier sessions (all register-allocation near misses)
and were not re-dispatched.

Suggested order: finish ov007 and ov008, then ov009-ov015 (ov011 has 235),
then `main`. Run `tools/permute.py sweep` on the 2-3-diff drafts between
rounds (the first sweep matched `func_ov006_02133edc`; `func_01ff878c` and
`func_01ff8aa0` stayed at score 60 after 8 minutes each; the rest of that
list was not reached).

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
- Conditional-move order: 34 ROM functions have `movne rX, #0; moveq rX, #1`
  and none is matched. mwcc emits `moveq #1; movne #0` for every source
  form tried (`== 0`, `!x`, `? :`, if/else assign, pointer compare, `> 0`
  on u32) and with every compiler version in `tools/bin/mwccarm`. Example:
  `func_ov003_0213ec1c`. Also `movmi #0` before `movpl #1` and abs/sign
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
