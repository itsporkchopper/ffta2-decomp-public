# ARM scalar load/store merging

Original sp1p5 callback0x58c2d0, registered by0x58e100, folds eligible scalar
loads/stores into LDM/STM in peephole pass0x50ba40. It immediately returns
while allocator coloring flag0x63a364 is nonzero: this fold runs AFTER physical
allocation, before final scheduling. Earlier aggregate expansion can produce
multiple instructions independently, so an emitted LDM alone does not locate
the pass that created it.

## Ordinary ARM word pairs

Pair helper0x58b360 returns the lower-address instruction. For ordinary
scalar/immediate forms it requires the same base, equal widths, adjacent
offsets, and alignment unless the target's alternate alignment flag permits
otherwise. Either instruction's flag0x80 rejects the pair. A load overwriting
its own base must be the higher-address access.

With ordered=true, physical value registers must increase strictly with
address. Gaps are allowed: low-address r0/high-address r2 can qualify. The
ROM's `ldr r0,[base,#4]; ldr r2,[base]` has the reverse register/address order
and cannot fold through this path. The draft's low r0/high r1 can fold.
Instruction order itself is not the address-order test.

Passing the pair helper is insufficient. Ordinary scalar-to-multiple
construction also requires the lower displacement0 or4, choosing IA or IB.
For example offsets12/16 can pass adjacency yet fail construction. The output
is a register mask; it does not require a contiguous register interval.
Symbolic, indexed and writeback cases have additional separate contracts.

## Search and crossing instructions

The driver skips blocks with flags&0x180 and walks PCode backward, repeating
until no transformation succeeds. The callback searches backward then forward
within the block, stopping at call-flag8 instructions. Its loops impose no
fixed instruction-distance limit.

Motion still has safety checks. Memory helper0x58bdb0 blocks crossing a write
when the relevant flags require ordering or alias helper0x559ba0 reports
overlap. Scalar register helper0x58be10 rejects crossing reads/writes of a
load destination or writes of its base; stores reject writes of source/base.
The ordinary crossing helper accepts word LDR/STR only. Full indexed/writeback
discovery and extensions of existing multiple masks remain separate static
contracts in the reconstruction.

## Evidence and matching implications

Seven original/observer controls are complete ELF-neutral: three batch961
scratch functions containing selected volatile low-word reads, their exact
plain counterparts, and one two-store control. The selected volatile reads
carry rejection flag0x80; ordinary counterparts carry0x22. This is an observed
correspondence, not a complete model of every volatile producer.

Each plain game fixture folds one pair into LDM{r0,r1}; each volatile fixture
folds none. The store control emits `stm r0,{r1,r2}` (word0xe8800006).
Independent parent replay checks3,463 scalar pair decisions, including405
reverse/equal-register rejections,22 gapped-register positives and251 flag80
rejections. It explicitly skips86 unsupported forms. All654 pre-allocation
callback invocations return without merging. Twelve unit tests and strict
i386 C11 syntax checks pass.

Four successful before/after transformations verify opcode, base and mask
from the PRE operands of the observed deleted pair. This is conditional
construction-shape validation; it does not independently predict the full
callback search. All four runtime merge pairs are adjacent in PCode; crossing
motion conditions above come from original code, not a nonadjacent runtime
control. The pair-predicate predictions themselves use PRE operands only.

For batch961's ROM order, inspect physical register/address order before
changing memory qualifiers. The mismatch can arise from allocation even when
the merge pass runs normally. These research controls are not proposed game
source changes.

Private artifacts in local-only `../mwccarm-decomp`:
`src/load-store-multiple/{merge.c,model.py,trace.py}`,
`notes/load-store-multiple.md`, and `tests/load-store-multiple/`.
The README supplies fresh `probe.py --out UNIQUE_DIRECTORY` and offline
`validate_trace.py --out SAME_DIRECTORY` commands. Frozen v2 contains seven
cases; the earlier six-case evidence is preserved separately.
