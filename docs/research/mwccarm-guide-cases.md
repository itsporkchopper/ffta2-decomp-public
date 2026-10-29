# Compiler-backed repairs for matching-guide cases

These experiments use the original mwccarm 2.0/sp1p5 executable, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`, with the approved PC53 launcher.
Compiler observers run only in disposable copies. Stock and observed compilations
must produce identical complete ELF files before their traces are used.

Four item-7 cases now have independently checked source repairs. After the
coordinator-approved effort cap, `func_020c4f6c` remains open with a checked
exact-size, two-unit draft improvement. Its source study is frozen; first-schedule
input-order and rank-flag work is described in
[the first-schedule study](mwccarm-first-schedule.md).
The negative controls below establish boundaries; they are not
recommended replacements.

## A mismatched extern creates a spill carrier: func_020c52a0

The original draft has seven differing instructions at the correct size. Its
caller declares the third parameter of `func_020c0fa0` unsigned, while the actual
callee defines and compares that parameter as signed. The callee's ROM uses a
signed CMP/BLT loop test as well. Correcting that parameter to `s32` and moving
the local `q` declaration last produces **MATCH, 0x45c bytes**. The fix landed in
`43a56be`.

The incorrect declaration causes repeated signed-to-unsigned conversions of
`m` loads.
Original CSE temp creation at `579ebd` introduces their carrier, assigned v44
and stack slot 0x1c. The original `q` is v72 and receives slot 0x38. Correcting
the declaration removes the conversion carrier. Moving `q` last then gives it
v56/slot 0x1c and gives `m` v72/slot 0x38. All fourteen observed allocations
replay in ascending virtual-register order.

Changing `m` itself to unsigned also matches when combined with the declaration
move, but the signed-prototype repair agrees with the actual callee definition
and retains the local's signed type. The general recipe is to check definitions
and call-site types before attempting stack-slot permutations. A type mismatch
can create an anonymous temporary that occupies a slot before any source local.

## Anonymous result numbering: func_02036590

The original draft has seven differing instructions at the correct 0x58-byte
size. A private source variant now independently checks **MATCH, 0x58 bytes**.
Its order is: load `a` and `s`, compute the full-width product, load `px`, load
`b`, compute the x sum, mask `b`, load `py`, then perform the two output stores.
All five plain input reads still precede either store; the 32-bit unsigned product,
logical shift, mask and store order are preserved.

The compiler's generic arithmetic lowering at `537830` reserves an output
virtual register before recursively lowering operands. Source Object registers
can be unused while anonymous arithmetic values carry the actual code. The
first scheduler can move loads later without renumbering those existing values.
The successful source order controls the creation and lifetime of those values;
moving declarations alone does not express the same change.

The decisive step was moving the `b` load after `px` in a version that already
staged the x sum. This implemented a captured-graph renumbering prediction:

| Live value | Baseline vreg/register | Intermediate | Matching source |
|---|---|---|---|
|Product|34/r4|33/r6|32/r7|
|px|29/r7|34/r5|33/r6|
|b|33/r5|32/r7|34/r5|
|x sum|36/r4|35/r6|35/r6|
|py|30/r6|38/r4|38/r4|

The matching loop body is scheduled before allocation only. A post-RA schedule
reported elsewhere in the trace belongs to its three-instruction preheader;
it must not be mistaken for a second schedule of the fourteen-instruction body.

The matching candidate is privately preserved as
`src/guide-cases/rotation-fresh/func_02036590-b-after-px.c`, SHA-256
`a15d4e08eb1a63eb163026b7a5a5c07981b4f100ea35359d98009fd5ff28ac19`.
The matching owner registered and landed it on main in `b1d1e2f`.

## Staging loads changes the simplify sweep: func_02036690

In the original draft, the product's final use precedes a square result in the input
to the first schedule. The original scheduler moves the square before that use,
creating an interference edge. In the successful allocation graph, the product
has degree 15 with K=14 and waits
until the second simplify sweep. Final ROM instruction order alone cannot tell
us the graph that its compiler allocated. Turning off the verified CSE option
removes five CSE carriers but leaves the generated ARM code and this overlap
unchanged. It does not solve the rotation.

A fresh fixed-graph inverse-order experiment motivated a source experiment,
but the observed winner realizes a different valid order from that hypothetical
permutation. The simpler source's bx/ax values are v45/v46, ahead of product v47.
Both the baseline and winner retain the product-square interference edge and
degree 15 at the start of their successful allocation graph.
The baseline's product v40 is scanned before those neighbors and waits until
sweep 2. In the winner they are already removed at the product's first scan:
its effective degree is 13, below K=14, so it is pushed in sweep 1 and receives r3.
The repair changes simplify scan order; it does not eliminate the scheduler edge.

The simpler matching source reads bx and ax before computing one explicit
32-bit unsigned product k, computes y, uses the staged ax in x, then stages az before
computing z. With `opt_propagation off`, it checks **MATCH, 0xb4 bytes**. An initial
matching control repeats the product and lets CSE share it; that control returns
to score 11 with propagation on. Repeated-product CSE is unnecessary for the
final repair. The candidate also corrects the square-root helper's return
declaration to its actual `u32` definition.

Removing ax staging returns to score 11 and the second-sweep product; removing
az staging leaves score 6 while the product still receives r3. The two stages
therefore have separately measured roles.

This preserves the full-width unsigned arithmetic before the arithmetic shifts,
reads inputs before the output stores, and adds no calls or arguments. It is a
different lowering control from the `02036590` repair; moving that function's
statements into this draft was not sufficient.

The simpler private source is
`src/guide-cases/rotation-fresh/func_02036690-explicit-k-staged-inputs.c`, SHA-256
`3924ed72a83f0a8bbc9ced9ec45a9633ac9b168288d1eba7433af7f65875e9ee`.
The matching owner registered and landed it by main `5b43b15`. Seven independently rerun neutral
controls replay fourteen allocator graphs and 140 output reservations,
including the propagation control and the separate staging ablations.

## Grouping frame objects changes a scheduling edge: func_02056fb4

The original `func_02056fb4` difference is a zero versus an allocation-added stack
reload, rather than the older guide's shift/OR example. In the traced post-RA
schedule the reload's latest/height values are 0/5, versus 1/4 for the zero, so
the reload wins before a program-order tie is considered. All six topological
orders of the unchanged block reproduce that choice. Reordering the input list
alone cannot repair this captured DAG.

Grouping the existing volatile `line` and the 62-element value buffer in one
local structure changes the original scheduler's DAG without adding memory
accesses. The grouped controls add a latency-one edge from the line store to
the `a->str` load. This raises the zero's height from 4 to 5 and lowers its latest
value from 1 to 0. The pointer reload stays at latest 0/height 5: the tie now
selects the zero first, producing the ROM's zero/reload/store/string-load order.
The old six-order result remains valid for the old DAG; the repair changes an
edge rather than permuting that DAG's input list.

Explicit pointers to the global byte buffer and the frame's value buffer,
declared before the original scalars and initialized after the second body
memset, repair the remaining base-register assignment. Only the original
lifetimes-off pragma is required. The result independently checks **MATCH,
0x37c bytes**, with line at sp+8 and values at sp+0xc. It adds no volatility,
calls, arguments, reads or writes.

The two base values both have spill cost 632 and degree 25. Naming the data base
gives data v43 and values v44; the strict equal-quotient tie picks the higher v44
first. Reverse coloring then places values in fp and data in sl, as required.

The private candidate is
`src/guide-cases/init-fresh/func_02056fb4-group-frame-bases.c`, SHA-256
`c02d8937a424eb82b87453f5e949e7a71910c0b3d39d0b97221d3978ae16bfbc`.
The matching owner registered and landed it in `bea7c89`. Four independent whole-ELF-neutral
controls replay eight allocator graphs, four slot events, 64 post-RA blocks and
723 picks. The dependency and changed zero height are asserted for every grouped
control. The full internal alias predicate remains outside this reconstruction.

## Remaining slot/schedule case: func_020c4f6c

For `func_020c4f6c`, the current draft also has a hoisted-add size difference.
The historical exact-size draft still has the slot swap. Its named `q2` register
is unused after backend CSE; the live value is an anonymous result numbered after `base0`.
Changing the named pointer declaration does not reorder that result. A private
control using a nonescaping volatile pointer local reaches the correct size and
score 2, with stack accesses corresponding to the ROM. Its ADD/MOV scheduling
inversion remains unresolved.

An independently audited neutral trace establishes the exact replacement:
`q2` is emitted as named v56, with provenance through ExpandIR v22 to call-result
v139. Original `4f6790` adds only the final copy to v56. First backend `505100`
forwards the same four byte-load bases from v56 to v139, and the copies disappear
before `50b610`. An earlier private label identifying v121 as q2 was incorrect:
v121 loads `p->y` through p/v47; named `r7` is v50. One base0 use also forwards
v59 to v82, while three later uses remain v59. The full reason for that difference
is not established by the provenance observer alone. The private correction and audit are in
`fece5b0`.

A separate neutral scope observer reconstructs the distinction. `505100` starts
each unvisited region with reset value/copy tables. `505020` carries state along
sole-successor paths only when the target has exactly one predecessor; at forks
it recursively visits unvisited single-predecessor children with scoped undo.
Multiple-predecessor joins become reset roots. Single-predecessor status alone
does not guarantee inheritance if linked-order traversal starts an unvisited
root there. The q2 mapping reaches its four loads; base0's later reads are in
reset regions. Parent replay reproduces 28 blocks, 11 resets, 12 fork scopes and
14 rollbacks, taking block-local expression/alias effects as explicit inputs.
This scoped rule is preserved privately in `73c25c5`; it is not a complete model
of expression CSE or a matching source recipe.

Neutral phase observers identify address-mode propagation (`5134f0`, callback
`512c30`) as replacing a virtual address ADD and its outgoing argument copy with
an ADD directly to r0. A decision-changing experiment suppressing that forwarding
does not alter the final ELF: pre-RA coalescing makes the same replacement.
Suppressing both until first scheduling retains the copy but still leaves the
same final output. Combining that with a source frame load for `c` also fails:
the native selector still chooses the argument copy at the equal-pressure point.
That observation alone does not establish rank as the tie-breaker. These are measured
limits on proposed repairs, not source recipes or patches to the shared compiler.

Parent reproduction separates five whole-ELF-neutral observational controls from
three decision-changing controls, replaying sixteen allocation graphs and eight
forced conflict queries. All three interventions remain output-equal to their
own stock controls; output equality alone does not make them observation-only.
The separate memory checkpoint recomputes thirteen frozen ELF equalities and
2,403 scheduling picks; its baseline is repeated across suites.

The bounded final source study rechecked 21 original-compiler controls. A genuine
conditional join can retain the named q2 and repair the slot order, but tested
forms add TST/CMP instructions and register differences. Wide pointer and scalar
carriers do not improve the prior two-unit draft. Four final whole-ELF-neutral
controls replay 60 post-RA blocks and 773 picks. This open-case report is private
`9495b76`; no MATCH or general source recipe is claimed.

The preferred partial source additionally fixes the full-width signed third
parameter of `func_020c0fa0`:
`src/guide-cases/slots-fresh/func_020c4f6c.signed-prototype.c`, SHA-256
`30a015e8346932bfb698a3ceb99ae4d4055145d663336001cbca6313987a610e`.
Original-compiler check reports two differing units at exact 0x334 bytes. It was
handed to the coordinator for draft landing, not source registration.

## Evidence scope

Independent parent runs reproduce eleven whole-ELF-neutral rotation controls,
twenty allocation graphs including failed spill rounds, and 194 arithmetic
output reservations. The graph replay accepts captured graphs as inputs; it is
not a C-to-interference-graph predictor. A separate parent run of the successful
`02036590` experiment reproduces three additional neutral controls, three graphs
and 21 output reservations. Eight separate slot/init controls are
whole-ELF neutral and replay 84 slot events, 165 post-RA blocks and 1,832 picks.

Private compiler reconstruction, traces and variants live in the local
`mwccarm-decomp` repository. Rotation checkpoint `098d3b4` preserves the earlier
failed predictions without presenting them as source fixes; `e96207a` preserves
the successful creation-order experiment, `b7ac14c` the interpolation repair,
`08e3dad` the slot/init controls, and `4ec7d7a` the grouped-frame repair.
Negative c4 memory and forwarding checkpoints are `2ae338c` and `4491d3b`.
These experiments
do not register sources, modify shared compiler executables, or run ROM builds.
