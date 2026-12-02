# History

Earlier rounds, model comparisons, finished session passes and solved
failure patterns. Moved here verbatim from `docs/HANDOFF.md` on 2026-10-25
when HANDOFF was cut down to current state; append finished rounds at the
end. Numbers and "current"/"next" wording below describe the time they
were written, not now. Grep it; it is not meant to be read whole.

## HANDOFF.md as of 2026-10-25

State as of 2026-10-25 (Codex A batches 900–914 active).
Remote: `origin` = https://github.com/joe-b-coleman/ffta2-decomp (private).

### Where things stand

- Matching decomp: 7177/7626 functions (94.1%), 1,161,528/1,508,502 bytes
  (77.0%). `ninja` rebuilds a ROM with the original SHA-1
  `7ec7646c527be6af87e3c7ab0ed454f952842001`.
- Per module (`python3 tools/progress.py`):

  | module | funcs | notes |
  |---|---|---|
  | main | 5902/6243 | near batches 601-603 and mid batch 604 done |
  | itcm | 55/60 | two clipping routines matched in batch 604 |
  | ov000 | 69/81 | leftovers only |
  | ov002 | 1/1 | complete |
  | ov003 | 93/116 | leftovers only |
  | ov004 | 135/157 | leftovers only |
  | ov005 | 69/74 | leftovers only |
  | ov006 | 34/37 | leftovers only |
  | ov007 | 281/295 | leftovers only |
  | ov008 | 64/70 | leftovers only |
  | ov009 | 16/18 | leftovers only |
  | ov010 | 15/15 | complete |
  | ov011 | 230/237 | leftovers only |
  | ov012 | 73/76 | leftovers only |
  | ov013 | 131/137 | leftovers only |
  | ov014 | 4/4 | complete |
  | ov015 | 5/5 | complete |

- Remaining unmatched functions over 4 bytes, by best-draft score at the
  start of round 2 (`match.py score`, aligned instruction diffs): about 237 without a draft
  (mostly large functions agents skipped), 183 at score 4 or less, 387 at
  5-20, 314 above 20. Drafts sit unregistered in `src/`; the next agent on a
  function starts from its draft.
- Headless player works on the original and the rebuilt ROM (see Playing).
- Native macOS target (spec Task 6) not started.

### Setup on a fresh checkout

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

### The matching loop

Per-function workflow and recipes by symptom: `docs/matching-guide.md`
(read all of it). Per-batch lessons: `docs/batch-log.md` (grep it). What
was tried per function: `docs/attempts.tsv`.

Orchestration: the current integrator procedure is the project skill
`.claude/skills/running-matching-batches/SKILL.md`. Round-1 history:

1. `python3 tools/batches.py` writes `build/batches/NNN.txt` (unmatched
   functions over 4 bytes, grouped per module, max 40 functions or 0x1800
   bytes). It deletes the old batch files and renumbers, so regenerate only
   between rounds, never while agents are running.
2. Dispatch one background agent per batch (round 1 used sonnet; use opus now, 4-6 at once) with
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

#### Permuter

`python3 tools/permute.py sweep SECONDS JOBS FUNC...` sets up
`build/permuter/FUNC/` from the current draft (target object assembled from
the dsd disassembly) and runs decomp-permuter time-boxed per function. A
score-0 output in `build/permuter/FUNC/output-0-*/source.c` still has to pass
`match.py check FUNC that/source.c`; then clean it up into `src/` and `add`.
Only the integrator runs it (CPU heavy); batch agents are told not to.

#### Round status and next steps

Round 1 (2026-10-23) dispatched every batch from one `batches.py` run
(000-207) except the leftovers 000-038 in itcm/ov000-ov006 and early `main`.
All dispatched batches reported and were integrated.

Round 2 (2026-10-23, `batches_by_score.py 300`): done through batch 362.
- 300-302 new-small: all SDK asm (listed in tools/asm_functions.txt).
- 303-305 new-small, 306-317 near (score 1-4), 318-343 mid (5-20),
  344-351 new-mid/new-big, 352-362 far (>20) dispatched and integrated.
  Matched per batch: new-small 40-70%, near 14-80%, mid about 25-50%,
  new-big 0, far 0-33%.
- Not dispatched: 351 (new-big, two ov003 functions), far 363-378.
- 390/391: callers of the alloc wrapper func_0201f134 (abs-flag recipe).
- Permuter sweep over 32 score-4-or-less drafts matched 6 (ported by hand;
  see the guide's "Permuter wins" lesson).
Model A/B (batches 401-402 near, 430-431 far; same prompts, balanced by
score): Opus matched 11/15 near and 3/12 far (far scores cut 66%); Sonnet
matched 5/15 near and 0/12 far (1%). Use Opus for remaining batches.
Round 3 (2026-10-23/24, `batches_by_score.py 400`, opus): 401-444 done and
integrated (6773 -> 7080). Matched per batch: near 8-15 of 15, mid 3-15 of
15, new-mid/new-big 1 of 4, far 0-10 of 12 (most 2-5). Not dispatched: far
445-455 were never dispatched; the 2026-10-24 rescan replaced them.

Process changes on 2026-10-24 (after round 3):
- `match.py score` counts relocations pointing at the wrong target and
  ignores pool words check accepts; earlier scores are not comparable.
- `match.py args FUNC`: per call, registers the ROM sets up vs what the
  callee reads and what the draft passes (flags likely hidden arguments).
- `tools/search.py FUNC`: shared pragma/type/order/declaration search with
  move-safety rules; replaces each agent's own scripts.
- `docs/matching-guide.md` is now recipes by symptom plus "Still open";
  the per-batch lessons moved verbatim to `docs/batch-log.md`.
- `docs/attempts.tsv`: per-function record of best score and what was
  tried; the integrator updates it from every UNMATCHED report.
- `batches_by_score.py` puts far drafts of 0x800+ bytes in their own
  `far-big` batches and writes `build/batches/index.txt` and `scores.txt`.

Round 4 initially used `batches_by_score.py 456` (376 functions over 4
bytes). Near batches 457-461 are integrated: 27/65 matched, bringing the
total to 7107 before this session. The old undispatched batch numbers were
replaced by the following rescan.

Current batches (`batches_by_score.py 600`, 349 functions over 4 bytes
before batch 601): 600 new-small (4), 601-603 near (38), 604-610 mid
(102), 611-624 far (166), 625-663 far-big (39, one each). Near batches
601-603 are complete: func_02084408, func_ov004_021339e0 and
func_ov007_02136304 matched. Mid batches 604-610 follow that near pass.
Keep the new-small/far/far-big groups for later.

Mid batch 604 is complete: 4/15 matched (func_01ff98bc, func_01ffa5b4,
func_02009e18, func_02025cbc). Draft improvements: func_020261f4 14 to 11,
func_0201368c 9 to 8, func_02035660 14 to 12. Next: 605 (mid, 15), then
606-610. Source checks and reports use scorer v2.

The user resumed dispatch for batches 600-632 using the Ghidra pseudocode
skill and GPT-6.1-Sol High workers. Scope: 33 batches, 318 functions;
601-604 already have completed reports and build-verified source commits.
Preserve those results rather than repeating their recorded attempts.
Current workers own 612, 613 and 614. Batches 600-611 have
completed reports (the earlier 601-604 results were preserved); newly
completed reports are audited and recorded. Next: 615-624 (far), then
625-632 (far-big). New searches use `--time 600 -j 2`.
All currently unmatched functions in scope have cached Ghidra pseudocode.
Read the skill and pseudocode before structural rewrites/from-scratch work;
confirm actual arguments, types and offsets against the ROM and sources.

Twenty-nine new source matches have been independently checked and
registered. All 29 passed checkpoint 5's full ROM gate:
7152/7626 functions (93.8%), 1,148,688/1,508,502 bytes (76.1%) with the
original SHA-1. All 7152 registered source hashes and config remained
unchanged through verification. This includes func_02049dac (612) and
func_02036454 (611). Source/tools/docs through checkpoint 4 were pushed;
the live manifest records checkpoint 5's integration commits.
Batch 600 matched 4/4; 605-609 matched 2/15, 8/15, 2/15, 3/15 and 5/15.
Batch 609's aligned total fell from 129 to 90; batch 610 completed 3/12
with aligned 149 to 78. Records are current for all 156 completed
functions across 600-611. Active 612-614 cover 36 functions; 615-632
have 126 remaining. Batch files and the manifest agree on all 318 names.
Batch 611 completed with one new match and two preserved batch 701
fixes; keep those credits separate. Its aligned instruction score total is 652 to 336.
Do not regenerate batch files.
The live manifest and integration state are
`build/reports/goal_600_632_state.json`.
A separate authorized session owns 633-663; its coordination note is
`build/reports/coordination_633_663.txt`. Preserve its live source/docs
changes and processes. Shared builds are serialized by live-process
checks. This session commits verified registered inputs and audited
completed drafts under the original commit/push authorization. A separate
800-828 pass uses the isolated 7053 worktree; consult
`build/reports/coordination_800_828_from_600_632.json` before reconciling
overlapping functions. Its search guard was verified current.

The user requested a model comparison, with a GPT-6.1-Sol integrator:

| batch | workers | matched | total draft score |
|---|---|---|---|
| 601 | inherited, then GPT-6-Astra High | 1/15 | 42 to 40 |
| 602 | GPT-6.1-Sol High throughout | 1/15 | 43 to 39 |
| 603 | GPT-6.1-Sol High throughout | 1/8 | 26 to 22 |
| 604 | GPT-6.1-Sol High throughout | 4/15 | 156 to 104 |

Astra handled the final five functions of 601; none of those five matched.
Batch 602 took 48m37s from first worker start to last finish
(18:51:57-19:40:34 UTC), overlapping batch 601 linking. Its match came
from `match.py siblings` and the matched sibling's nested struct layout.
Batch 603 took 39m06s (19:44:57-20:24:03 UTC); a signed enum local fixed
the long-open reused-register case in func_ov007_02136304. Selected 603
follow-ups used `--modes pragma,mutate` to reserve time for rewrites after
default order/decl stages could consume a pragma set's deadline.
Batch 604 took 51m15s (20:39:17-21:30:32 UTC). Verified enum/store-order
evidence transferred between workers and matched both ITCM clipping
routines. A live pointer argument and global-array alias spelling matched
the two main functions. Invalid byte truncation was rejected despite a
lower automatic score; the valid func_0202d250 draft remains at 8.
Different functions, mixed workers in 601, shared machine load, focused
search modes and tool changes (including the deadline fix during 604)
prevent a controlled A/B conclusion.
Keep one active `search.py` process per worker, with `--time 600 -j 2`.
Earlier sessions exceeded a
load average of 200 on 10 cores with 11 agents and stalled their searches.

One verified issue remains in func_02098fec: its score-1 draft truncates a
returned pointer to u8, although the caller uses the full pointer for copy
and a dereferencing callee. A full-pointer alternative scored 8 with a
saved-register swap; the lowest-scoring draft remains unregistered. See
docs/attempts.tsv for this and the other completed attempts.

Integrator notes:
- The volatile search guard recognizes local/shared-types typedef chains,
  including vu8/vu16/vu32, and fixes executable statements and initialized
  declarations in volatile contexts. Safe uninitialized declarations,
  dummy locals and extern-array spellings remain searchable. Tests first
  reproduced FIFO-write duplication, repeated pointer reads, compound
  splitting and initializer/VLA/mixed-line reordering. All 23 tool tests
  pass; the batch 613 investigator reviewed the guard. Existing processes
  retain their loaded tool version, so their results still need review.
- `match.py args` now follows an unconditional register tail when its
  target is a known function loaded from a symbolic literal pool in the
  same block, with no intervening clobber. This exposes the verified r1
  argument through func_0205d828 to func_02041624. Cache entries include
  the recursion depth so a limited deep query does not mask a later root
  query. Eight new tests cover forwarding, initialized arguments, uncertain
  targets, writeback/range/doubleword clobbers, returns/data, cache order
  and cycles. Four multiply tests cover the corrected unconditional MLA
  destination handling while preserving explicit addends, long
  accumulators and conservative conditional handling. All14 tool tests
  pass.
- `search.py` now checks its deadline between evaluation batches of at
  most `2 * jobs` variants; one in-flight batch may finish after the
  deadline. Previously a whole queued batch drained unchecked, causing
  14-15 minute searches for `--time 600`. Two subsequent full-budget
  baselines completed in 600.25 and 600.3 seconds. Regression suite:
  `python3 -m unittest discover -s tools/tests -v` (two tests).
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
  `_deq`, `_dls`, `_ffltu`, `_ffixu`, `_dneq`, `_ll_ufrom_d`, `_dflt`, `_dleq`. Still
  unnamed: func_02017f20.

### Known failure patterns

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
- The `n >= 0` flag next to `abs(n)` (alloc wrapper func_0201f134 callers):
  `m = n; f = n < 0 ? 0 : (m = n, 1); if (m < 0) m = -m;`.

Solved late in round 2 (recipes in the guide):
- Eq-first cmov (`moveq #0; movne #1`): `fl = g() == K ? 0 : (fl = 0, 1);`
  with file-level `#pragma opt_propagation off`.
- Loop-init `mov rI,#0` order: sometimes fixed by re-assigning the base
  after the loop label plus `opt_loop_invariants off` +
  `opt_strength_reduction off`, or by moving `p = global` into the body.
- `add rX,base,#K; ldrb [rX,idx]`: `opt_propagation off` plus `u8 *q =
  (u8 *)s + K; q[i]` (reported by batch 354).

Still open: see "Still open" at the end of `docs/matching-guide.md`.

### Symbol-table fixes

`dsd` occasionally splits a function's epilogue (`add sp; pop`, or a lone
unreachable `bx lr` after a backward `b`) into its own symbol, which makes the function impossible
to match. `python3 tools/find_fragments.py` lists them;
`--merge` folds them back. 21 were merged so far (total function count went
from 7647 to 7626). Rerun it if new symbols are added.

### Playing (agent test surface)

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

### Separate batches 633–663 session

All 31 batch attempts are complete. Three GPT-6.1-Sol High workers used
cached Ghidra pseudocode for the 24 deferred functions, building on seven
previously completed attempts. Original assembly and actual callees were
authoritative where Ghidra omitted arguments or truncated control flow.

| batch | matched function | bytes |
|---|---|---:|
|636|func_0206776c|4,828|
|661|func_ov004_0213d284|2,528|
|662|func_ov005_02137bdc|3,312|

All three matches are independently checked and registered (10,668 bytes).
The full ROM build passed SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`;
the ROM digest was independently rechecked. All 31 source hashes and build
configuration stayed unchanged through the gate. The build reported
7150/7626 functions (93.8%) and 1,147,924/1,508,502 bytes (76.1%).
The 28 unmatched functions retain their best reviewed drafts, unregistered.
Aligned scorer v2 totals: 7746 to 5252 across all 31 functions; the resumed
24-function Ghidra phase alone was 6239 to 4094. Correctness fixes take
priority over automatic scores.

Fresh verification covers all 31 function identities, source hashes,
scores, registrations, attempt rows and batch-log entries. Independent
read-only review of all 24 new-phase diffs found no Critical/Important
issue; the prior seven implementations were previously accepted. All
matching workers and the reviewer stopped. Draft changes are committed.

Important retained corrections: 652's hue is ROM 0xffffd2d5 (-0x2d2b),
and its corrected score 15 supersedes the earlier score 16 report. 653
preserves callback-context store timing because callbacks can retain its
address across iterations. 662's unused register parameters have explicit
entry-overwrite/dominance proofs, and its callback context at offset 8 is
a pointer. Details are in the per-batch reports and
build/reports/goal_633_663_ghidra_work/.

Manifest: build/reports/goal_633_663_state.json. Fresh source verification:
build/reports/goal_633_663_source_verification.json. Independent review:
build/reports/goal_633_663_review.json. Passing build log:
build/reports/goal_633_663_ghidra_integrate.log.
The 28 open drafts and remaining differences are recorded in attempts.tsv;
confirmed recipes are folded into matching-guide.md. The shared board is
preserved for other active sessions. Other batch ranges have independent
manifests and work; preserve their uncommitted changes.

### Other notes

- REA (reverse-engineer-anything): the MCP `binary_session` hung twice;
  the CLI (`npx -y rea-agents@6.4.0`) works but has no usable engine here.
  This pass used cached Ghidra pseudocode in `build/ghidra/c/`. Hopper opens via a symlink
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

### Codex B matching pass (2026-10-25)

- Ownership: batches 801, 802, 803, 804, 809, 810, 814, 817, 819, 820,
  821, 825, 826 and 827, on `agent/codex-b`. The other Codex session owns
  the rest of 800–828; do not regenerate their frozen batch definitions.
- All 129 assigned functions were attempted with GPT-6.1 Sol High workers,
  ROM/Ghidra evidence, raw-score checks and source-hash verification.
  Results: 10 new exact matches (5,696 bytes), one inherited registered
  match, 117 unmatched drafts and one confirmed inline-CLZ ASM function.
- Far-big drafts retained: 821, 228→27; 825, 401→269; 826, 517→94;
  827, 256→192. They remain unregistered. The 1800-second searches and
  bounded follow-ups are recorded in their reports.
- `func_ov008_0213429c` is ASM under the established fixed-compiler and
  no-inline-ASM policy. Exact-compiler probes and the two native CLZ sites
  are documented; its old unregistered C attempt is historical context,
  not an accepted matching implementation.
- Review caught and repaired omitted live arguments to `020835a4`,
  `0204d720` and the nested `020e8ab8` wrapper, plus three incorrect
  `G.f0` state-field copies. Preserve the report's distinctions between
  new work, imported `agent/main-leftovers` seeds and inherited limits.
- Reports are `build/reports/NNN.json` in the Codex B worktree
  `/Users/jocole/.codex/worktrees/7053/ffta2-decomp`. Detailed evidence is
  under `build/reports/goal_800_828_work/`; the owned-scope completion
  audit is `build/reports/codex_b_final_audit.json`.
- Source/config and generated records are committed separately on the
  agent branch. Land through `tools/land.sh --push agent/codex-b`; never
  edit the main checkout or hand-edit the attempts/batch-log tables.

### Codex A matching pass (2026-10-25)

- Ownership: batches 800, 805, 806, 807, 808, 811, 812, 813, 815,
  816, 818, 822, 823, 824 and 828, on `agent/codex-a` in
  `/Users/jocole/misc-repos/ffta2-decomp-codex-a`. All fifteen assigned
  batches and all 148 functions were attempted; all worker jobs are closed.
- This pass added twelve exact matches, totaling 5,992 bytes. Sources and
  registrations were committed separately from mechanically ingested batch
  records. Reports are `build/reports/NNN.json`; detailed evidence is under
  `build/reports/codex_a_work/`. The final source/hash/check audit is
  `build/reports/codex_a_final_audit.json`.
- Later upstream batches 915–917 matched `func_02032bb8` and improved
  `func_020264fc` from 165 to 150. Their passing main was merged and both
  changed sources were freshly checked; these are not credited to this
  pass. The final owned scope has thirteen registered functions and 135
  unmatched drafts.
- Far-big drafts remain unregistered: batch 822 at 33, 823 at 150
  (including the later upstream improvement), 824 at 183 and 828 at 196.
  Their 1800-second searches and full-body/call-argument repairs are
  recorded. Preserve the documented original conditional uninitialized
  paths in the affected cursor/text drafts.
- A pointer shared across sequential scan phases needed separate locals
  to reproduce register allocation in two overlay-007 functions. Both
  matched without moving the loop-condition reloads; the recipe is in
  `docs/matching-guide.md` and on the shared board.
- The upstream compiler-override workflow was merged during the last
  batch. Original launch-tool snapshots and the old/new tool hashes are
  preserved, rather than claiming unchanged files across that merge.
  All owned functions still select sp1p5; fresh current-tool checks and
  the Python 3.9 self-tests passed.
- Next batch: none assigned to Codex A. Preserve the frozen 800–828
  definitions and reports; obtain a new ownership split before starting
  another round. Use current attempts and the guide before revisiting a
  draft, and land through `tools/land.sh --push agent/codex-a`.

## Tool R&D results (2026-10-25)

- Census (`tools/census.py`, 2026-10-25): 275 unmatched functions over 4
  bytes, all with drafts, 325,484 bytes. By kind of difference (bytes):
  size 46.2% (87 functions), schedule 25.0% (89), mixed 17.6% (43),
  registers 9.5% (49), slots 1.8% (7). 188 drafts have the exact ROM size.
- Compiler versions and optimisation levels: the 35 drafts at score 4 or
  less were scored under all 24 installed mwccarm versions (1.2, 2.0,
  dsi lines) with -O4,p, -O4,s, -O3,p and -O2,p (3,360 compiles). None
  scored lower than 2.0/sp1p5 -O4,p. The drafts were tuned under sp1p5,
  so this does not rule out a function built with another version; it
  found no case of one.
- Size-mismatched drafts within 8 bytes (about 45): the instructions only
  one side has are spread over ldr/str/add/mov/cmp/shifts with no common
  pattern, so no single search mutation would fix many of them.
- `search.py --focus` on three exact-size schedule drafts (order mode,
  180 s): same best scores as unfocused runs; on two it ran out of legal
  moves in seconds (statement order cannot fix those).
- mwccarm -g leaves .text byte-identical (6 functions checked) and adds a
  DWARF line table; `match.py lines` is built on it.
- Batched compiles (`-nofail`, several sources per process) give identical
  code, data and relocations; search throughput rose 1.8-3.8x.
- Git history mining (`src/` drafts that became matches): 987 draft ->
  match transitions, 581 with at most 8 changed lines. Only-pragma fixes
  62, declaration-initializer split/join 15, cast-only 1, pure statement
  reorder 44; most small fixes combine a pragma, field-access, new-local,
  extern-prototype or cast change. search.py gained the split/join
  mutation; on the current drafts (score <= 40) it improved none alone.
- Folding a per-use constant offset into the base assignment (search.py
  mutate) matched func_02098fec and cut func_020bdd30 14 -> 6; across all
  drafts it applied to 7 sites.
- Far-big team pilot (func_020e40bc, batch 939, 2026-10-25): regions.py
  split it into 3 working regions plus small ones; three Opus agents closed
  all region size gaps in 2-10 minutes each (20 bytes short -> 4, score
  108 -> 105 after splice). Two agents found the same fix (reuse a local
  instead of a fresh one), which became search.py's merge mutation; alone
  it improves 4 other drafts. Remaining differences after the splice were
  register allocation, which the regions cannot fix independently.
- callargs ldmib/stmib parsing fix: hidden-argument flags across unmatched
  drafts 163 -> 135.

## 2026-10-27 guide fold

Folded the board posts through 2026-10-27 and batches 994-1013 into
matching-guide.md; most batch numbers dropped from recipes (grep
batch-log.md by function). Moved out of the guide:
- Batch 611: a search duplicated a `vu32` FIFO write because the volatile
  barrier recognized only literal `volatile`; search now resolves
  typedef chains and fixes statements and initialized declarations that
  carry volatile markers.
- Batch 813 (func_0210ea44, then unmatched 4/+4): the `u64 _u32_div_f`
  pair view with byte counters and unsigned coordinate arithmetic; native
  modulo with a possibly zero divisor was rejected. It matched in batch
  949 (`b *= -1` on an s16 param). Narrowing a modulo-256 counter there
  could introduce signed overflow in `f * n`; kept `f * (u32)n`.
- Batch 813 ov000 vertex builders: full-domain `((u32)v >> 8) & 0xffff`
  spellings kept every MMIO write; func_ov000_01ffb53c reached 74/+8.
  func_0208fac0's precondition: the 01ffc3f8/01ffcab4 callers read its
  outputs uninitialised on the inherited path; recorded, not zeroed.
- func_02032f64 (batch 611, aligned score 6) later matched (batch 951);
  func_020bdd30 (search.py fold 14 -> 6) later matched (batch 953).
- The guide said the rounded FX multiply matched only through a static
  inline helper; func_020d66dc (macro) and func_0207af50 (inline
  expression) matched where the static inline rotated registers.
- Removed func_0207f324 from "Still open" (matched, batch 1008).

## 2026-11-09 guide fold

Checked the 91 board posts of 2026-10-27 to 2026-11-04 against
matching-guide.md; the 2026-10-30 and 2026-11-04 guide commits already
carried most as general rules. Added: the void-ternary call select
(func_ov011_02137a00), a counter pinned to r0 by reusing it at a call
(func_ov005_02136e74), the signed-int base for an index-last load
(func_ov004_0213b74c), swapped arms for a block the ROM rescheduled
(func_0204c124), `mvn r0,#0` as a local in a void function
(func_020f2ec0). Moved out of the guide to stay in budget:
- func_02036454 (byte blend): a full u32 weight cast to s32 at each
  product, a separate `u8 ab = b[3]` after the first alpha product.
- func_0208b408: plain s32 flags, each zeroed in its own statement, not
  a volatile struct.
- xray what-if track record: 17 of 19 renumber-only edits priced on the
  draft converted; leads from small fixtures alone 2 of 10. Lifetimes
  off: 8 of 10 drafts without a reused variable match without it.
The board was archived with `board.py clear` (build/board-*.tsv).

## Round of 2026-11-04 to 2026-11-09 (moved from HANDOFF on 2026-11-23)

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
- Queue 1070-1077 is open (generated 2026-11-09, skipping 1063). The
  board was folded into the guide and cleared on 2026-11-09
  (`docs/history.md`).


## Round of 2026-11-22 to 2026-11-23 (moved from HANDOFF on 2026-11-23)

- Batches 1149-1187 (Claude Opus agents at effort max, one to five
  functions each, cut by hand in `build/batches/`): 49 matches, 93.0% ->
  97.6% of code bytes. What worked: a concrete compiler cause per
  function (xray what-ifs stacked, `optimization_level 2`, invariants
  written in the loop under LI off, the one-live-value pressure-mode
  trigger, cut moves by counted pcodes, spill-tie fixes), each batch's
  lessons passed to the next prompt (`docs/batch-log.md`, 1149-1187).
- Batches 1188-1195 (2026-11-23, Claude Fable agents at effort max, one
  function each, the user allowed Fable): all 8 remaining claude-owned
  drafts matched in under three hours. Causes: a kept draft pragma
  (func_020e91e8's `opt_dead_code off` zeroed loop weights;
  func_ov003_021352f4's `opt_propagation off` misplaced a 100-pcode
  cut), the propagation one-use rule (func_020866b4), a spill tie fixed
  by pressure mode (func_ov003_0213d528), a 64-bit copy that keeps a
  param copy's own vreg (func_02045218), compiler version sp1p6 on the
  natural spelling (func_ov009_0213456c), `extern const` reads hoisted
  by backend LICM plus a one-move vreg renumber search (func_020264fc),
  and the unit's own data definitions (func_020aa33c, now one file with
  func_020aa2b8 owning .data 0x0211d2ac-0x0211d2e8 and .bss
  0x02130174-0x021301bc). Prompts: `build/batches/prompts/`; agents'
  scripts and notes: `build/research/scratch-1188` .. `scratch-1195`
  and `scratch-1149-1187` (local only).
- Batch 1148 (2026-11-23, taken over from Codex with the user's word):
  func_ov003_0213a300 matched in minutes once `blockmodel.py` showed no
  order difference and `renumber.py` named the numbering to reach (the
  q->w48 load before the indexed load): a pointer local for the element,
  `old = q->w48` read first, `if (old < w)`. The three parts only match
  together. With it every C function matches; the 18 BIOS `svc` stubs
  were listed as asm the same day.


## Assembly source completion (2026-11-23)

- Finished all 141 remaining functions: 136 main, 4 ITCM and 1 overlay.
  Together with the existing DC routine, 142 assembly functions accompany
  7484 C functions. All 7626 functions and 1508502 code bytes are covered.
- Salvaged the old assembly generator without merging its pre-rename
  branch. Regenerated sources from current symbols and relocations;
  `check --all` reports 142/142 MATCH. Removed the obsolete clean
  `agent/asmsrc` worktree and branch after the successful landing.
- The 12 awkward BIOS stubs keep original prefix/suffix halfwords outside
  their labels and explicit sizes, in word-aligned text envelopes. An
  independent native link fixture reproduced the secure area exactly;
  envelope safety checks reject swallowed symbols, relocations or sources.
- Added exact registered-source selection, assembly-aware renames, and
  strict assembly checks for exports, mode, size, relocation presence,
  kind and target, and extra allocated sections. Review reproduced and
  fixed false matches with native assembler fixtures. 37 focused tests,
  both configured Python 3.9 selftests, and independent reviews passed.
- Independent audits verified all assembly call/load targets and interior
  exports, and all 7484 existing C functions. The full gated landing
  `ffta2-decomp-land-20261123-195609.log` passed, link 41 s, main a28c9206.
  Rebuilt ROM SHA-1: `7ec7646c527be6af87e3c7ab0ed454f952842001`;
  direct `cmp` against baserom.nds also passed. Nothing was pushed.
- Changes: db1583ae (assembly renames), 8792653a (tooling), b495fbb9
  (sources/registrations), eca44bd7 (workflow docs). Local reports:
  `build/research/asm100-*-report.md`, `asm100-final-review.md`;
  final checks: `asm100-check-strict.log`, `build/selftest/asm100-strict.log`.

## Moved from HANDOFF (2026-11-28)

### Naming signals (2026-11-26)

Measured signals (2026-11-26, `namesignal.py`; `names.py backtest` prints
the current numbers): `brief` adds a predicted module prefix (right for
about 6 in 7 of the functions named the next day at margin 1 and up,
`namesignal.py holdout OLDROOT` repeats that check), the inferred source
file (functions sharing private data: named pairs agree on the prefix 90%
against 67% for functions ten apart), body shape, where the address is
passed with the named functions in the same role, and what callers pass.
`next --by body|unlock|confidence [--fresh]` gives other orders, `pack
--units` never splits an inferred source file, `stale` lists packs that
landings have overtaken, and `lint` warns when a source names an overlay
symbol through a relocation that also reaches another overlay.
`namefacts.py` caches the clang facts these read. Leads, not names.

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

### Assembly source workflow (moved from HANDOFF 2026-11-28)

`python3 tools/asmsrc.py gen --all`, `check --all`, and `add --all` generate,
verify and register the assembly list using current config names. Generation
preserves handwritten sources without `--force`; check validates symbol
exports, instruction mode, relocations and the whole `.text` envelope.
Short Thumb functions keep original alignment halfwords outside their label
and `.size`; their word-aligned registration must not consume other symbols,
relocations or registered sources. A registered `.s` takes precedence over
an adjacent stale C draft. `rename.py` updates assembly labels/references too.
