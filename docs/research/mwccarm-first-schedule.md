# What reaches the first schedule, and how tied moves rank

Source statement order can disappear before ARM lowering. In the measured
`020866b4` and `0204e4ac` controls, IRO expression propagation substitutes defining
expressions at later uses; dead-store removal then erases the original assignments. Scheduler
rank flags have a separate origin: the selected opcode descriptor initially
supplies bits 0x10 and 0x2; later conditional nodes can differ. Neither conclusion
is inferred from final assembly order.

All evidence uses original mwccarm 2.0/sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`, with explicit PC53. Disposable observers
must match the original complete ELF at identical source/output paths. Compiler
reconstruction and fixtures remain in the private `mwccarm-decomp` repository.

## Statement swaps and expression propagation

Ten controls compare the original source, adjacent statement swaps, and the
actual propagation gate at `63d6e3`. CSE remains enabled throughout. Baseline
`020866b4` has propagation enabled; baseline `0204e4ac` explicitly disables it.

| Source cohort | Gate | Actual input to first scheduling |
|---|---:|---|
|866 baseline / CALC swap / APPLY swap|1|All 62 canonical block lists agree|
|866 baseline / CALC swap|0|CALC mask pairs reverse in blocks 23 and 45|
|866 baseline / APPLY swap|0|APPLY mask pairs reverse in blocks 28, 49 and 61|
|4e baseline / load swap|0|Block 28 byte loads change 1,2 to 2,1|
|4e baseline / load swap|1|Both load 2,1; all 41 canonical block lists agree|

Original `547cb0` first linearizes frontend nodes through recursive `546fd0`.
This boundary preserves the edited initializer order. Later insensitivity is
therefore not parser normalization.

For the CALC calls, the argument list is r,g,b. With actual `63d70d=0` and
`63a1b4=NULL`, native recursion visits b,g,r,callee. Original IRO CSE materializes
reused promoted arguments at those use positions: blue temporary @174 precedes
green @172, despite the numeric allocation names. The original extract assignments
still have their source-dependent order at this point.

Second `IRO_ExpressionPropagation` (`568650`) substitutes the extract expressions
into the fixed-position temporaries and APPLY updates. Following `IRO_DeadStore`
(`56d040`) removes the now-unused initializers. This is the first persistent
equality of the measured assignment projection. Original `4f6790`, binary lowering
`537830`, and the native input lists then confirm the blue/green emission order.
The argument traversal is established under the captured gate/callback state;
it is not a universal evaluation-order claim.

The 4e reverse control is equally concrete. Propagation replaces the first MMIO
store's cast of `lr` with the `e[1]` load, while the `e[2]` initializer remains
earlier. Dead-store removal deletes the old `lr` assignment. Both source orders
therefore present loads 2,1 to first scheduling. There is no need to assume an
unmeasured reason why the other initializer remains.

The bounded diagnostic is to inspect the surviving definition/use chain before
trying statement permutations. Propagation-off is a causal control here, not a
general matching recipe: all ten variants remain unmatched, and some scores
worsen substantially.

## Rank flags start with opcode properties

Original constructor `500460` initializes PCode flags from the descriptor at
`5e774c + opcode*1c`, flags offset 0x14. Mnemonic is offset 0 and format offset 4;
the format-table base `5e7750` must not be confused with the record-name base.
Constructor adjustments add other bits, but do not change 0x10/0x2 in the observed
returns. In the original four-control rank cohort, every captured phase snapshot
also agrees with the current opcode's descriptor for these bits. This is a
cohort observation, not an invariant for every later PCode.

| Opcode | Descriptor | Special flag | Initial consequence |
|---|---|---:|---|
|0x0e|iCOPY|0x10|rank 0|
|0x18|iLDB|0x2|rank 3|
|0x7b|register `_mov%s`|0x10|rank 0|
|0xa5|`ldr%s`|0x2|rank 3|
|0xb2|shifter/immediate `mov%s`|neither|count register effects|
|0x10e|`cpy%s`|0x10|rank 0|

Original rank helper `4febf0` applies these rules in order:

| Condition | Rank |
|---|---:|
|flags & 0x10|0|
|otherwise flags & 0x2|3|
|otherwise register-kind operands include a write and a read|2|
|otherwise a write but no reads|4|
|otherwise no writes|1|

Read/write effect bits are 1/2. A register shifter MOV is not automatically rank
4: a captured form reads and writes registers and ranks 2. Immediate/write-only
MOVs rank 4. Flag 0x2 belongs to a load family, including observed load-multiple
and byte/halfword loads; it is not a generic non-copy flag.

Later batch991 captures in `0210ad1c` and `020f2d3c` contain conditional opcode
0x7b nodes without the descriptor's copy bit 0x10. The original/observer ELFs
remain identical. Evaluate rank from the actual node flags and operand effects;
do not restore descriptor bits when replaying a later phase. This agrees with
the conditional-MOV boundary in `mwccarm-copy-coalescing.md`. It does not identify
the precise writer that changed those flags, and constructor checks remain intact.

The ov003 argument copy is already born as opcode 0x7b/flag 0x10 before backend
CSE. Pre-RA coalescing changes its source virtual register to r0 without changing
that flag. At the relevant first-schedule tie, copy and constant have latest 5,
height 40 and uncovers 0; rank 0 beats rank 4. The flag was not added by the
scheduler. No verified C pragma simply clears these two descriptor bits.

PCode offset fields must not be assumed to equal final emitted-byte addresses.
In this cohort the copy and
constant's final PCode offsets are four bytes ahead of their actual ARM positions;
identification uses opcode, operands and creation provenance, then actual objdump.

## Raw PCode splitting before scheduling

A seven-alias source experiment improves the ov003 draft from five differences
to two at unchanged size, fixing the targeted constant/copy pair. The coordinator
accepts this as mechanism evidence only: seven pointer copies are not a plausible
original-source reconstruction or a landing recommendation. No natural source
recipe or whole-function MATCH is claimed.

At the captured optimization level 4, `4ffc90`'s debug-position split branch is
inactive. At these statement boundaries it splits when a signed-16 count at
block+0x28 is strictly greater than 100. Lower optimization levels have another
debug-position branch; this is not a universal count-only rule. This is raw PCode
count, not C statement count or final ARM instruction count. In the selected
baseline region the count is 94 at the selected statement boundary; the artificial aliases make it
101 and trigger a split there.

The seven alias nodes survive generic CSE but become unused. The generic
dead-code sweep `509d00`, at observed deletion caller `509d4b`, removes all seven
before the first coalescer. None reaches the first scheduling DAG. Each therefore
adds **zero first-schedule height in this experiment**. They are not seven
surviving moves removed later by coalescing.

The real argument copy is separate: it survives and still ranks 0. Its measured
latency is 1, but its height is the successor-path quantity, not a per-source-copy
cost. After the split, its height changes 40 to 34 and the zero producer changes
41 to 35. This measured six-unit reduction comes from the changed DAG, not a
seven-unit height addition.

The selector also changes path. Cost-only pressure selection requires both
`63a364 != 0` and a nonzero low byte from original `4fea00()`. This can vary inside
pre-allocation scheduling; it is not itself a before/after-allocation label.
Original `4ff590` replaces a selected candidate only for strictly lower cost.
At equal cost it retains the earliest eligible node in its linked input order,
without consulting rank. The split case presents constant then copy at cost 17,
so the constant wins despite ranks 4 and 0. The baseline uses ordinary priority
and picks the rank-0 copy at the previously described tie.

Two source-specific compiler interventions establish causality. Forcing only the
baseline's count-94 split reproduces the alias variant's normalized code and all
relocations; suppressing only the variant's count-101 split reproduces baseline
code and relocations. Their scores reverse five to two and two to five. These
interventions change compiler decisions and output; they are not neutral hooks,
source repairs or hypothetical MATCHes.

The same selector distinction corrects a historical c4 explanation. At cost 19,
the earlier argument copy wins over the load because it is first, not because
its rank is 0 rather than 3. Existing `xray why` and private selectors already
handle this correctly. Two captured-state regressions verify both that case and
the ov003 rank-4-first case; disabling pressure selects the opposite candidate
in each test. Displayed rank fields must not be treated as active comparison
keys in the cost-only path.

Parent reproduction passes seven neutral controls, two explicit decision
interventions, 2,624 statement predicates, 11,376 selector choices and both
normalized code/relocation cross-equalities. Private `aef086a` preserves the
mechanism, the corrected historical explanation and selector regressions.

## Evidence boundaries

Parent reproduction of the input-order cohort passes ten whole-ELF-neutral
controls, 536 first-schedule blocks and 3,946 input PCodes. Lists are read directly
from the block's linked input immediately before its original first `4ff750`,
not from scheduler DAG enumeration or final assembly.

Canonical list equality covers opcode, flags, ordered argument kinds/classes,
register effects/numbers and signed immediate values. Pointer payloads and
remaining union bytes are excluded. The assignment projection renders supported
assignment/unary/binary nodes and keeps unsupported-kind markers. Neither is full
IR or relocation identity; original-versus-observer ELF equality is checked
separately for every source.

The independent rank cohort passes four neutral controls, 3,078 constructor
returns, 1,559 native rank answers through Python and C models, and 23,714 phase
snapshots. Valid captured operand records are model inputs. Observed descriptor
agreement does not prove that no unobserved transient writer exists, and this
model predicts neither dependencies nor full source correctness.

Private commits `ff8b20c` and `ae7ff5e` preserve the input-order and rank cores,
with parent proof records in `evidence/`. Source-control work on the ov003 tied
copy is separate from these core proofs; no whole-function MATCH is claimed here.
