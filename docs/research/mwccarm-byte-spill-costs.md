# Byte locals with spill cost five or more

Target: original mwccarm 2.0/sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`.
Compiler source, fixtures and raw evidence remain private.

A byte local can reach ordinary spill cost 5 with one definition: an observed
active byte web had two charged read regions, one definition and no COPY
penalty, giving `2*2 + 1 - 0 = 5`. A second definition is not required.
The region separators are actual matching-class operand effect-4 bits,
including those on other registers. They are not a count of textual reads,
calls or source assignments.

## Observed source mechanisms

One independently authored byte-sample checksum keeps values across opaque
recorder calls and later arithmetic. One channel also has a conditional clamp
assignment. The source was fixed before observer construction or any compiler
execution; there was no outcome-driven source or pressure search.

The first estimator visit has nine assigned byte Objects with actual current
operand uses and singleton virtual-register roots. Their recorded Type size
is 1; the source explicitly uses unsigned char. All listed webs have NULL
rematerialization, IGN flag `0x8000` clear, and no protected `0x80/0x400` bits.
All five blocks have weight 1 and size optimization is off.

|Observed byte values|L|D|C|Ordinary cost|
|---|---:|---:|---:|---:|
|Five unchanged sample channels|2|1|0|5|
|Conditionally reassigned channel|3|2|1|7|
|Two more frequently consumed channels|4|1|1|8|
|Channel also consumed by the clamp|6|1|2|11|

The reassigned channel has two actual effect-2 definitions in the same current
web. One is a property-`0x10` COPY: it adds one weighted D charge and one
unweighted C charge to that destination. At weight 1 these cancel in `D-C`.
Its observed cost 7 is the joint result `2*3 + 2 - 1`; attributing 7 versus 5
solely to the extra definition would be wrong. No source variant was run as a
causal control, and this does not map every C statement to a particular PCode.

## What separates the read regions

`592340` walks blocks forward and each block's PCodes backward. For the current
register class, the relevant order within each instruction is below. Matching
reads, definitions and effect-4 operands require kind 0 and that class.

1. For a property-`0x10` COPY whose second operand has the current class,
   charge both raw register endpoints to C, without block weight. The native
   guard does not separately test the destination class.
2. Remove each matching defined register from pending reads, then add block
   weight to D.
   Removing pending reads at a definition does not charge them to L.
3. For each matching effect-4 argument, charge every pending register to L by block
   weight, then clear the pending sets. The trigger can be a different register.
4. Insert matching read registers into the pending set; duplicates do not add entries.
5. After the backward block walk, charge any remaining pending registers at
   block entry. The sets start empty for each block.

At the first estimator visit, the cost-5 example has two reads of virtual
register 27 in the same block. There is no intervening definition of that
register or basic-block boundary.
This is the relevant forward order, with unrelated operations omitted:

|Zero-based forward ordinal|Recorded operation|
|---:|---|
|3|Call with physical-register-13 PCode operand effects `0x7`|
|5|First read of virtual 27|
|7|Another call|
|13|ADD: last read of another virtual register, 28, effects `0x5`|
|14|Second read of virtual 27|

In the backward walk, the second read first makes 27 pending. The other
register's effect-4 at ordinal 13 flushes it and contributes L+1. By ordinal 7
it is no longer pending, so that intervening call adds no L charge for 27.
The earlier read then makes it pending again, and ordinal 3's physical-register
PCode operand flushes it for the second L+1. Both charges are effect-4 flushes;
neither is a block-entry charge. A call exists between the reads, but counting
calls would misidentify the two actual charge points.

The cost-7 channel similarly has two later-block reads split by another
register's last read, plus a read in an earlier block charged at another
physical-register-13 effect-4. Its observed COPY definition does not itself
flush pending reads into L. The exact supplied effects and instruction order
explain these totals; the producer of those effect bits remains external.

## Reading the formula

The stored ordinary cost is signed-32-bit wrapping `2L + D - C`. D and L use
actual block weights; C does not. A second retained definition can increase D,
but a COPY may cancel its unit contribution. A source assignment can instead
disappear, use another web, or change rematerialization eligibility. Repeated
reads can share one pending-set entry or be erased uncharged by a definition.
Byte width does not appear in this formula.

Other cost branches must be checked first: nonNULL rematerialization uses
`L-D-C`; otherwise IGN `0x8000` uses `2L-1-C`. Higher block weights can also raise
the ordinary cost. Those are counter rules, not additional source cases tested
here. Protected scores, degree, pushed/coalesced state and actual simplify
choices are separate from the numeric stored cost.

## Validation and limits

Exactly one original and one observer compile succeeded. Complete 3,016-byte
ELFs are byte-identical; both post-run input/toolchain pin audits passed.
The frozen trace has 30 paired events, one named backend epoch, two graph
iterations and two estimator calls, with x87 CW `0x027f` at all 60 boundaries.

The accepted estimator, independent raw reverse-order accounting and a separate
provenance/accounting audit agree on all 119 node records, including physical
and unnamed nodes. Immediate estimator inputs, nested reference marking,
current Object/Type/VarInfo/reservation/root/operand identities and every charge
are bound within each iteration. Counters use raw Arg.reg indices; parent maps
serve provenance and must not remap the estimator inputs.

This establishes a bounded source-to-active-byte-web occurrence and accounting,
not a universal C recipe or a source-comparison experiment. It does not prove
who sets effect-4, a complete C liveness predictor, a forced spill winner,
spill placement, final code optimization or a source edit for any game.
No game compile, matching, registration or ROM build was part of the study.
