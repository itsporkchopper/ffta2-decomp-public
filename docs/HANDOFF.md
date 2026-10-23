# Handoff

State as of 2026-10-23 (local session, sonnet batch agents).
Remote: `origin` = https://github.com/joe-b-coleman/ffta2-decomp (private).

## Where things stand

- Matching decomp: 6471/7626 functions (84.9%), 879,096/1,508,502 bytes
  (58.3%). `ninja` rebuilds a ROM with the original SHA-1
  `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- Per module (`python3 tools/progress.py`):

  | module | funcs | notes |
  |---|---|---|
  | main | 5386/6243 | first pass over every batch done (round 1 ended at batch 207) |
  | itcm | 47/60 | leftovers only |
  | ov000 | 47/81 | 34 unmatched, all without drafts (check: stubs or asm?) |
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

- Remaining unmatched functions over 4 bytes, by best-draft score
  (`match.py score`, aligned instruction diffs): about 237 without a draft
  (mostly large functions agents skipped), 183 at score 4 or less, 387 at
  5-20, 314 above 20. Drafts sit unregistered in `src/`; the next agent on a
  function starts from its draft.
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

### Round status and next steps

Round 1 (2026-10-23) dispatched every batch from one `batches.py` run
(000-207) except the leftovers 000-038 in itcm/ov000-ov006 and early `main`.
All dispatched batches reported and were integrated.

Round 2 plan (`python3 tools/batches_by_score.py 300` writes these groups): do not reuse `batches.py` output as is (it mixes 2-diff near
misses with huge never-attempted functions in address order). Build custom
batch files from a fresh score scan instead:
1. No draft, size below ~0x400: 30-40 per batch, normal prompt (fresh code
   converts at 70-90%).
2. Score 4 or less: ~15 per batch, prompt told these are near misses: run
   the pragma-subset sweep first, then a declaration/statement order search
   scored with `match.py score`; stop quickly if the diff is one of the
   open patterns below.
3. Score 5-20: same, ~15 per batch.
4. No draft, size 0x800 and up: 2-4 per batch so they get a real attempt
   (bytes are well behind functions).
5. Score above 20 last.
Exclude the Thumb BIOS stubs at 0x02000000-0x02000800. Spot-check the
ov000/ov003 no-draft functions with `match.py asm` first; they may be stubs
or hand-written asm. Run `tools/permute.py sweep` on score-4-or-less
stragglers after the agent pass, not instead of it.

Integrator notes:
- `sh tools/integrate.sh` exits non-zero unless the build prints the OK
  SHA-1 line; run `(sh tools/integrate.sh || sh tools/integrate.sh) && git
  commit ...`. A run can fail once when it catches an agent mid-write.
- A full build now takes 6-10 minutes (link step). Integrate several
  finished batches per build, in the background, never two at once.
- Agents sometimes leave background work running after reporting; stop
  them with TaskStop. Delete stray `src/**/* *` files (now gitignored).
- Never `git commit -a` while agents run: it commits their `delinks.txt`
  registrations without the new source files. Commit with `git add -A`
  right after a passing integrate, or commit named paths only.
- `match.py add` takes several names; earlier it silently ignored all but
  the first, which left exact matches unregistered. After a round, scan
  drafts with `match.py score` and `add` any that score 0.
- Runtime helpers named so far (tools/renames.txt): `_ll_sdiv`, `_ll_udiv`,
  `_ull_mod`, `_u32_div_f`, `_dadd`, `_dsub`, `_dmul`, `_ddiv`, `_dgr`,
  `_deq`, `_dls`, `_ffltu`, `_ffixu`. Still unnamed: `_ll_ufrom_d`
  (probably 0x02017f6c), func_02017ff8, func_02017f20.

## Known failure patterns

Solved this session (recipes in docs/matching-guide.md):
- Absolute literal-pool constants with no relocation: `extern char
  abs_0000000b[]; f((s32)abs_0000000b);` (tools/lcf_abs.py defines the
  symbols in the LCF; `check` accepts them).
- Two pool entries for one data symbol: refer to the second through a
  neighbouring symbol plus an offset (`data_0211d2b4 - 8`).
- Sparse switch with a different split pivot: write the dispatch as
  explicit gotos in the ROM's compare order.
- dsd missed relocations after a mid-function literal pool
  (func_020cceb0): add `arm_call` lines to relocs.txt after verifying the
  `bl` targets.
- Split `bx lr` epilogue symbols after a function ending in `b`:
  `find_fragments.py --merge` now detects them.

Still open:
- Register allocation where the ROM gives an earlier-defined local or a
  param the lower callee-saved register; declaration permutation does not
  fix it.
- The `n >= 0` flag next to `abs(n)` in calls to the alloc wrapper
  func_0201f134: the ROM emits the `#0` conditional move first. Every
  compiler version and ~35 spellings were tried (2 diffs remain).
- Loop-init `mov rI,#0` scheduled before an lsl/orr or address add in the
  ROM and after it in mwcc output.
- `add r0,base,#K; ldrb [r0,idx]` for a small array at an offset with a
  variable index (mwcc folds the offset).
- Large spill-heavy functions (0x800+ bytes) whose stack slot choice and
  callee-saved assignment differ throughout.

## Symbol-table fixes

`dsd` occasionally splits a function's epilogue (`add sp; pop`, or a lone
unreachable `bx lr` after a backward `b`) into its own symbol, which makes the function impossible
to match. `python3 tools/find_fragments.py` lists them;
`--merge` folds them back. 21 were merged so far (total function count went
from 7647 to 7626). Rerun it if new symbols are added.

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
