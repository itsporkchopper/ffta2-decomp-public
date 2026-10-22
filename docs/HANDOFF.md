# Handoff

State as of commit `docs: update handoff after cloud session` (2026-10-22).
Remote: `origin` = https://github.com/joe-b-coleman/ffta2-decomp (private).

## Where things stand

- Matching decomp: 2004/7629 functions (26.3%), 312,844/1,508,502 bytes
  (20.7%). `ninja` rebuilds a ROM with the original SHA-1
  `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- Per module (`python3 tools/progress.py`):

  | module | funcs | notes |
  |---|---|---|
  | main | 919/6246 | batches 050-080 done (0x02000000-0x02024b00); 081-250 not started |
  | itcm | 47/60 | leftovers only (register-allocation near misses) |
  | ov000 | 47/81 | leftovers only |
  | ov002 | 0/1 | |
  | ov003 | 66/116 | leftovers only |
  | ov004 | 98/157 | leftovers only |
  | ov005 | 51/74 | leftovers only |
  | ov006 | 19/37 | leftovers only |
  | ov007 | 260/295 | first pass done |
  | ov008 | 59/70 | first pass done |
  | ov009 | 14/18 | first pass done |
  | ov010 | 14/15 | first pass done |
  | ov011 | 210/237 | first pass done |
  | ov012 | 70/76 | first pass done |
  | ov013 | 121/137 | first pass done |
  | ov014 | 4/4 | complete |
  | ov015 | 5/5 | complete |

- About 290 unregistered drafts sit in `src/` (files whose function is not
  marked `complete`). They are not built. Each is the best attempt so far;
  the next agent on that function should start from it. Most differ only
  in register allocation or conditional-move order.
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

The 2026-10-22 cloud session ran a full first pass over ov007-ov015 and
`main` batches 050-080 (batch numbers from the `batches.py` run at the start
of that session). Every dispatched batch reported and was integrated; none
is mid-run. Batches 000-017 (itcm, ov000-ov006 leftovers, all near misses)
were not re-dispatched. Regenerate with `python3 tools/batches.py` before the
next round: it drops matched functions and renumbers, so the remaining
`main` functions above 0x02024b00 come first after the leftovers.

Suggested order: `main` (about 5300 functions left, mostly game code above
0x02024b00), then a second pass over the near-miss drafts with
`tools/permute.py sweep`. The permuter was not run this session.

Integrator notes from that session:
- Agents can register a function while the integrator builds; a half-written
  file can make one `ninja` run abort with no error text. Rebuild once
  before investigating, and never commit unless the `OK ... 7ec7646c...`
  line printed.
- Agents leave drafts and registrations uncommitted while running; an
  integrate + commit at any point is safe if the SHA-1 line is OK.
- When `check` says `X is not a symbol` for a compiler runtime name, the
  original `bl` target on that diff line is the address to name. Named so
  far: `_ll_sdiv`, `_ll_udiv`, `_ull_mod`, `_u32_div_f`, `_dadd`, `_dsub`,
  `_dmul`, `_ddiv`, `_dgr`, `_deq`, `_dls` (see tools/renames.txt). dsd
  labels inside functions are exported, so a secondary entry point can be
  renamed in symbols.txt directly; the remaining entry labels are named
  `func_XXXXXXXX` (kind:label).
- `_ll_ufrom_d` (probably 0x02017f6c) and the int/double converters
  func_02017ff8 / func_02017f20 are still unnamed.
- In `docs/agent-prompt.md` replace the repo path with the local checkout
  path (`/home/user/ffta2-decomp` in the cloud container).

## Known failure patterns (open problems)

- Register allocation only. Most unmatched drafts have correct structure
  and scheduling but a different register assignment (callee-saved order,
  ip vs r2, etc.). Agents tried declaration-order permutation scripts
  (`match.py check FUNC /path/variant.c` checks an alternate file) with
  partial success. `#pragma opt_lifetimes off` plus a declaration-order
  search fixed many more in the 2026-10-22 session. decomp-permuter is
  wired up (`tools/permute.py`) but has only had one short sweep.
- Switch decision trees: `switch` on {1,4,5,12,13} compiles to a split at
  12, while the ROM splits at 5 (`func_ov004_0213b380`,
  `func_ov005_02137160`, `func_ov005_021376b8`). No case order or compiler
  version tried so far reproduces it. Possibly a different source form
  (nested switch or if-chain around a switch); unresolved.
- Conditional-move order: partly solved.
  `switch (x) { default: return 0; case 0: return 1; }` and the other
  switch-with-default spellings in the matching guide give the ROM's order;
  a straight-line `f = (x != C)` still cannot. Original note: 34 ROM
  functions have `movne rX, #0; moveq rX, #1`; mwcc emits
  `moveq #1; movne #0` for every plain source form tried (`== 0`, `!x`, `? :`, if/else assign, pointer compare, `> 0`
  on u32) and with every compiler version in `tools/bin/mwccarm`. Example:
  `func_ov003_0213ec1c`. Also `movmi #0` before `movpl #1` and abs/sign
  sequences (`func_ov004_02132fe0`, `func_ov004_021369a4`,
  `func_ov004_02136d70`).
- Absolute constants: the ROM sometimes loads a bare constant (0, 0x400,
  0x1000; SDK stack sizes) from the literal pool with no relocation, which
  mwcc always folds into `mov`. These need absolute linker symbols
  (func_020067c4, func_020067f8, func_02006eec, func_02007dd4, main).
- Two pool entries for one address that mwcc merges (func_0201f5bc).
  Sometimes `data_before + 4` works around it.
- The `n >= 0` flag next to `abs(n)` (alloc wrapper func_0201f134): the ROM
  has `movmi #0` before `movpl #1`; open in several ov011 and main drafts.
- Sparse-switch split pivot (func_020040e8, func_0201368c printf core).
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
