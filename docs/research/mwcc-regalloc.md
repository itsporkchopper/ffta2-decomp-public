# mwccarm register allocation

How mwccarm 2.0/sp1p5 assigns registers, from its own binary, and the
`tools/xray.py` dump that shows it for a draft. Started 2026-10-26 (rnd).

## Sources

- `doldecomp/mweppc` and `rayanht/mwcc`: matching decompilations of the
  CodeWarrior PPC compiler (GameCube). Their `Coloring.c`,
  `InterferenceGraph.c`, `RegisterInfo.c` and `SpillCode.c` (under
  `src/backend/`) name the structures. Read-only clones in `extern/ref/` (gitignored).
- mwccarm.exe (sp1p5) itself: it carries the same backend modules (its
  assert strings name `Coloring.c`, `InterferenceGraph.c`, `LiveRegisters.c`,
  `Scheduler.c`). Ghidra pseudocode of the whole exe:
  `build/research/ghidra/mwccarm.c` (some callback bodies are absent).

## The allocator (verified in the ARM binary)

`colorinstructions` is at 0x513ca0 and has the PPC structure, one register
class (GPR) instead of PPC's several:

```
loop while a pass spills:
    buildinterferencegraph(proc)   0x50b5e0
    pushed = simplifygraph()       0x513590
    ok = colorgraph(pushed)        0x513930
    ok ? rewritepcode() 0x513b00 : insertspillcode() 0x592c50
```

- Virtual registers are numbered from 16 (`n_real_registers` = 16) in
  creation order; see Numbering below.
- simplify: repeatedly scan virtual registers in ascending number; each
  one whose degree is below K (`available_registers`, 14 in the test) is
  pushed onto a LIFO list and its neighbours' degrees drop. When no node
  qualifies, the one with the lowest `spillCost / degree` is pushed,
  and scanning resumes. Flag0x80 scores FLT_MAX; otherwise flag0x400
  scores FLT_MAX/2. Equal minima keep the highest candidate vreg.
  ARM's pending-read cost formula and loop weighting are documented in
  [mwccarm-spills.md](mwccarm-spills.md).
- color: pop the list (the last pushed, so the highest-numbered
  register that simplified in the final scan, comes first). Take the
  lowest-numbered free register of the volatile mask (r0-r3, r12, lr in
  the test: 0x500f). If none, `obtain_nonvolatile_register` hands out the
  next callee-saved register (r4, r5, ... in order) and the node takes it.
- The callee-saved order comes from the compiler's list at 0x639858
  (int[16] per class): r4..r11 normally, but lr first (lr, r4, r5, ...)
  in a function that saves lr without needing it volatile (func_02036590:
  a leaf whose first callee-saved value went to lr). xray dumps the list.
- Consequence: among variables live across calls, the one colored first
  gets r4. With an easy graph that is the highest-numbered virtual
  register, i.e. the variable created last.

Checked on a three-call test (`f(a,b){x=g(a); y=g(b); return x+y+a;}`):
a = v16, b = v17, x's temp = v22; color order 22, 17, 16 gave r4, r5, r6,
exactly what the compiler emitted (`mov r5,r1; mov r6,r0; ... mov r4,r0`).

## Numbering (source-backed; test series in build/research/vregs)

Reconstructed from sp1p5 with neutral pass-boundary observers: 17 lifetime
fixtures and 37 frontend fixtures. Detailed rules, anchors and reproduction
are in [mwccarm-lifetimes.md](mwccarm-lifetimes.md).

1. Eligible parameters reserve vregs in forward ABI argument-list order,
   starting at 16. Scalars wider than four bytes reserve two. Addressed,
   volatile or otherwise ineligible objects can be skipped; this is not
   invariably one register per source parameter.
2. Eligible locals follow in one walk of the transformed prepend list
   (0x4fb670). There is no separate named-local/temp pass or `@N` sort.
   Later-created temps commonly precede reverse-declaration-order locals.
3. Object reservations and computed-value registers are distinct. A
   block-local object can reserve a dead vreg while its value uses a later
   anonymous codegen vreg: t5 reserves u19/t20, but the values use v21/v22.
   Cross-block t6 uses u21/t22 themselves. Codegen numbering follows handler
   execution, including unused reservations made before recursively lowering
   operands; final instruction order alone does not recover the numbers.
   An expression's result is reserved before its operands are lowered: in
   `(a+b)*(c+d)` the product gets v20, the sums v21 and v22, so the sums
   are colored before the product. Handler table, helper contracts and
   evidence: [mwccarm-codegen-emission.md](mwccarm-codegen-emission.md).
4. Lifetime splitting (0x5811f0) keeps the first AND last connected
   definition/use components on the original Object; middle components get
   new temps. Ordinary overwritten locals have an isolated synthetic entry
   component first and their earliest real web last, explaining the common
   first-code-web rule. Parameters can retain an incoming read-modify web
   AND a later assigned web with no split. Loops and joins connect components;
   they are not blanket exclusions. Declaration order controls the retained
   Object's reservation, not every source use of that variable.
5. Splits follow the existing optimizer VarRecord chain, then each variable's
   def-chain component order. Def chains prepend real definitions and then
   the synthetic entry definition. This usually means reverse code order
   among later webs; variable discovery is optimizer IR traversal, not a C
   token/name/declaration sort. In t23 a's latest web becomes @46, its prior
   web @48, then b's later web @50. Each split consumes TWO frontend UIDs:
   an Object ID, then its name ID. Other objects, labels, clones and lowering
   temps share that counter, so web count alone cannot predict absolute N.
6. `#pragma opt_lifetimes off` bypasses this split pass. It does not suppress
   other `@N` creators: conditional lowering, inline clones, aggregate buffers
   and ExpandIR temps remain in focused tests. A reused object may therefore
   retain one connected allocation lifetime while unrelated temps still exist.

From tooie (func_020f0518): a `signed long` local takes its spill slot in
declaration order with the other spilled locals where a plain `s32` always
got the lowest slot; `i + 1U` stops mwcc CSE-ing a loop-index increment
across blocks.

For values in the same simplify sweep, higher vreg numbers are colored
first. The numbering pipeline explains common temp-before-local and
reverse-declaration effects, subject to eligibility, component splitting,
unused reservations and handler order above.
A vreg with degree >= K skips the first sweep and is pushed in a later one,
which colors it before everything pushed in earlier sweeps.

## Validation

- The simulation (`xray.simulate`) reproduces the compiler's colors on
  every function tried: the tests, func_020fe260 (194 vregs),
  func_02036590 (leaf, lr first), func_02036690 (both passes, including
  the spilling one: +0xc spill costs are set when simplify needs the
  spill pick, 0 otherwise) and the same-shape survey below.
- func_ov012_0213633c 13 -> 2: xray showed both params waiting for sweep 2
  in number order (v before o) and that v would simplify in sweep 1
  without its overlaps with the `m` computation; moving the store of v
  before the `m` computation fixed the swap. The 2 left are scheduling.

## Survey: the 56 same-shape drafts (2026-10-26)

`census.py` "same shape" drafts (registers/slots only, 42 KB), each run
through xray (`build/research/sameshape_xray.tsv`):

- The simulation reproduces the compiler on all 56.
- 5 have no traced vreg in the wrong register (their difference is stack
  slots or untraced instructions).
- Of the 51 with mismatches: 11 have one renumbering (or overlap change)
  that leaves no traced mismatch, 27 have one that leaves fewer, 13 none.
- Of the 9 single fixes inspected: 4 are "compute A's value after B's"
  (temps), 3 cross-block local vs temp, 1 split range vs local, 1
  "declare j before i" (func_ov003_02137538: applied, matched, 13 -> 0).
- Field results: banjo matched func_020e40bc (far-big, 96 -> 0) by merging
  values the ROM keeps in one register into one variable declared in ROM
  order, after checking the merges on xray's graph; xray now has a merge
  what-if. tooie's func_020f0518 led to the web rule above.

## search.py xray mode

`search.py --modes ...,xray,...` (default on) runs `xray.analyse` on the
current best and tries the declaration move (declare A before B) and the
order moves of the lines that make either value. On func_ov003_02137538's
pre-fix draft it found the match alone (13 -> 0, 16 variants). On the 10
other drafts with a single-renumbering fix (300 s each) it improved none:
their fixes are "compute A's value after B's" inside expressions, which a
line move does not express, or need a local to become block-local. Those
stay agent work, with xray's hint.

## Cross-draft mutation trials (tools/trial.py)

One mutation applied to every unmatched draft, best variant kept:

| mutation | drafts with a site | improved | matches |
|---|---|---|---|
| `const` on read-only extern data (all at once) | 108 | 8 (35 worse) | func_ov000_01ffd46c |
| `const`, after the write rules (no .bss; no .data another src/ file writes; no decay into a writable use), 2026-10-26 21:20 | - | 0 | - |
| size unsized extern arrays | 85 | 2 | - |
| fold `A = E;` into the next use | 140 | 3 | func_ov008_02137bdc |
| struct-wrap a local array (banjo's) | 61 | 0 | - |
| `const T *` on read-only pointer params | 47 | 0 (1 worse) | - |
| inline a once-assigned local (address or local arithmetic) into all uses | ~60 | 6 (func_ov004_0213b74c 27 -> 2) | - |
| split `x[j++]` into `x[j]; j++;` | few | 0 | - |
| commute `a OP b` (+ * & \| ^ == !=) | 213 (3003 variants) | 3 (func_020437f0 38 -> 26) | - |
| reassoc: regroup address arithmetic in element units (codex-a's idea) | ~60 | 5 (func_ov009_0213456c 64 -> 45; func_020c4364 114 -> 60 over 4 rounds) | - |
| toptest: while/for to `L: if (C) { body; goto L; }` (ROM has an extra `b` in 14 size/mixed drafts) | ~120 | 5 (func_0200d44c 131 -> 129) | - |
| search.py --modes decl,xray, 180 s each (not a single mutation) | 189 register/schedule drafts | 5 (func_ov003_02133ecc 36 -> 21) | - |

const, size, fold, inline and commute are in search.py's mutate mode; all
are in trial.py (`trial.py --list`), with swap (adjacent independent
statements, trial-only: rndskill2's baseline, 2 of 222 drafts better).

A mutation must keep the program's meaning: a score only checks bytes
once the whole function matches, and a better-scoring draft can be
wrong. codex-b found two fold bugs: `if (A = E != 0)` (precedence) and
`(A = E)` taking A's narrower type. The inline mutation had the same type
issue, and could also cross a loop back-edge. All three now check C
types from the draft's declarations (search.py `CTypes`): the assignment
or inlined expression must keep E's value, and the use must run
unconditionally in the same pass.

The symbol gap is not an object size: labels after a table can be
aliases inside it (func_02031dbc: gap 4096 bytes, the code reaches 8192
s16), and a size that scored better can still be wrong (func_020aa33c
11 -> 5 with `data_02130510[3]`, but the function reads it as a 0x868-byte
struct; reverted). The size mutation now skips sizes below what the
function's constant subscripts, struct views and macros reach (field ends
from a compiler probe: a bss array per access, sized offsetof + sizeof),
and flags sizes below what masks, casts and u8/u16 types allow. An earlier inline version also moved memory
reads (`saved = global`) past later code, a behaviour change; it is now
limited to addresses and arithmetic on locals, params and constants.

## Parameter widths (negative result)

Narrow register params (u8/s8/u16/s16) are 447 of ~6600 scalar register
params in matched functions (337 of 5679 functions). Whether every ROM
caller passes a byte/halfword value (ldrb/ldrh/and #0xff/lsr #24/small mov)
predicts them poorly: precision 0.14, recall 0.62 (0.18/0.38 without
constants), because C promotes a narrow argument identically for an int
parameter. search.py therefore tries u8/s8/u16/s16 for every 32-bit
scalar param in its type mode (func_0207af50 widened back to u32 c, d:
8 -> 0 in one type pass) and names narrowed params in its summary. Narrow
stack params are visible in the callee (`ldrb [sp, #frame+..]`); all 13
unmatched drafts with such loads already declare them.

## Stack slots

The PPC StackFrame.c `assign_locals_to_memory` assigns memory to locals
without a register in passes by size (at most 1, 2, 4, ... 512 bytes,
then the rest), each pass walking the locals list (newest first) and
giving ascending offsets from 0. ARM tests (build/research/vregs, sl.c and
sp.c variants) agree: `int a, b, c` with all three address-taken gives c
sp+0, b +4, a +8; `u8 a; s32 b; u16 c` gives a +0, c +2, b +4 in either
declaration order; `char x[8]; int a; char y[3]` gives y +0, a +4, x +8;
two spilled temps took +0 and +4 below `char buf[3]` +8 and `int t` +12.
Spill slots are separate: `insertspillcode` calls 0x592a10, which walks
the spilled vregs in ascending vreg number and gives each one without
memory a 4-byte slot (8 for 64-bit) from the running frame offset
(0x4fc8a0, counter 0x63a17c), before the address-taken locals are laid
out. In func_020c4f6c the spilled vregs (c, @124, base1, n1, q, k, cnt,
temps 106, 121) hold 0x14, 0x18, ... 0x34 in exactly that order. So two
swapped spill slots mean two vregs numbered the other way round, and the
numbering rules above say how to swap them. `xray.py slots FUNC` labels
each of our slots with its variable (-g) and spilled vreg and shows the
ROM's offset at the same instructions.

## The instruction scheduler

`scheduleinstructions` (0x4ff8c0) runs before register allocation (the
coloring flag is still set) and flags each block it schedules; it runs
again after allocation for blocks without the flag, i.e. blocks changed
since (func_02010c58: 15 block schedules before, 6 after; func_020459b0:
1 before, 0 after). The first pass sees virtual registers (its pressure
heuristic counts live vregs); only the second sees allocated ones, so
register reuse (an output dependence on a reused register) can shape it.
It is the
PPC backend's list scheduler: `scheduleblock` (0x4ff750) builds a DAG
from the last instruction up (register, memory and side-effect
dependencies), `computedeadlines` sets latest = critical path - height,
and each cycle `selectinstruction` (0x4ff590) takes, among ready nodes
(no unscheduled predecessors, earliest <= cycle, unit free):

- when register pressure is high (0x4fea00), the lowest pressure estimate
  (0x4fea30: registers freed minus started), ties to program order;
- otherwise a node whose deadline is due, then more successors it makes
  ready ("uncovers"), then greater height, then program order. Rank breaks
  height ties only before allocation; pressure mode is also pre-allocation
  only (global0x63a364, gate0x4ff6da). Rank (0x4febf0): 0 for pcode flag 0x10, 3 for flag 2, else 1 if
  it writes no register, 2 if it writes and reads registers, 4 if it
  writes without reading one (a constant load).

Machine model: the active table for this build is 0x5e761c (dumped per
block; an earlier note named 0x5e7650 from a string next to it, which was
wrong). Single issue; an instruction holds the unit for its issue cycles
(0x4f5bd0 for ARM, 0x4f5d80 Thumb), and its edges carry its latency.
Edges (0x4fefe0, 0x4feec0): read after write takes the producer's latency
when the write is the instruction's first operand, else 0; write after
read and write after write 0; an edge that already exists keeps its first
latency. `xray.list_schedule` re-implements the pass and reproduces all 48
after-allocation block schedules dumped from six drafts.

Which blocks get the after-allocation pass: the pcode list routines
(delete 0x4f8820, insert before 0x4f8870, insert after 0x4f88f0) clear
the block's scheduled flag (block +0x2a bit 8), so any block that gains or
loses an instruction after its first schedule is scheduled again. Every
such call site, by pass and condition:
[mwccarm-rescheduling.md](mwccarm-rescheduling.md). The xray hook
redirects all 278 calls (and the constructors 0x4f83c0/0x4f8410 and
prepend 0x4f88c0, logged under their own caller) and records the first
change to each scheduled block; objects are unchanged (33 functions,
hook on and off). Over 80 schedule/mixed census drafts (2664 changes):
conditional move-up 0x5024e0 716, spill reload 0x526dc0 495, reload or
rematerialization 0x592ba0 277, block merge 0x4f8c40 260, spill store
201, stack address resolution 0x4fcfa0 183, epilogue duplication 111,
child-head move 90, spilled definition deleted 78, local CSE 0x505100 40,
coalesced copy 0x50ad60 35, out-of-range stack offset 0x4fcc40 45,
others under 25 (store forwarding, loop hoisting, address-mode folding
among them). Of
1822 after-allocation block schedules, 43 have no logged change, all
blocks with no recorded schedule before allocation. This establishes a first
observed schedule, not a new Block birth: an existing block can become eligible
later, and the current hook does not record births. See
[Block lineage and hook sites](mwccarm-rescheduling.md#block-lineage-and-hook-sites).
Changes are attributed by
the Block the hook saw, since a moved pcode's old block can differ. The copy
in banjo's `f(8, self->b605 = 6, 1)` (func_ov011_0213f77c, ours 0x248)
is deleted by the coalescer during allocation (0x50afdd), not by color
rewriting (0x513ba6, never a first change in the sample; later
changes are not logged). func_02050e28's literal 0
becoming `mov r6, r8` in the ROM (`mov r5, r8` in mwccarm-rnd's controls)
is after-allocation local CSE; our draft keeps `mov r6, #0`, so ours logs
no such change (blocked before allocation in loop preheaders:
[mwccarm-constant-registers.md](mwccarm-constant-registers.md)).
`match.py brief` prints a `resched:` line
(xray `resched_row`) for each block with an inverted pair: whether ours was
scheduled again after allocation and which pass changed it first
("first changed by"; only the first change is logged, so a later one can
also need removing), the spill loads/stores and other
instructions added and removed since its first schedule, and the inverted
pairs left by the other choice (the simulated after-allocation order for a
block ours scheduled once, its first-schedule order for one ours scheduled
again). Batch 1029's six cases: func_0204c124 needs the reschedule;
func_0207680c and func_020c5f50 are in our first schedule's order (ours
reschedules because of a spill reload, 0x526dc0); func_02076bb8,
func_02041130 and func_020a652c are neither. Batch 1040 matched the first
two without stopping the reschedule: with the spilled variables and the
callee parameters they pass declared u8, the after-allocation DAG gains
edges among the stack slots (func_0207680c: store #68 -> store #64 ->
reload #68) and that schedule is the ROM's. `resched:` now tries a
reschedule with each block's stack loads/stores kept in program order and
says so when it gives the ROM's order exactly (both drafts; 3 of 77
rescheduled blocks in the census sample). Why: a byte or halfword
variable spilled as itself gets a word-wide spill store, which exceeds its
size, so its alias falls back to the worst-case set and orders it against
other stack accesses; with only the locals or only the parameters narrow,
a word-sized temp is spilled instead and nothing changes
([mwccarm-scheduler-memory.md](mwccarm-scheduler-memory.md)).

Which source forms leave such a copy (2026-10-28, synthetic one-block
functions, `-O4,p`; counted: pre-allocation pcode deleted later, and
whether the block was scheduled again):

| Form | Deleted copy |
|---|---|
| `f(8, o->b = 6, 1)` (store of a constant as argument) | yes |
| `f(8, o->b = k, 1)` (k a parameter), `f(8, o->w = h(), 1)` | yes |
| `o->c = o->b = 6` | yes |
| `f(k, 0, 1)` (historical ABI unrecorded) | ABI-dependent: new r0 control coalesces literal arguments; k's copies disappear earlier (below) |
| `o->b = 6; f(8, 6, 1)` | no |
| `f(8, o->b = k + 1, 1)`, `o->c = o->b = k + 1`, `o->w = o->b = h()` | no |
| `y = k + 1; o->a = y; f(y, 0, 1)` (also with the store after the call) | no |
| `x = h(); o->b = x; f(x, 0, 1)`, `x = h(); g(x)` | no |
| `y = x;` local copies, with or without `opt_propagation off` | no |
| `f(8, y = k + 1, 1)`, `o->a = (y = k + 1)` (local assignment as value) | no |

The original scratch fixtures were not saved. New explicit neutral controls
with `void f3(int, int, int)` distinguish the ABI: when k is the sole parameter
in r0, backend CSE `505100` removes its outgoing copy and `509d00` removes the
dead incoming copy before graph coalescing. The two later `50afdd` deletions
are the literal 0/1 argument copies. With caller `(o, k)`, k arrives in r1 and
its incoming copy also coalesces; the outgoing r1-to-r0 move remains. These are
new causal controls, not replays of the lost fixtures. Nonvolatile byte-store
and chained-constant controls directly retain a copy at the first schedule,
delete it through coalescing, and schedule the block a second time. An
after-allocation reschedule does not mean the invalidation happened after
coloring. Detailed phase evidence and the separate ARM VLA mechanism are in
[the rescheduling study](mwccarm-rescheduling.md#arm-source-controls-and-the-vla-mechanism).

On func_0204c124 (block 0x3bc, which the resched line says needs the
reschedule), 16 rewrites of line 219 (a local copy of the call result, the
index, `sh`, `cnt`, `n`, the sum or the argument, `q`'s assignment folded
into the argument), each with and without `opt_propagation off`, all
stayed at 2 and unrescheduled; the block's first schedule kept the same
11 instructions, so none of those copies reaches the scheduler. The
table's forms need a constant store, a parameter or a call result in the
block; that block has none in source order.

search.py's mutate mode folds `A = E;` into the next statement's use of
E as `(A = E)`, which creates such a copy. Tried on all 140 drafts with a
candidate: func_ov008_02137bdc matched (2 -> 0), func_ov000_01ffaf78
61 -> 50, func_ov000_01ffcab4 79 -> 78; it also finds banjo's
func_ov011_0213f77c fix from the pre-fix draft.

After-allocation reschedule (banjo, func_ov011_0213f77c): when the ROM's
order for a block differs from ours and our build scheduled that block
only before allocation, `xray.py sched` simulates the after-allocation
pass with the allocated registers' dependencies added; on the pre-fix
draft it predicts the ROM's order exactly. The ROM's build had changed the
block after coloring (a store written as a call argument kept a copy that
coalescing removed: `f(8, self->b605 = 6, 1)`).

`xray.py sched FUNC` logs every pick with its ready
candidates and keys (hooks at 0x4ff7bb, 0x4ff8e8, 0x4ff824) and, per
block, explains the first pair in the opposite order to the ROM: which
key decided, or which dependency kept the ROM's first instruction from
being ready. On the score-2 one-moved-instruction drafts it reports
program-order ties (reorder source), rank and deadline decisions, and
register-pressure picks.

Field result: batch 947's agent matched func_020459b0 (score 2 -> 0)
from `sched`'s explanation: the first byte store waited on the second
table load (a memory dependence, latency 3); declaring the tables
`extern const` removed the dependence (board post, 14:09).

### Memory dependences (what keeps a load after a store)

- A load from `const` data is not ordered against stores (b947:
  func_020459b0; func_ov000_01ffd46c matched by `extern const` alone).
- banjo (func_020eae64, matched): declaring `s16 P[54]` gave the
  ROM's interleave (95 -> 42). Its retained alias displacement is added
  to the load's displacement before the bounds check; byte84 is tested
  as offset168 plus width2. This explains the apparent half-size rule,
  not a general alias rule for incomplete arrays. Full runtime evidence:
  `mwccarm-first-results.md`. search.py's mutate mode tries the gap to
  the next data symbol as the size (symbols.txt has no data sizes) and
  twice it; on the pre-fix draft that alone finds P[54] (115 -> 62).
- In the binary: the scheduler orders memory operations with the alias
  test 0x559a20 (Alias.c; pcode +0x1c is the alias). `make_alias`
  (0x559450) puts every non-const global into the worst-case set that
  any pointer may reach (the PPC Alias.c: unless `is_safe_const`), which
  is why `const` frees a table load from earlier stores. Unlike the PPC
  version, the ARM one also returns the worst-case set when an access's
  offset plus size runs past the declared size of a complete object. An
  incomplete array (`T x[]`, size 0) skips that check. In banjo's case,
  alias propagation (0x591bf0) passes the retained address alias offset
  and the instruction immediate to make_displ_alias (0x5597e0), which
  adds them. Requests `84+84+2` and `86+86+2` fail for a 108-byte object despite
  the physical loads being in bounds. Later commoning can reduce the
  requested offset, but an existing worst-case alias remains sticky.
  A minimal test reproduces the exact P[85]/P[87] scheduling thresholds;
  six original/observer controls have identical complete ELF objects.
  The earlier address rewrite that leaves overlapping displacements is
  still untraced, so do not generalize the doubled offset to every access.

`const` on read-only extern data, tried on all 108 drafts that read
extern data they never write (all such externs at once): 8 better, 35
worse, 65 unchanged. Matched func_ov000_01ffd46c (34 -> 0); improved
func_ov004_0213aad0 29 -> 22 and (on the census-time drafts)
func_02087060 211 -> 85, func_020aa964 106 -> 81. search.py's mutate mode
now tries it per extern and all together. The same for pointer
parameters (`const T *p` where the function never writes through p or
passes it on): 0 of 47 drafts changed for the better, 1 worse; not added.

### Survey: 139 schedule/mixed drafts (2026-10-26 16:40)

`xray.py sched` on each (`build/research/sched_survey.tsv`). What decided
the first inverted pair: not ready yet 43, more successors made ready 20,
lower rank 19, greater height 11, due deadline 9, plain source-order tie
9 (func_020264fc func_02035660 func_02036590 func_020ff458 func_ov000_01ffbbf8 func_ov003_02136404 func_ov004_0213a4c8 func_ov004_0213a670 func_ov007_0213a578), register pressure 4; 24 had no explained pair.
An after-allocation reschedule gives the ROM's order in func_02036590,
func_0204c124 and func_020b3cf8 and removes some inversions in
func_02034164, func_0209c930, func_020d4be0 and func_ov013_02133584.

Census 2026-10-26 21:10 (`build/research/census_2110.tsv`): 208 unmatched
functions over 4 bytes, 76 of them schedule-class (38% of the bytes). Of
those 76, the first inversion `xray.py sched` reports comes from the
after-allocation reschedule in 61 and from the first schedule in 15. xray
finds a register mismatch in 49 of the 76, so for most schedule drafts the
register what-ifs come first. In the 24 after-allocation cases with every
register right, the blocking edge is a register edge far more often than a
memory edge (13 blockers: 8 register, 1 memory, 4 other), so alias advice
would rarely apply. 12 of the 24 involve allocator-inserted stack code,
mostly prologue parameter spill stores against parameter copies (the
guide's "stack-param spill" entry). The ROM's order is not our
pre-allocation order either: comparing the shared instructions, our first
schedule is never closer to the ROM than our final one.

Size and mixed drafts (93), instructions only one side has
(`match.py align`): the ROM has more `mov` (21 drafts, many of them
constants), `ldr` (18) and `b` (14); ours has more `lsr`/`lsl` pairs
(narrow types, 7-8) and `mov` (18). Census 2026-10-27, whole-function
counts of `mov/mvn #K`: the ROM builds some constant more often in 19 of
the 90 size/mixed drafts, mostly #0 or #1 and by one. The two checked
have other causes. func_020a0024 (#1, 6 vs 3) is a spill difference: the
ROM keeps `found` on the stack (`mov r0, #1; str r0, [sp, #28]`), ours
in a register (`movne fp, #1`). func_020fb4c4 (#48, 4 vs 0) is strength
reduction: the ROM multiplies an index by 48 (`mov r0, #48; mul`) where
ours steps a pointer by 48; `opt_strength_reduction off` for the whole
function overcorrects (score 175 -> 203, `mul` ROM/ours 4/0 -> 1/5), so
the ROM reduces some of its loops and not others.

In the 43 "not ready yet" drafts the instruction holding the ROM's first
one back is spread over kinds (blocker -> blocked: call -> alu 8, load ->
alu 8, load -> load 7, load -> store 6, store -> alu 6, alu -> alu 5, ...;
`build/research/notready_blockers.tsv`): no single mutation covers them.

### Score-2 one-moved-instruction drafts (15, census 2026-10-26)

`xray.py sched` on each, deciding schedule of the first inverted pair:
11 after register allocation (mostly entry blocks, cycle 0-12), 4
before. Reasons: 5 "second not ready" (a dependency, e.g. a store
waiting for a load), 4 lower rank, 2 due deadline, 2 greater height, 1
more successors made ready, 1 register-pressure source-order tie. Only
the last is a plain source-order tie. In the others the ROM's graph for
that block differs from ours although registers already match (the
drafts score 2). (These reasons predate the finding that rank is ignored
after allocation; func_0203f1f0's "rank" pick is an after-allocation
program-order tie, below.)

### After-allocation ties traced to the first schedule (census 2026-10-27)

When the after-allocation pass takes the first of a pair only because it
comes first in program order, that order is the first (before-allocation)
schedule's output; `xray.py sched` now reports that schedule's pick for
the pair. Census 2026-10-27 (`build/research/census-0127.tsv`, 207
unmatched): 20 of the 76 schedule drafts have such a tie (25 blocks). The
first schedule's reason: lower rank 12, a tie there too 3, the two in
different blocks merged later 2, height 1, deadline 1, register pressure
1, second not ready 1; in 4 (func_020a652c, func_ov007_02139b10 x3)
allocation added the first instruction (a spill store, `add rN, sp, #8`).

Rank 0 (pcode flag 0x10) was a register copy `mov rX, rY` in every case
seen: the first of the pair in func_02041af8 (0xb8), func_ov003_02137820
(0x26c) and func_ov004_02136d70 (0x634), and the coalesced copy in
func_0203f1f0. Under ordinary priority the lowest rank wins a
first-schedule tie, so such a copy goes before a tied constant or ALU
instruction; in register-pressure (cost-only) selection rank is not
consulted and equal cost keeps the earlier instruction in input order.
In func_ov003_02137820 the ROM puts `mov r2, #1` before `mov r3, r0`
(the copy of arg 0's 0 into arg 3) only in the first of three
`x->f = func_020a41dc(0, X, n, 0)` calls; the other two match. Flags
0x10 and 2 come from the opcode descriptor (`mwccarm-first-schedule.md`):
0x10 on copies (rank 0), 2 on loads (rank 3); other instructions rank by
register operands (reads and writes 2, write only 4, no write 1). The
copy carries 0x10 from creation; no pragma clears it. `xray.py sched`
names each rank.

Before the first schedule, `0x4ffc90` checks selected statement boundaries:
at -O4, a signed raw PCode count greater than 100 starts an empty successor
before lowering the next statement. Count 100 stays; 101 starts a successor.
Existing PCodes stay in the old block, and one statement can overshoot the
threshold. See [the hook contract](mwccarm-rescheduling.md#block-lineage-and-hook-sites).
In func_ov003_02137820
seven extra pointer copies (removed as dead before the first schedule,
so adding no height) took a region from 94 to 101 pcodes; the split put
the constant before the copy at equal cost in pressure mode, 5 -> 2
(mwccarm-rnd; information only, not plausible source). A ROM order that
no key explains near a long block may come from such a split.

Signedness of call arguments (2026-10-27): func_020c52a0 matches with
its extern for func_020c0fa0 declaring the third parameter `s32`, as the
callee defines it (the draft had `u32`, so CSE made a conversion
temporary for `m` that took a spill slot), plus `q` declared last
(`docs/research/mwccarm-guide-cases.md`); `u32 m` with `q` last also
matches. Each edit alone makes it worse (7 -> 26). Trials over the
census-0127 drafts, none of which found another such case:

- 43 drafts pass a local to a parameter of the other signedness;
  flipping each such local alone (68 variants): none better.
- 151 drafts declare a matched callee's integer parameter differently
  from its definition (143 in signedness at the same width, mostly s32
  vs u32). The definitions' types for all of a draft's externs at once:
  1 better (func_ov004_02139840 36 -> 35), 59 worse, 91 same. Same-width
  signedness only: 0 better, 15 worse, 128 same. A matched callee's
  narrow parameter types are not a caller contract (codex-b, batch 998):
  func_02036aac compares the full incoming r0-r2 against signed node
  fields, and its caller func_0202be28 passes r2 from an `ldrb`, so the
  callee's s16/s8/s8 signature would make the caller sign-extend. Check
  the callee's asm for its own narrowing before narrowing an extern.
- Pairs of one local's signedness flip and one declaration moved first
  or last, in the 83 same-shape and moved-only drafts (14826 variants):
  only func_020c52a0's old draft and func_ov008_02134fe0 (71 -> 61), where
  `u32 t` -> `s32 t` alone gives the gain. A paired search mode would
  not pay.
- Externs as incomplete arrays in groups (search mutate, fa8fd330): two
  complete globals in one worst-case alias set get a scheduler memory
  edge (`mwccarm-scheduler-memory.md`); func_0210ecf4 needed both
  converted (28 -> 17). Pairs and all-together over the 27 other drafts
  with two or more used scalar/struct externs: none better.
- Type mode on multi-name declarations (f89f3e9d; func_02029ef0 and
  func_0202ac50 matched with `s16 maxx` from `s32 minx, maxx, ...`): over
  the 68 drafts with such lines, 13 scored lower. 7 were kept after
  checking every value the narrowed local takes (func_0204d770,
  func_020d52e0, func_020f0518, func_ov000_01ffcab4, func_ov003_021344f0,
  func_ov004_02135ca4, func_ov004_0213932c; 5 needed the split); 6
  truncate real values (e.g. `u8 xe` zeroes `(x0 + w) << 12`, `s8 idx`
  from a byte load). A lower non-matching score from a narrowing is a
  lead to check, not a gain; search now names narrowed locals. Checking
  values is not enough: a narrow local promotes to signed int, so
  func_ov000_01ffcab4's `u8 al` needed `(u32)al << 24` (codex-b; same
  code); search flags such shifts.
- Role reassignment (banjo, batch 1009): func_02087060, registers only,
  went 85 -> 0 when a simulated annealing chose which local fills each
  role (loop counters, table pointers, per-expansion channel and clamp
  temps), plus clamp-copy order and declaration order
  (`build/research/banjo_b1009_annealer/`, a hand-written generator for
  this one function). The match rewrites 270 lines: the four macros
  expanded, each expansion and loop given its own choice of local, new
  locals added. From the 85 draft, search.py `--modes xray,order,decl`
  for 600 s stays at 85: no generator reaches it (search merges locals
  but never splits one local's separate uses), and its moves are greedy.
  Expanding the macros alone leaves 85. A general mode needs a
  statement-level CFG with liveness (the function's loops are gotos) to
  rename a local within one region only when it and its replacement are
  dead across that region, then annealing over those choices with
  declaration order. Built as `search.py --modes roles` (tools/cflow.py:
  control flow with gotos and switch, webs, liveness, interference). A web
  may take another variable of its type or a new one; an integer type
  its values provably fit (each definition `v = E;` with E's range known,
  so no store truncates), across signedness only where each use's
  expression path cannot tell (casts, stores, arguments, indexes,
  equality, bitwise ops; arithmetic only into u32; no ordered compare,
  `/`, `%`, `>>` on the affected path); another pointer type with casts;
  and block declarations can be hoisted. Statement moves come from
  order mode. On func_02087060's 85 draft: same-type renames only 84;
  with cross-type holders, hoisting and statement moves 69; with group
  moves and a higher temperature 63 in 15 min, still 63 after 45 more
  (14809 variants). banjo's 0 also has block-local `u16 p` declarations
  where ours hoists or keeps them, which no move here creates.
  Sweep over the 32 open registers drafts (180 s each, 2026-10-27):
  func_020be910 26 -> 0 (registered), func_ov004_02137fec 26 -> 5,
  func_ov011_0213dec0 42 -> 16 (then 0: codex-a's search declaration
  order on it, 2026-10-28), func_02077200 32 -> 14, func_0205e280
  21 -> 18; 25 unchanged; 2 not parsed (an aggregate declaration, a
  preprocessor line in the body). Runs vary: a rerun of func_02077200
  found nothing, one of func_ov004_02137fec stopped at 16, so run it
  longer or twice. Pointers held as other pointer types (casts) were not
  needed by any gain and are off by default; the mode removes unused
  declarations and gives its new locals the draft's names where free.
  Declaring a local in the one block that uses it (dead on entry), the
  shape banjo's match has, is a move too: from the 63 variant, 15 more
  minutes stayed at 63.

- func_0203f1f0 (score 2): the first schedule takes `and r2, r1, #1` over
  `mov sl, #0` on its deadline, with height 5 through a copy (rank 0) that
  coalescing later removed. Inlining `w = v & 1` removes the copy and
  gives the ROM's order there, but the multiply is then selected as
  `lsl #31` / `lsr #27` (score 3); `(u8)(v & 1) * 16` keeps the copy (2).
- A tie in the first schedule follows source order in func_0204e4ac:
  `r6 = e[2]; lr = e[1];` gives the ROM's 0x258-0x268 exactly (the score
  rises 28 -> 33 through register numbering elsewhere). In func_020866b4
  swapping either macro's two byte-extract statements changed nothing.
  The difference is opt_propagation (mwccarm-rnd,
  `mwccarm-first-schedule.md`): func_0204e4ac's draft turns it off;
  with it on, expression propagation substitutes the definitions at
  their uses and dead-store removal deletes the assignments, so
  statement order does not reach the first schedule. `xray.py sched`
  reads the draft's pragma and says which case applies.

## Release build has no listing

mwccarm keeps the CodeGen pipeline's phase-dump calls ("AFTER REGISTER
COLORING", "FINAL CODE", gated on the byte at 0x63d504, the
`debuglisting` option) but the listing routine (0x5051b0) is an empty
stub. `#pragma debuglisting/dumpir/dumpphases on` and `-help all` produce
nothing. Hence the injected hook.

## The xray hook

`tools/xray/hook.c` is built with clang for i386 Windows, linked by
`xray.py` into a new `.xray` PE section of a copy of mwccarm.exe
(`build/xray/2.0/sp1p5/`), and three calls are redirected to it (two in
colorinstructions, one before final assembly). The hook only writes when
`MWCC_XRAY=path` is set; with or without it the objects are identical to
the original compiler's (checked with cmp).

Layouts used (sp1p5):

- IGNode, 0x36 bytes, array at `*(0x63ba40)`: +0 next, +4 Object*
  (variable, or 0 for a temp), +0xc spillCost, +0x28 vreg, +0x2a color,
  +0x2c flags (1 spilled, 2 pushed, 4 coalesced, 0x200 register pair),
  +0x2e degree, +0x32 edge list (edge: +4/+8 next for the lower/higher
  end, +0xc low vreg, +0xe high vreg).
- PCode: +0 next, +4 prev, +8 block, +0x24 cached byte offset,
  +0x28 opcode, +0x2a condition (0xe = AL), +0x2c argc, +0x2e args of 0xe
  bytes (kind 0 = register, class, effect 1 read / 2 write / 4 last use,
  reg). A surviving PCode object can connect virtual and physical operands,
  but later passes can replace objects. The +0x24 offset can also be stale
  after adjacent instructions move; validate final order and encoded bytes
  before mapping an instruction address back to a virtual register.
- Object: +8 HashNameNode*, name string at +0xa.
- PCodeBlock: +0 next, +0x14 first pcode, +0x1c index.

## Final snapshot and emitted instruction order

The final hook is the call at `471d6d` to `4fe660`. It records the linked Z list
before calling the original helper. When enabled, the final scheduler
(`4ff8c0`, called at `471d51`) runs before this hook; layout and encoding have
not finished. The
retained offset fixture has an ADD/MOV swap: their cached +0x24 fields remain
`7c`/`80`, while final list order and ELF words put MOV at `7c`, ADD at `80`.
Layout `4f8970` writes those fields; final scheduling can relink instructions
without updating them. Later layout rewrites the offsets.

Current xray maps by final-list position, with an instruction-count check;
it does not use +0x24. On the verified ordinary ARM late paths, surviving
instructions keep their flattened order. Literal replacement `515130` and
direct-call lowering `517010` replace one instruction at the same position.
ARM946E's `ff` indirect call stays one instruction; the `77` form on the verified valid-target path expands
to two. Literal-pool placement `515740` can split a block and add a skip branch
or padding, while preserving the old instruction sublist's order. Pool data
are excluded from the decoded code stream. See also
[mutations after final scheduling](mwccarm-rescheduling.md#mutations-after-final-scheduling).

For these code-only ARM lists, with accurate code/data classification and no
other filtering loss, late processing adds a nonnegative number of code
instructions. Equal counts therefore exclude those additions and retain the
positional association. This is a bounded result, rather than a general
one-PCode/one-instruction identity rule.

The decoder premise matters. A neutral literal `0xe51f0010` itself decodes as
`ldr r0,[pc,#-16]`. Before `925d8632`, pool inference processed that data word
and falsely removed a real EOR from a seven-instruction function; the count
check rejected it at 7/6. A one-bit control literal retained 7/7. The current
filter ignores a word already identified as pool data, and both saved cases
now retain 7/7. All 122 positions in three earlier ARM fixtures were also
checked against encoded opcode classes, physical operands and immediates.

The examined single-reference, one-word mid-function pool fallback inserts a
branch after the old literal load, with the pool immediately after that branch. A synthetic replay of this
native-derived layout exposed another condition: objdump prints its zero-offset
load as `[pc]`, which the original matcher missed. The resulting false data
inference could remove the old load and cancel the added branch's count,
passing the guard with the old literal PCode paired to the branch. This was
a model witness, without a larger source compilation.

`8673f6ac` recognizes `[pc]` as a zero-offset literal load. On this route the
real load now identifies its pool before inference reaches the data word;
the fake load is ignored, the added branch stays in the code stream, and the
count guard rejects the additional instruction. Current-source replays check
both the saved programs and this synthetic layout. No unsafe equal-count
case remains established on the reviewed paths after these fixes. The larger
fixture was stopped before any compiler run.
Arbitrary Thumb alignment/long branches, pre-existing data directives,
backward-first-use or unreferenced data, and unclosed Block-flag writer cases
are outside this ordinary ARM conclusion.

## Pitfall: host calls after a spill

A kernel32 call (WriteFile, GetEnvironmentStrings) from the hook after
`insertspillcode` has run crashes inside wibo's thunk (SIGILL/SIGSEGV,
stock and patched wibo alike); the same call earlier in the function
works. The hook therefore buffers the whole dump (8 MB) and writes only in
`xray_final`, and reads MWCC_XRAY through the compiler's own getenv
(0x403730) rather than GetEnvironmentStrings.

## Open

- A complete source-to-IR model of every temp creator; the bounded
  lifetime/frontend models require transformed boundary state.
- Spill rounds: each pass renumbers; only the last (R 1) pass counts.

## Loop counters copied by CSE (func_020264fc, 2026-10-27)

batch 1026: a loop with three `if (X[i].v) { free(X[i].v); X[i].v = 0; }`
blocks over 0x14-byte elements, ending in `ms(&D[i], 0, 0x14)`. Reproduced
standalone (`xray.py raw FUNC SRC` now takes functions outside
symbols.txt):

| Counter | `i * 0x14` | Counter node |
|---|---|---|
| `u32`/`s32` | 3: one at the top, one in blocks 2 and 3 before the call (the ROM's shape) | a front-end temporary (`@51`, v16, the lowest number); the named `i` is merged into it |
| `long` | 1 (shared across the calls) | the named `i` (v30) |
| `u32`, `opt_common_subs off` | 6 | the named `i` (v16) |

The copy comes from front-end CSE's second standard pass (0x579e00,
creating the temporary through 0x4a49c0 at 0x579ebd; the first pass
makes 17 temporaries here, the second 1), not from its preparation step
0x579430, which made no copies on these tests (its callback 0x63a810 is
null). The new temporary is put at the head of the temporary list, so it
is given v16, ahead of the named `i` (v34); coalescing keeps the lower
number (mwccarm-rnd, 2026-10-28; mechanism and controls in
[mwccarm-frontend-cse.md](mwccarm-frontend-cse.md): the shared expression
is the counter's `unsigned int` -> `unsigned long` index conversion, and a
`long` counter with `(int)` index casts gets the early copy back, so the
declaration alone is no recipe). None of seven rewrites kept
the named counter with three products: `<=` and reversed tests, `for`
instead of goto, `i = i + 1`, a per-iteration copy, an `(s32)` index, the
`ms` call first (4 products). The draft needs the counter numbered late
(`xray whatif --at v31=225`); which source makes the counter a late temp
is open (answered below: `optimization_level 2`).
Further controls: every counter type of 32 bits or less (`u8`, `s8`,
`u16`, `s16`, `int`, `unsigned`, `u32`) gets the copy and three products;
`long` and `unsigned long` keep the named counter and share one product.
The copy is numbered among the first vregs (v16-v20 of 16-92) whether the
loop is at the top level, inside an `if`, inside a `switch` case, in an
inner block or in a `static inline` helper. So a late counter number in the ROM
does not come from any of these forms.

`#pragma optimization_level 2` is such a form (pikmin, batch 1049):
func_020d1020 matched (39 -> 0) with it beside its opt_* pragmas, its
array-index counters staying named locals instead of merging into low
`@N` CSE temps; one u32 counter per ROM register, loop tails as
`if (!c) break; goto body;`, and no cast in the compare (a cast brought
the merge back). A sweep of levels 1/2/3 over the 108 unmatched drafts
(rnd, main f8f335d8) matched func_0204f6c0 at level 2 (4 -> 0; also
level 3) and took func_ov008_0213429c 122 -> 108, but it placed the level
after the drafts' opt_* pragmas, undoing them. Rerun with the level first
(main 7325fe97, both of those now carry it): func_02026fa0 63 -> 62 and
func_ov003_021352f4 104 -> 103 at level 2 or 3; level 1 never helps.
search.py's pragma mode tries level 2 with every set.
On a `for` version of this section's loop (rnd fixture, `opt_strength_
reduction off`): level 4 shares one `i * 0x14` product, level 2 makes
three, level 3 none (the pointer is stepped), the counter named `i` in
each. Mechanism (pikmin, 2026-10-29, neutral fixtures and a patched
compiler both ways): at level 4 and up, option +0x20a (0x63d6ec, no
pragma) runs the IR optimizer's pass loop twice; the second common
subexpression pass (0x579e00) unifies the `@N = (ulong)i` conversion
copies the first left into one low-numbered temp that becomes the
counter. Levels 2 and 3 run one pass, so `i` stays named; with mixed
strides one pass still merges, but into a late temp next to `i`. No
opt_* pragma, alone or all together, stops it at -O4.
`#pragma optimization_level N` re-runs the option initializer, so opt_*
pragmas before it are overwritten; write it first. Level 2 is -O4 with
eight options off (loop invariants, strength reduction, lifetimes,
unrolling, vectorizing, empty-loop removal, loop rotation, non-register
access optimization) plus the single pass and a backend address-mode
change; level 3 keeps the eight.

Further neutral controls (mwccarm-rnd, 2026-10-29) separate retaining three
products from making the counter late:

| Control | Actual products | Counter and remaining later persistent values |
|---|---|---|
| Signed/unsigned 64-bit counter with index narrowing | 1 | The counter reserves v30/v31 and remains earlier than computed values |
| CSE off, one used byte-offset holder | 3 | Counter v17/r9; three array bases and three stored-zero values remain later |
| Three used array-base holders, default propagation | 3 | Counter v20/r6; three stored-zero values remain later |
| Same holders, propagation off, one or three named zeros | 3 | Counter v21/r5 or v23/r5; the DD base and a persistent stride value remain later |
| One additional used DD-base holder, propagation off | 3 | Counter v22/r4; the named DD base is v16, while the stride remains v42/r11 |

The 64-bit fixtures each exercise fourteen actual rejected narrowing candidates;
the parent multiplication still shares. The offset control has one actual counter
web feeding all three products. Its stored zeros capture the initial zero before
the loop; the backedge bypasses those captures. The fresh canonical CSE-off
baseline has six MULs plus one MLA, so it has seven multiply-containing sites;
the historical six-MUL note lacks the original scratch needed for exact replay.

The base/zero controls each retain eight mutually interfering persistent values.
With propagation off, three named zeros become one backend value; the one-zero
and three-zero controls have identical text and relocations. Extra source names
therefore do not establish distinct live values or a later effective counter.
Frontend Object reservation, computed vreg, active representative and physical
color must be checked separately. The additional DD holder changes the order
of a genuinely used base value and retains the same counter web and three
products. All twelve active virtual nodes correspond to the prior one-zero
control with identical flags, costs and complete neighbor sets, including
physical constraints. Reordering only the DD base in that earlier graph predicts
the measured active push order, simplify decisions and colors. Inactive slots
differ (33 versus 34 allocatable slots overall). The counter is last among the
seven principal values simplified in the same sweep; the stride simplifies earlier and keeps r11. This is a bounded
source ordering result. The r4 counter remains a named Object, with a higher
persistent stride vreg; it does not establish a late anonymous counter creator
or a source recipe for the original function.

