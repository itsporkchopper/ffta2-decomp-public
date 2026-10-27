# mwccarm spill costs, insertion and scheduling

Original sp1p5 SHA-1 `6153c610734690650e563e03c5bbf45c9a060ee6`.
Readable C, predictive Python, fixtures and neutral observers remain in the
local-only `../mwccarm-decomp` repository. This extends the allocator notes
in [mwcc-regalloc.md](mwcc-regalloc.md).

## Cost construction

ARM `estimatespillcosts` (0x592340, xSpill.c) differs from the simple PPC
read/write sum. It resets three signed32 counters per node: reload regions
L (+0x10), definitions D (+0x14) and copies C (+0x18).

For each block it scans PCode backward, maintaining a set of pending reads.
Definitions remove their register from the set and add the block weight to
D. Last-use/kill arguments (effect4) charge all pending registers by that
weight and clear the set. Reads then add their register. Block entry charges
the remaining set once. Copy instructions add one to C for both operands,
independent of block weight. Effects are read1/write2/last-use4.

The final signed32 cost wraps as in the original:

```
rematerialization instruction present: L - D - C
otherwise node flag0x8000:             2*L - 1 - C
otherwise:                            2*L + D - C
```

Negative costs occur in real drafts. They are used directly, without a
clamp or absolute value. Rematerialization construction is an input contract;
the source-level meaning of node0x8000 remains unassigned here.

Single-block helper0x592200 and operand flags also set protected-score bits.
For a node referenced in one block, it marks its first definition argument
0x100 and last read0x200. The backward scan uses a second set to recognize
that interval and set node0x80. Other exact protected-bit conditions are in
the private model; a protected node is deprioritized, not excluded forever.

## Loop weights and forced-choice ties

Optimizer loop-weight helper0x5483d0 produces depth0..6 weights
`1,8,64,512,4096,4097,4098`: multiply by8 while the current weight is below
4096, then add1. Estimation uses weight1 in optimize-for-size mode regardless
of the recorded block weight. An alternate global mode and extreme uint16
wrap cases remain outside runtime coverage.

`simplifygraph` (0x513590, Coloring.c) scans vregs ascending and immediately
pushes nodes with degree<K, updating neighbors during the scan. When a full
scan makes no such progress, its hard-candidate list is descending. Scores:

```
node flag0x80:  exact binary32 FLT_MAX
else flag0x400: exact binary32 FLT_MAX/2
else:          signed32 cost / signed16 degree
```

It seeds the best candidate from the list head and replaces only for strict
less-than. Equal minima therefore retain the highest current vreg. After
pushing that candidate it resumes easy scans. Forced removal is optimistic;
coloring may still find a register for it. The final linked stack reverses
push order for coloring. Pair-degree decrements remain static-only evidence.

## x87 comparison and validation

The original uses signed integer loads and x87 division, retaining quotients
in registers through comparison; a Ghidra float annotation does not mean a
binary32 memory rounding. For signed32 costs and positive signed16 degrees,
distinct same-sign rational scores have relative spacing greater than
2^-46. Rounding at 53 or64 significand bits cannot collapse or reverse them.
The bound applies to negative scores too; zero, opposite signs and the exact
positive sentinel scores preserve their order. The private model uses exact
rational comparisons and rejects nonpositive finite denominators. This does
not establish precision invariance for the entire allocator or compiler.

Eight frozen fixtures include three actual drafts (`func_020743ac`,
`func_020c5758`, `func_020ea9b0`), nested loops, size mode, depth and controls.
Independent parent runs at both precisions each passed complete original/
observer ELF equality,22 simplify invocations,987 cost-node predictions,
56 forced choices,26 equal-minimum choices and16 negative-cost nodes.
All eight cross-mode complete ELF pairs also match after GNU objcopy strips
debug data. A persistent observer handle retains every function; pass IDs
are contiguous from1 in each fixture. Validation predicts from pre-pass graph/PCode state, checking
costs, protected flags, actual selections, predecision degrees and the final
returned stack. Node0x8000, pair0x200 and the alternate weight mode are
explicitly static-only; controls did not activate those branches.

Private artifacts: `src/spill/{spill_choice.c,model.py}`,
`notes/spill-choice.md`, `tests/spill-choice/`, and compact parent evidence
`evidence/spill-choice-parent-verification.json`.

```sh
FFTA2_ROOT=/path/to/ffta2-research python3 tests/spill-choice/probe.py --out /tmp/spill-proof
python3 tests/spill-choice/test_model.py
```

The driver locks its unique output directory and requires full ELF neutrality
before accepting traces. The model consumes the existing interference graph,
PCode and rematerialization pointers; it does not reconstruct their upstream
creation or the complete source-to-allocation pipeline.

## Entry spill placement and later ordering

`insertspillcode` (0x592c50) visits blocks forward and instructions backward.
A spilled definition normally gets a store immediately AFTER its defining
instruction, through0x526df0. Rematerializable definitions and ArgInit
PCode0x8000 take deletion paths. Conditions and spill-object/displacement
selection are preserved by the bounded model. Deferred reload helper0x592ba0
inserts BEFORE its recorded earliest-read anchor; the full read-region and
new-temporary algorithm remains an explicit private-source helper contract.

The relevant order in these five fixtures is:

1. Pre-allocation scheduling has already ordered register-parameter copies
   and incoming stack loads before stores are inserted.
2. Reverse spill traversal inserts stores at those existing definition sites.
3. Cleanup retains the copies. The NEXT graph construction coalesces and
   deletes11 entry copies (caller0x50afe2), leaving their stores in place.
4. Final coloring/rewrite and post-allocation scheduling determine the visible
   order, including dependencies caused by physical-register reuse.

This distinguishes actual inserted stores from earlier parameter setup.
`rewritepcode` can delete identity copies generally; these particular copies
disappear during graph construction instead. Insert/delete helpers clear the
scheduled flag;0x4ff8c0 schedules blocks with count>1 and flags&0x11b==0.

| Draft | Stores | Verified entry cause |
| --- | ---: | --- |
| func_020c5758 | 3 | Incoming c load uncovers one successor; independent structure load uncovers zero. |
| func_020ea9b0 | 2 | Saving incoming a has deadline0 versus independent c store1; r0 is then reused. |
| func_020743ac | 3 | Physical r0 reuse orders stack load, spill store, next r0 load. |
| func_020455fc | 4 | Pre-RA moves two stack loads before copies; reverse insertion leaves forward a,b,c,d stores, later scheduled c,a,b,d. |
| func_020a652c | 3 | Inserted bb store precedes i=0 on equal active keys: current program order. |

Opcode rank and pressure mode apply ONLY before allocation (global0x63a364;
rank gate0x4ff6da). The former `xray.why()` wrongly attributed the last case
to rank1 beating rank4. A stronger captured post-RA tie selects rank3 before
rank1. The corrected tool takes the phase explicitly, omits post-RA rank
from active keys, and says current program order. Its captured four-node
regression produces a different order if rank is enabled.

Independent fresh parent runs passed five complete ELF comparisons,15 store
anchors in exact visitation order,26 complete post-RA block schedules and
322 ready selections. Twelve private model tests and strict i386 C syntax
checks pass. The model receives the actual selected spilled nodes and PRE
PCode; schedule replay receives the captured DAG, latencies and resource
cycles. It does not infer every dependency or parameter-width effect from C.
For width experiments, compare the pre-RA order, selected spills, inserted
anchors and post-RA DAG before attributing a change to declarations alone.

Private artifacts: `src/spill-insertion/`, `notes/spill-insertion.md` and
`tests/spill-insertion/`. Reproduce with its `probe.py --out UNIQUE_DIRECTORY`,
then `validate_trace.py --out SAME_DIRECTORY`; `FFTA2_ROOT` selects this
research worktree. Each frozen fixture contains one function per process.
