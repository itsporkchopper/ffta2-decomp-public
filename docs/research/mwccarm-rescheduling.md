# When a scheduled block needs scheduling again

A list mutation can clear a block's scheduled bit even when its final list
and instruction count return to their earlier values. A predictor must track
the transformation and the bit transition. Comparing final assembly or counting
new instructions misses delete/reinsert replacements.

This study targets original mwccarm 2.0/sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`. Compiler source, executable models
and raw observations remain private. Native addresses below identify CALL
instructions, rather than their recorded return addresses.

## Invalidation and the later scheduler

Remove `0x4f8820`, insert-before `0x4f8870` and insert-after `0x4f88f0` change
the signed instruction count and clear block flag `0x8`. Append `0x4f87d0`
changes the count but preserves that flag. A subsequent insertion does not
restore a flag cleared by deletion.

The block driver `0x4ff8c0` invokes scheduling `0x4ff750` only when the signed
count is at least two and `(flags & 0x11b) == 0`; it then sets `0x8`. Procedure
optimization eligibility, object flags, optimization level greater than one,
and the selected scheduling target gate invocation of the driver itself.
The initial driver also requires ARM mode. The final driver lacks that ARM
test. A Thumb mutation later in driver source order therefore does not prove
that an earlier Thumb schedule is being repeated.

For prediction, track three separate facts: whether an initial schedule
actually occurred, whether an intervening operation cleared `0x8`, and whether
the final driver and block gates permit scheduling. Upstream transformation
success must be predicted separately from the helper's effect.

## Block lineage and hook sites

The historical 43 of 1822 final schedules without an earlier schedule are
first-observed schedules. Existing logs do not distinguish newly created blocks
from existing blocks that grew or became eligible. `Y` records the actual Block
pointer **after** scheduling; `O` records its resulting PCode list. Neither is a
birth event. Parsed schedule records do not retain `Y` as an identity field
(the parser uses it transiently for mutation attribution). List intersections
used by reports do not establish native parent/child lineage. `M` logs mutations only
while the affected block has bit `0x8` set; absence of `M` is not absence of change.

The decimal-100 codegen boundary is separate from late pool flag `0x100`.
`0x4ffc90` checks the current signed 16-bit PCode count at **Block +0x28** at
selected statement boundaries. At level 4, count 100 stays and count 101 starts
an empty successor
before lowering the next statement. A statement can overshoot 100. The helper
moves no existing PCode suffix and emits no explicit branch PCode on this path;
it creates a CFG edge. Report a boundary **after the old block's M PCodes**, with
old/new pointers, rather than a cut at PCode 100 of M.

| Observation | Native hook contract |
|---|---|
|Statement boundary|Calls to `4ffc90` at `500316`, `500358`, `500370`, `500390`, `5003ad`, `5003cc`, `5003f4`; `void(u32 weight)`, callers zero-extend statement u16 `+8`.|
|Count boundary|CALL `4ffce0 -> 4f8740`, after signed count `>100` at `4ffccd`. `4f8740` is `void(void)`; incidental EAX is not a Block return.|
|Other boundary reason|CALL `4ffcc2 -> 4f8740` when `sym` byte `63d733 !=0`, signed count `>0`, and signed optimization-level byte `63d6dd <=1`.|
|Actual boundary birth|CALL `4f871e -> 4f85e0`, `Block*(void)`, returns new Block in EAX and writes current pointer `63a224`. Snapshot old/current pointers before and after the outer request.|
|Other fresh blocks|Observe constructor returns from `4f85e0`, `4f8b10`, `514b90`, `514c50`; retain caller and phase. This selected inventory is not compiler-wide allocation coverage.|
|Merge and unlink|`4f8c40(A,B)` transfers B's body into existing A; snapshot both lists before/after. `4f8750` unlinks and sets `0x20`; it does not free the Block.|
|Procedure binding|Read native procedure `63a7b0`, assigned at `4718b3` before lowering. Stock hook `cur_proc` is assigned too late. Reset `4f8240` (canonical CALL `47194b`) starts a new epoch; native Block IDs restart.|

The current statement pointer is `63a89c`; `63a328` and Block `+0x24` carry
statement **weight**, a separate field from the PCode count at `+0x28`.
The weight is not a source line or PCode index. For each paired event
record sequence/parent IDs, procedure epoch, constructor generation, caller,
phase, actual pointer, Block ID `+1c`, raw/signed count `+28`, flags `+2a`, weight,
head/tail `+14/+18`, and ordered PCode pointers with owner `+8`. A pointer or ID
alone does not prove lifetime across resets. At scheduler entry/return retain
actual identity and both lists; record driver/block skip inputs too. Reject
truncated or unpaired records, cycles, count/list disagreement and unknown
lifetimes before claiming complete lineage. An observational hook must preserve
the original call/return contract and pass whole-ELF neutrality controls.

There are established ways to change scheduling regions without this boundary.
`502290` can merge compatible adjacent blocks through `4f8c40` when their signed
count sum is below 100 (plus CFG, flags and equal raw byte `+2c` guards). An
existing neutral trace demonstrates one Block growing from 2 to 5 PCodes through
movement and merging. In the supplied existing 10-to-68 raw trace, both `Y`
records name the same pointer: 8 original members survive, 46 come from other
earlier `O` lists, and 14 were absent from every earlier `O` list. Those 14 are
not thereby proven newly allocated. This establishes changed membership, not
the exact merge/birth sequence or the causes of the 43 historical schedules.
The initial `4fce80(0)` loop
work can create blocks after the first scheduler but before allocation; spills
and frame work can grow existing lists. The normal late-pool `514ca0` suffix
split occurs after the final scheduler and cannot explain an earlier schedule.

## Parameter homes, spill stores and a surviving scheduled receiver

An ordinary selected-register spill store cannot by itself keep its current
block scheduled. The proved walker `592c50` calls store wrapper `526df0` at
`592ebb` with side argument zero. The wrapper inserts after the definition at
CALL `526e1a`, clearing that actual owner's bit `0x8`. Allocation and this
insertion precede final scheduling. If the final driver is enabled and the
same surviving owner reaches its prepared per-block gate with signed count at
least two and `(flags & 0x11b) == 0`, it is scheduled. A prologue label or unchanged final instruction count is no bypass;
frame-address replacement can also clear the bit before the final driver.

Ownership can change that conclusion. The already established merge
`4f8c40(A,B)` removes each donor node from its actual old owner, clearing that
owner's bit, then appends it into A without clearing A's bit. If the actual
owners differ, A was already scheduled, and neither the optional A-tail deletion
at `4f8c95` nor another receiver invalidator runs, a transferred spill can reach
final scheduling in A with bit `0x8` retained. The late `502290` route permits
that bit: it requires valid adjacent unique-edge CFG, A flags clear under
`0x111`, B flags clear under `0x112`, equal alignment byte `+0x2c`, and the sum
of sign-extended counts strictly below 100. A nonbranch connecting tail can
avoid the optional deletion. The other caller `502550` deletes A's tail at
`50261c` before merging, so that full path does clear A's bit. Actual late
spill-to-fallthrough-merge preservation remains unobserved. This is a conditional
owner-change mechanism,
not an established C spelling for placing a parameter store.

The selected canonical incoming-register home route uses a different producer.
In argument initialization
`4fba30`, a used argument with an incoming register word other than -1 and
signed 16-bit reserved register -1 sets `646714` at `4fbb70`; that branch emits
no store. Canonical frame assignment `4fd380` sets the full argument-area word
`63a1d8` to 16 when that flag or classifier `4fc910` is nonzero, otherwise zero.
Before final scheduling, selector `4fd9e0` temporarily installs the supplied
initial block only when byte `6464ad` is zero; a nonzero value returns without
changing the current block. On that enabled path, zero byte `63d4fc` selects ARM
prologue `4fd580`, and the previous current block is restored after normal return.
When the area is nonzero, that prologue requests opcode `0xd3` with base 13 and
literal mask `0xf` at CALL `4fd6a9` through append wrapper
`4f8370`. The wrapper reads the actual destination after construction and
metadata work; its append preserves destination flags. Initial-block bit `0x1`
would exclude scheduling if retained, independently of bit `0x8`.

Two new, mechanism-derived minimal C sources tested this route: an unsigned
word formal returned directly, plain versus top-level volatile. Their source
bytes and origin record were fixed before any execution. Four approved compiler
invocations produced two byte-identical original/observer ELF pairs under the
recorded optimized ARM profile; equality is within each pair. The volatile case
observed effective qualifier bit `0x2`, no-register state, reserved register -1,
and home flag 0 to 1. The plain case reserved register 16 and left the flag zero.
The setter's execution follows from the closed guard and observed transition,
not a dedicated setter-PC hook. The volatile frame window already contained area
16 at entry and exit; no runtime frame 0-to-16 transition was captured.

The volatile fixed request produced one actual six-operand `0xd3` node: SP,
mask 15 and explicit r0 through r3 operands. Its append changed the actual
initial owner's count from zero to one with flags `0x5` unchanged. At the final
candidate gate that owner still had count one and flags `0x5`: the count test
rejected it before the flags test. This does not isolate bit `0x1` as the runtime
cause, or demonstrate append preserving an already-set bit `0x8`. Neither case
scheduled any block in either driver, so neither demonstrates initial-order
preservation or a reschedule. Recorded membership snapshots are not a complete
allocation/free/reuse lifetime proof; the node's alias field `+0x1c` changed
between snapshots, so full header preservation is not claimed.

The plain original emits `BX LR`. The volatile original emits
`PUSH {r0,r1,r2,r3}; LDR r0,[SP]; ADD SP,SP,#16; BX LR`. This binds one legal
source qualifier to a bulk home-save request and observed encoding. It does
not establish an isolated parameter `STR`, a generic constructor-mask theorem,
or a source change that leaves the remaining output unchanged. Volatile is a
mechanism witness, not a recommended edit to a game draft. No such source fix
has been established.

Original parameter Object, mutable VarInfo classification and allocator backing
Object name roles whose actual bindings must be checked; the pointers may
coincide. Current VarInfo flag `0x1` alone does not establish parameter identity.
Historical spill captures with unverified source independence and game-derived
fixtures were excluded from this proof. Compiler source, observer, source-origin
records, raw traces and independent corrections remain private. The finite
probe stopped after four calls with no repairs or source changes.

## Source-looking order and final-driver skips

A block whose emitted instructions resemble source order has not thereby been
shown to skip final scheduling. Its earlier input list, dependencies, readiness,
selection keys or block ownership can differ. The current compilation's spill
and merge events establish its history, not the history of a reference binary.

The closed selector `4ff590` first requires zero remaining predecessors,
earliest cycle no later than the current cycle, and a successful issue test.
With no eligible candidate it returns null; scheduler `4ff750` advances the
cycle rather than falling back to source order. Ordinary priority compares
whether the candidate is due, then larger `uncovers`, then larger height, then
lower rank only while coloring is active. Numerical latest values are not a
separate ordering key once both candidates are due. Exact ties retain the first
eligible node in the current DAG list. The pressure path requires coloring and
`4fea00` returning a nonzero low byte; it uses strictly lower cost, with equal
cost retaining the first eligible node. Post-allocation selection ignores rank
and pressure under this driver contract.

Consequently, at cycle 12, two eligible post-allocation candidates with
latest/uncovers/height 5/0/5 and 6/0/4 must select the height-5 candidate. Reversing
the input list cannot reverse that choice. A candidate with an unmet predecessor
cannot win a tie either. These are conditional native-policy conclusions, not a
reconstruction of the reference binary's hidden scheduling decisions.

To establish order retention, bind the actual final owner and phase, whether it
was previously scheduled, every intervening invalidator or owner transfer, and
its prepared final count and flags. The exclusions remain driver disabled,
count below two, or any flag under `0x11b` set. Removing one reported spill does
not prove bit `0x8` survives other mutations. Switching a selected spilled
definition between store insertion and deletion also invalidates its actual
owner. Conversely, a merge into a distinct scheduled receiver can preserve the
receiver's bit under the conditions above. No general C spelling that removes
these invalidations while leaving the remaining output unchanged is established.
Source statements must also be bound to the surviving PCode list; frontend
traversal and optimizer rewrites prevent equating those orders automatically.

## Established transformation inputs

Allocation-dependent means that the exact condition uses assigned physical
registers, spill selection or finalized frame facts. The same condition can
be evaluated from a captured later IR state, but is not thereby decided from
source or pre-allocation IR alone.

The table combines predicates established from original native code with the
bounded observations described below. A statically established branch is not
automatically a positive runtime example; mode and phase exclusions remain
part of each row's contract.

| Pass / CALL site | Condition and mutation | Prediction boundary |
|---|---|---|
|Local CSE `505100(1)`: insert `504c02`, delete `504c17`|Successful expression lookup supplies a live holder. A differing replacement operand constructs a copy before the old instruction; successful rewriting deletes the old instruction. Both operations clear `0x8`.|Allocation-dependent live-holder, expression and value-number facts; see [constant-register study](mwccarm-constant-registers.md).|
|Peephole `587250`: delete `587354`|A qualifying producer followed by an unconditional compare-to-zero can absorb flag setting; invert the current condition and delete the compare. Exact guards below.|Decidable from complete callback-entry IR and reaching-definition pointers, with an explicit coloring-mode gate. Does not predict those upstream facts from C.|
|Peephole `58c2d0`: deletes `58c7ec`, `58c7f6`, construction through `4f83c0`|With coloring inactive, select a compatible scalar pair or scalar/multiple extension, check offset encodability and crossing safety, insert the combined instruction and delete the selected endpoints in native order.|Physical register ordering/masks, address mode, alias closures and intervening effects are required. Allocation-dependent in this late pass.|
|Constructor `4f83c0`: insert `4f83f6`|Every returning invocation constructs and initializes a PCode, then inserts before its supplied anchor.|Phase and source trigger inherited from the caller.|
|Constructor `4f8410`: insert `4f844a`|Every returning invocation constructs and initializes a PCode, then inserts after its supplied anchor.|Phase and source trigger inherited from the caller.|
|Prepend `4f88c0`: insert `4f88d1` or append `4f88e2`|Nonempty destination inserts before its head and clears `0x8`; empty destination appends and preserves `0x8`.|Destination occupancy decides the helper effect.|
|Frame address resolution `4fcfa0`: delete `4fd1f7`|ARM address PCode `0x80` refers to an Object with tag 1. Emit its frame-relative replacement sequence, transfer metadata, then delete the original.|Shape test uses IR; finalized frame base, offsets and destination registers require allocation/frame state.|
|Frame address resolution `4fcfa0`: delete `4fd0ed`|Thumb address PCode `0x1e6` has the same Object-tag test. Replacement choice also examines following condition use.|Pre-final mutation on the canonical Thumb path; Thumb skipped initial scheduling.|
|Tail conversion `4fbf70`: delete `4fc00f`|Tail eligibility succeeds; ARM interworking is enabled; tail operand tag is 4. Construct address into r12 and indirect branch, then delete the tail call.|Allocation-dependent register-use/save masks and finalized frame facts, plus mode/IR guards.|
|Tail conversion `4fbf70`: delete `4fc056`|Thumb interworking counterpart constructs address into r3 and indirect branch, then deletes the tail call.|Allocation-dependent; before Thumb's sole final schedule.|
|Suffix merge `502a40`: deletes `502ab6`, `502abd`; prepend `502aca`|Eligible CFG predecessors have identical instruction suffixes under native `502970`; delete both copies and move the retained node to the common destination head, repeating backward.|Exact physical-register/operand equality and surviving late CFG required.|
|Coalescer `50ad60`: delete `50aff3`|A copy candidate's source/destination union-find representatives are already equal; delete immediately.|Preallocation-decidable from current IR and representative map. Also runs inside allocator graph rebuilding, so phase identity is required.|
|Coalescer `50ad60`: delete `50afdd`|Distinct representatives pass interference, physical-state, paired/Thumb target and blocked-set vetoes; union the roots and delete the copy.|Preallocation-decidable from the complete current graph/IR contract; retry inputs may reflect prior spill decisions.|
|Reload wrapper `526dc0`: insert `526dda`|Every invocation constructs a reload and inserts before its recorded anchor.|Requires selected-spill, backing Object/slot and pending-read state to decide invocation.|
|Store wrapper `526df0`: insert `526e11` / `526e1a`|Every invocation constructs a store; nonzero side argument inserts before, zero inserts after. The proved spill walker passes zero.|Selected-spill dependent; generic before branch is statically established, without a positive runtime hit here.|
|Deferred read flush `592ba0`: insert `592beb`|A pending spilled register has a rematerialization PCode; clone it with the replacement register and insert before the earliest-read anchor. Otherwise call the ordinary reload wrapper.|Selected-spill/pending-region and rematerialization metadata required.|
|Spill insertion `592c50`: delete `592f24`|A register-kind current-class defining operand names a selected spilled node, and that node is rematerializable or its instruction has flag `0x8000`.|Requires actual selected-spill state; forced simplify candidates alone are insufficient.|
|Color rewrite `513b00`: delete `513ba6`|After replacing operand registers with their assigned colors, a current-class copy's source and destination are equal.|Assigned-color dependent. Other in-place register rewrites do not themselves clear `0x8`.|
|Conditional movement `5024e0`: delete `502513`, insert `50251b`|A selected successor passes the caller's movability/count/CFG guards; move its leading instructions up to branch flag `0x1` before the predecessor branch and assign the same/inverse condition.|Register-free local movement; exact current CFG, counts and caller feasibility required.|
|Conditional collapse `502550`: delete `50261c`|Matching conditional outcomes along a single-predecessor chain; recursively simplify the predecessor, then require current count minus one at most 3 or 5 and a movable body. Move the body, delete the predecessor branch and merge blocks.|Register-free local predicate; count/movability evaluated after recursive changes.|
|Epilogue duplication `502840`: insert `50285f`|Clone each instruction of the selected finalized epilogue before a branch; conditional branches predicate the clones.|CFG selection plus finalized physical/frame epilogue required.|
|Common child-head movement `502ee0`: delete `502f66`/`502f6d`, insert `502f79` or append `502f8b`|Equal eligible child heads under the selected two-child CFG; flag-setting instructions cannot cross a conditional parent branch. Move one copy to the parent.|Physical operand equality required. Append preserves the receiving parent's scheduled bit.|
|Nonadjacent child movement `502ee0`: delete `50301d`/`503024`, insert `503030` or append `50303c`|Equal child instructions pass the native rematerializable whitelist and exact register-read/write crossing checks.|Physical registers, frame/base-register facts and live lists required.|
|Predecessor redundancy `502b70`: delete `502cb3`|A block has one predecessor; equal reverse instruction pairs pass flag-liveness and register-dependency guards.|Physical equality/dependencies required; predecessor instruction remains.|
|Redundant branch `503340`: delete `5033d8` or `5033c4`|Target is the next block, or that next block consists of one unconditional branch to the same target.|Register-free local predicate; actual late CFG/count required.|
|Conditional inversion `5034b0`: delete `5035c0`|A conditional branch skips a one-instruction unconditional-branch block with one incoming edge.|Register-free late CFG predicate.|
|Switch inversion `5034b0`: delete `503606`/`50363a`, construct through `50364a`|Conditional branch followed by the exact PC-relative switch pattern: opcode `0x6d`, mode 3, registers 15/15, literal 2, then `0xbf`. Predicate the first instruction and replace dispatch with a branch.|Physical/encoding pattern required. This branch does not set the fixed-point changed byte.|
|Branch-to-epilogue `503700`: delete `5037f9` or `50377d`|A selected branch targets the epilogue; ordinary blocks allow ARM conditional or unconditional forms, special blocks require an unconditional branch and one-instruction epilogue.|Mode/CFG trigger plus finalized epilogue required.|
|Block merge `4f8c40`: optional delete `4f8c95`, then delete `4f8cda`/append `4f8ce2`|Valid adjacent blocks with a unique connecting edge; remove a direct branch to the successor when present, then move successor instructions into predecessor.|Register-free local CFG predicate. Source deletions clear its bit; receiver append preserves its bit unless its branch was deleted.|
|CSE copy `5048e0`: delete `504902`|Block rewrite eligibility holds and source/destination value numbers agree.|Current value-number state; equality of source spelling or physical registers alone is insufficient.|
|CSE ordinary read `5049b0`: insert `504a14` or `504a77`, delete `504a8f`|Eligible single-register-write read and block rewrite eligibility. Reuse a matching live expression, or forward a remembered store through an accepted load/store conversion. Insert only when needed; successful replacement always deletes the old read.|Expression/holder/value-number/alias-version state and exact conversion/mode inputs. Two distinct insertion sites.|
|CSE special read `504b00`: insert `504b56`, delete `504b6b`|Read flag `0x20` selects this route; eligible single write, block rewrite eligibility and expression lookup succeed.|Same current state contract; this handler has no store-forwarding fallback.|
|CSE alternate read `504c80`: insert `504cdf`, delete `504cf4`|Alternate-read route, eligible expression flags, flag `0x80` clear, block rewrite eligibility and lookup success.|Current expression/holder state; copy insertion depends on destination/holder value numbers.|
|CSE constant synthesis `504720`: insert `5047a7`, delete `5047af`|Expression-handler lookup misses or is disabled; opcode `0x81` or `0x1e7` can be synthesized from an eligible earlier constant using an accepted native recipe.|Ordered candidates, original-destination liveness, loop/preheader and mode/immediate facts. Block rewrite eligibility is not required for this fallback.|
|Soft-float cleanup `5039b0` / `503ac0`: delete `503a37` / `503b51`|Recognized comparison-helper call, next selected compare uses physical return register zero, and following branch has condition zero or one. Delete the compare and map the branch to the helper's condition.|Allocated ARM/Thumb IR and exact helper symbol; unconditionally invoked before final scheduling.|
|Padding `5021d0`: append `502253`|Nonnull destination and positive whole-instruction padding count; append ARM or Thumb NOPs.|Alignment/offset/mode facts. Preserves scheduled bit; caller phase can be pre-final or late emission.|

## Additional CSE and late-cleanup guards

CSE block rewrite eligibility means flags `0x180` are clear and the signed
instruction count is nonzero. This boolean is separate from the argument to
`505100(0/1)`, which controls other eligibility rules. The ordinary read routes
also exclude flags `0x200080` and require exactly one register-kind write.
Expression lookup compares the candidate header and operand value numbers,
uses live holders, and checks alias versions for memory reads. A matching
destination value number can avoid inserting a copy while still deleting the
old instruction. Store forwarding additionally needs a remembered store with
current alias/version facts and an accepted conversion for the specific
load/store opcodes and target mode.

The synthesis fallback is separate: it can mutate even when block rewrite
eligibility is false. Its provider's original destination must still hold that
exact expression. ARM recipes try native encodable differences, shifts,
bit clearing, then an encodable sum; Thumb has smaller immediate recipes
and condition-use guards. Some Thumb recipes insert an additional copy through
constructor calls `501cae` or `50201e` before the outer insertion. These are
current-IR/state predicates, not a rule that two C constants always combine.

Soft-float cleanup `503bf0` selects its ARM or Thumb walker before branch
cleanup/final scheduling, without a procedure-optimization gate. Recognized
symbols are the float/double equality, inequality and ordered-comparison
helpers. If the call is a block tail, selection follows successor blocks
through empty blocks. The native predicate does not add a separate compare
immediate-zero or addressing-mode test. Its exact late call/compare/branch
shape and allocated return register are required.

Padding has a pre-final route through ARM branch layout `503c66` as well as
post-final immediate/deferred-emission routes. The alignment request pads the
previous block in the emission list. Its append operation preserves bit `0x8`
on all those routes; late events cannot explain an earlier scheduler call.

The `587250` fold requires a preceding flags-defining instruction with opcode
`0x7a`, mode 1, unconditional condition and constant zero. The current condition
must have an inverse in the original condition table. Its producer must have
flags2 bit `0x80000000`; pre-allocation MOV `0x7b` is excluded. Block flag
`0x40` prevents the fold. No flags definition or conditional instruction may
intervene between the producer and compare, and no conditional instruction
may intervene between compare and the current branch. Success increments the
producer opcode, clears the producer's special flags2 bit, adds flags `0xa00`,
deletes the compare and inverts the branch condition.

Frame resolution runs after allocation through `4fd380`. Its own local test
has no global ARM/Thumb gate; the opcode selects the replacement family. The
ARM sequence uses immediate add pieces when the finalized offset is encodable,
otherwise materializes the offset and adds the frame register. Every eligible
frame-address replacement inserts at least one instruction and deletes the old
node. An unchanged count therefore still leaves the scheduled bit clear.

Tail conversion is gated by procedure optimization and level greater than zero.
Eligibility `4fbbe0` rejects profiling and requires the expected terminal call,
no other instruction with the native call flag, compatible register-use/save
masks, and zero values for four finalized frame/status globals. Thumb additionally
requires interworking, its separate target gate and no read of r3 by the tail.
ARM interworking reserves r12. Exact eligibility consumes these late facts;
a source function ending in a call alone does not decide it. ARM without
interworking instead changes the tail opcode to `0x71` in place, without
clearing the scheduled bit.

Position-dependent tail addresses can add instructions through `5157a0` and
the insert-after constructor: writable data under RWPI/ARMLET adds its data
base, while read-only/qualified data under ROPI adds the PC base. Object tag,
type qualification and target mode select the correction. Calls to the same
helper during later emission must retain their later phase.

The suffix predicate excludes flags mask `0x189`, requires equal opcode,
condition and mode, then compares each first instruction operand as either
an equal physical register number or an equal immediate. It does not add a
separate flags2 or operand-count equality test. `503200` supplies the required
edge topology and equal block metadata. Branch driver `503c10` calls it early
for ARM at level greater than one, and again after branch rewriting for both
modes. The latter Thumb mutations remain inputs to its first final schedule.

The canonical branch driver runs only for optimized procedures at level above
zero, after frame/tail/prologue processing and before final scheduling. Its
early conditional-movement path requires ARM and level above one. Its repeated
branch cleanup has no additional ARM gate; it resets the changed byte and
repeats only when a transformation sets that byte. Final epilogue duplication
also requires profiling to be disabled. For conditional collapse, target byte
`0x63d6de` selects budget three when zero and five otherwise; the separate
single-arm loop path uses four or twenty. Budgets use actual surviving PCode
counts, which can change after recursive simplification.

For common child movement, the native walk reads the moved instruction's
successor after insertion/append. A predictor must preserve that live-list
behavior rather than assuming an idealized saved-successor loop. In block
merging, deleting instructions from the successor clears that block's bit;
appending them to the predecessor preserves its bit unless a separate branch
deletion cleared it. Opcode or branch-target edits alone have no automatic
scheduled-bit effect.

The `58c2d0` reconstruction predicts the search as well as the final helper
effects. It searches backward first within the block, stopping at the native
barrier. A selected pair failing offset or safety checks switches to forward
search; it does not keep scanning earlier candidates. A multiple extension
requires equal bases, a new value register outside the old mask and an offset
matching the existing lower-register count and increment-before adjustment.
Scalar pairing additionally needs compatible widths, adjacent offsets and
ordered physical registers. Alias closures and register effects are callback
inputs; their creation is outside this model.

An independent audit caught a loadmultiple safety branch that the original
313-callback corpus never exercised. Native `58be10` adds negative three to
the signed operand count and branches on carry: valid counts at least three
skip the loaded-register loop after the base-write test. The previous model
had reversed that branch. A separately versioned correction preserves v5 and
tests the actual native helper with ten padded, isolated input graphs: counts
zero through four under a crossed-register-read or base-write control. Valid
read controls at counts three/four return one; base writes return zero. Low
counts zero/one/two enter the loop and safely reject at its first iteration in
these artificial fixtures. Such malformed counts remain unsupported model
inputs after any base-write early rejection. These low-count read controls are
evidence of the branch, rather than newly supported legal IR.

The coalescer is invoked before initial scheduling and during allocator graph
construction; its address alone does not identify a post-first mutation.
Allocation failure invokes spill insertion and cleanup, then retries graph
building. Success invokes color rewriting before the final scheduler. The
selected spill set and assigned colors are separate inputs: a forced simplify
candidate can still receive a color and avoid spilling.

There is also a distinct interval after the initial ARM schedule and before
allocation: `4fce80(0)` can call `505100(0)` while coloring remains active.
Post-first-schedule transformations must retain this phase instead of being
classified uniformly as post-allocation.

The nested preallocation CSE CALL is `4fcee3`; the later post-allocation
`505100(1)` CALL is `471ca5`. The relative-address pass invokes the former
only after an expansion changed its input, at positive optimization level
and with its own argument zero. Spill cleanup passes argument one and
suppresses that nested CSE invocation.

The spill walker scans blocks forward and instructions backward. Stores are
inserted after spilled definitions on its observed route. Pending reads record
the earliest forward read as the reload/rematerialization anchor. End-of-block
flushes pending reads; the native additional flush-needed byte is initialized
once and remains set after its first trigger for the rest of the invocation.
Empty flushes insert nothing. Complete read-region construction and spill-slot
assignment remain upstream contracts.

## Registered callbacks and dispatch-time mutations

Initializer `58e100` contains 216 native registration sites and 60 distinct
callback targets. Registration depends on Thumb mode and capability bits
`0x20000000` and `0x08000000`; it has no optimization/coloring gate itself.
All eight boolean combinations have exact static chain inventories, without
claiming that all eight describe selectable CPUs. Registration prepends each
link, so dispatch order is the reverse registration order for that opcode.
The canonical late peephole pass requires an optimized procedure and level
above zero, after allocation and before final scheduling.

The dispatcher first checks native deadness and can delete at `50ba07` before
calling a registered callback. Deadness excludes instruction flags mask
`0x14098d` and block flags `0x3`; an otherwise eligible block without incoming
edges is immediately dead. Other candidates require every defined register
to be absent from the actual reverse-live bitmap. This deletion does not set
the dispatcher's changed return byte. A successful callback restarts the chain
for the instruction's current opcode if it remains attached; return success
alone does not prove list mutation or scheduled-bit invalidation.

These additional small callback predicates are established from original
native code; no fresh positive runtime examples are claimed:

| Callback / delete CALL | Exact local trigger and replacement | Required state |
|---|---|---|
|585fb0 / `585fec` or `58601c`|Opcode `0x0b` immediate `0xffff` becomes opcode `0x16`; `0xff` becomes `0x14`. Insert before, then delete original.|IR/immediate predicate if the same instruction survives.|
|586030 / `5860c0`|Byte extension `0x13`/`0x14` references producer `0x18..0x1a` (`iLDB`/`iLDBD`/`iLDBX`); `50b870` finds no intervening read, and the producer destination is absent from current reverse-live bitmap `63cc70`. Set/clear producer secondary flag `0x02000000`, construct copy at `5860b4`, transfer producer association, then delete extension.|Actual producer/operand identities, valid bitmap index and current reverse liveness; no local coloring or mode gate.|
|5860f0 / `586180`|Extension `0x15`/`0x16` references producer `0x1c..0x1e` (`iLDH`/`iLDHD`/`iLDHX`); `50b870` finds no intervening read, and the producer destination is absent from reverse-live bitmap `63cc70`. Set/clear producer secondary flag `0x02000000`, construct copy at `586174`, transfer producer association, then delete extension.|Actual producer/operand identities, valid bitmap index and current reverse liveness; no local coloring or mode gate.|
|5861b0 / `5861e2`|Opcode `0x14` references a producer with opcode `0x2f` and immediate `0xff`; replace with copy opcode `0x0e`.|Surviving producer/IR; no local register-equality or coloring gate.|
|586200 / `586300`|A registered base-plus-immediate memory opcode in the mapping below has zero displacement and references `ADD` producer `0x08`, whose output differs from its first input. Two `50b800` queries find no intervening DEF of either ADD input. Construct the mapped base-plus-register opcode at `5862c5`, transfer both input-definition associations and selected metadata, then delete the old memory operation.|Valid producer/list/operand facts and registered opcode domain; no local mode, coloring or live-bitmap gate. First data register is a load destination or store value.|
|586320 / `5863e7`|Base-plus-immediate memory opcode `0x19`/`0x1d`/`0x22`/`0x37`/`0x3a`/`0x3f` has zero displacement and references `ADDI` producer `0x09` with different output/base registers. No intervening DEF of that base is found by `50b800`; mode guards below pass. Construct the same memory opcode at `5863c3` using the producer's base/immediate, copy flags/base-producer association, apply metadata `501410`, then delete the old operation.|Valid producer/list/operand facts and actual mode; no local coloring gate. The first data register is a load destination or store value according to opcode.|
|586400 / `586499` or `58651e`|Registered word-indexed load/store `0x24`/`0x41` has an eligible `SHLI` producer `0x31` on its base or index association: producer output differs from source, raw count field is 2, and no intervening DEF of that source. Try the base producer first, then the index producer on valid test failures. Construct scaled form `0x23`/`0x40`, propagate associations/selected metadata, then delete the current memory instruction.|ARM-only registration; queried producers must be valid and backward-reachable. Both replacement paths have net-zero count and retain producers. No local mode or coloring guard.|
|586cb0 / `586d30`|Registered halfword extension `0x15` (`iEXTH`) references logical-right-shift producer `0x33` (`iSHRI`) whose third operand has constant tag 2 and signed value greater than 16; `50b870` finds no intervening read of the producer's output. Construct copy `0x0e` at `586d24`, transfer the producer association, then delete the extension.|Producer/operand and exclusive dependency-interval facts; no local mode, coloring or Block-flag gate.|
|586e60 / `586f1e`|Registered `0x31 iSHLI` references producer `0x0b iANDI` with a low-bit mask of width 1..31. Producer output is absent from the fixed GPR live bitmap and an exclusive DEF query is zero. Construct one `0x31`, then one of three second-node alternatives, and delete only current `p`.|All eight configurations; abstract-opcode survival remains external. Two sequential insertions and one deletion give **+1 PCode**; producer retained. Signed wrapped-difference and raw metadata effects are below.|
|5874b0 / `58750f`|Opcode `0x1d1` references producer `0x203`, whose destination/source differ, with no intervening definition of the tested source; replace with `0x1d6`.|Actual register identities and dependency interval.|
|588300 / `588469`|Registered halfword/signed-load `0xab`/`0xac`/`0xad` or halfword store `0xf1` has mode `0x0c`, third-operand tag 2 and raw zero payload; its producer is ADD `0x6d` or SUB `0xf3`. Ordered DEF/inequality/READ and conditional live-bit tests pass. One immediate/register constructor arm, selected associations and `501410` metadata precede deletion of current `p`.|All eight configurations, after earlier callbacks. First data register is a load destination or store value; equality with current base bypasses the producer-output bitmap test. Producer retained; net-zero count.|
|588ad0 / `588b2e`|Opcode `0x1d1` has flag `0x800` and destination absent from reverse liveness; replace with `0x21c` and preserve the specified metadata/flag.|Actual reverse-live bitmap; precedes 5874b0 in this opcode's chain.|
|588930 / `588a99`|Registered AND/EOR form `0x6f`/`0x70`/`0x7e`/`0x7f` has primary flag `0x800` and its destination absent from the fixed GPR reverse-live bitmap. Construct TST `0xf9` or TEQ `0xf8` through the operand-mode arm below, transfer selected associations/flags, then delete the current operation.|All eight registration configurations; valid operand mode, register/bitmap and IR facts remain inputs. Supported replacement arms have net-zero count; a returning diagnostic default is separate.|
|588b40 / `588c3b`|Registered paired multiply `0x51` has each input pair defined by one producer; both producers have the same opcode `0x4c` or `0x4d`, and neither scalar source is defined in the intervening interval. The limited source-order test below passes. Construct `0x66`, apply flag/input-definition writes, delete the current multiply, then update secondary bit `0x02000000`.|Valid paired definitions, two destination fields and scalar source/list facts. ARM-only registration; no general all-registers-distinct test or local mode guard. Producers remain; final count is unchanged.|
|588fe0 / `58923a`|Registered paired add `0x46` selects a paired-result producer `0x66` passing the ordered DEF/READ, class-indexed live-bit and limited overlap tests below. Construct two COPY nodes and one `0x67` accumulator operation sequentially, then delete the current add.|Valid paired definitions, current class/register/bitmap and interval facts. ARM-only registration; producer remains. Three insertions and one deletion give net **+2 PCodes**.|
|589530 via `589430` / `589518`|Registered Thumb shift `0x1fc`/`0x1fe`/`0x1d2` has a same-opcode producer. Wrapper calls `H(producer,current,0)`: signed wrapped count sum is below 32, producer primary `0x800` is clear, DEF of producer source and READ of current source are zero. Current destination/source equality bypasses a current-source bitmap veto. Write current count/source/association, then delete producer.|Two-byte Thumb forms, all eight configurations; default-ARM opportunity not established. Actual READ/bitmap operand is current source, not a substituted producer-output slot. Current remains; count −1. ARM caller bindings are described below.|
|589610 via `589560` / `589430`|Combine an earlier `0xb2` producer with the current shifter operand at `+0x40`, using selector zero. The wrapper/helper gates and shared DEF/READ/bitmap predicates below must pass.|Rewrite current count/source/association, then delete the producer: count −1, current opcode unchanged, deleted-owner scheduled bit cleared. No construction.|
|589620 via `589560` / `589430`|Apply the same shared transformation to the current shifter operand at `+0x4e`, using selector one. Producer fields stay fixed while current fields use the selected record.|Same list change as `589610`; distinct current field/query addresses. Registration and valid IR remain inputs, with no new runtime positive.|
|589630 / `589725`|Registered Thumb LSL `0x1fc` references right-shift `q:0x1d2`/`0x1fe`, whose source association selects LSL `r:0x1fc`. Signed count tests, raw count equality, `q` primary `0x800` clear, DEF/READ queries and a conditional bitmap test pass. Rewrite four current-node fields, then delete earlier `q`.|Two-byte Thumb forms; all-eight registration does not establish a default-ARM opportunity. Current `p` and `r` remain; count −1. No constructor or separate current-owner invalidation; exact intervals/fields below.|
|589910 / `589a57`|Registered Thumb ASR/LSR `0x1d2`/`0x1fe` references LSL `q:0x1fc` with the same raw count, then right-shift `r:0x1d2`/`0x1fe`. Signed/wrapping count tests, `r` primary `0x800` clear and ordered queries pass. Nested destination equalities control an extra READ and bitmap veto. Rewrite three earlier-`q` fields, then delete inner `r`.|Two-byte Thumb forms, all eight configurations; default-ARM opportunity not established. Current `p` and `q` remain; count −1. No constructor/opcode change or independent modified-owner invalidator.|
|58ca10 / `58cb49`, `58cb50`, `58cb57`|Registered `0x6d` has operand mode 2 and associations selecting `q:0x231`, then `r:0x23b`; two DEF queries over the same exclusive `(q,r)` interval return zero. Construct three nodes before `r`, `q`, `p`, then delete `p`, `q`, `r` in that order.|C08-set configurations only, absent retained ARM946 defaults. Valid producer/list/operand and constructor facts remain inputs; three insertions and three deletions give net-zero count. Exact raw field transfers are below.|
|58d660 / `58d714`|Current store has condition `0x0e`, primary flag `0x80` clear and its required alias payload. Scan backward within the same owner; the first same-opcode candidate with positive native `58ce70` address-match result is detached. PCode and alias barriers can stop the scan, in the order below.|Actual flags, alias records and the mode/form matcher contract. Current store remains; one earlier instruction is deleted, without construction. Selected Thumb cases and remaining coverage limits are below.|
|58db80 / `58dc31`, `58dc75`, `58dc84`|Registered ORR `0xc0` has a same-opcode, same-mode producer; mode is 1, the OR of both raw immediates passes `58db10`, and ordered DEF/READ queries over `(p,q)` return zero. Depending on the exact branch below, delete current and return **zero**, or construct one replacement and delete current plus optionally producer.|All eight configurations, after `58dce0`. Valid producer/query, constructor and special-path bitmap inputs. Return value alone does not indicate list mutation; count effect is zero or −1. No new runtime positive.|
|58dce0 / `58dd66`|Opcode `0x6d`, `0xf3` or `0xc0`, mode 2, references constant producer `0x81`; native split helper returns nonzero encodable part. Insert two same-opcode immediate operations, then delete original.|Producer/constant/encodability IR contract; full constructor metadata remains external.|
|58dc90 / none|Coloring inactive, opcode `0x1e0` or `0x1e1`, and no conditional use before the next flag definition; change opcode to `0x1df`, add flag `0x200`, return success.|Closed local CFG has no list helper; scheduled bit is preserved.|
|58e010 / `58e077`|Registered move `0x201` references producer `0x201` with `producer.destination == current.source`; no intervening DEF of the producer's source. With current destination `r` and producer source `s`, equality deletes the current instruction directly. Other successful paths construct `0x201`, `0x222` or `0x1df` as below, then delete the original current instruction.|Valid producer/list/register facts, feature word and selected flag interval. Earlier producer remains; deletion-only changes count by −1, replacement paths have net-zero count.|

`586cb0` precedes `5860f0` in opcode `0x15`'s chain in all eight registration
configurations. Its read query scans backward exclusively between consumer and
producer, comparing operand tag, class and 16-bit register; reaching null also
returns no read, so valid producer lineage is an external IR invariant. Signed
shift value 16 rejects and 17 passes the local width guard. The raw body also
has an opcode `0x13` threshold and accepts other opcodes without that guard;
these are outside its ordinary registered opcode domain. Successful insertion
then deletion preserves the final PCode count while clearing the scheduled bit.
No new positive runtime observation is claimed for this predicate.

`5860f0` follows `586cb0` for opcode `0x15` and is alone for `0x16` in the
retained registration configurations. On success, `0x15` sets bit `0x02000000`
in the producer's **PCode secondary flags at +0x10**; `0x16` clears it. That write
precedes replacement even if the bit already has the desired value. It does
not itself clear the producer owner's scheduled bit; insertion/deletion
invalidate the consumer's owner. Correct producer linkage and any same-Block
relationship remain external invariants. The raw body clears the flag for
other consumer opcodes too, outside its registered domain. Invalid or negative
register indices are outside the bitmap contract. No machine encoding or new
positive runtime observation is claimed here.

For the byte-extension callback `586030`, opcode `0x13` sets the producer's
secondary `+0x10` bit `0x02000000` and `0x14` clears it, before replacement.
Opcode `0x13` has this callback alone; `0x14` first tries `5861b0`, then
`586030`, in all eight retained configurations. Its separate native body
establishes the interval-read, bitmap and producer-range guards; the producer
owner is not separately invalidated by the flag write. Valid IR/lifetime and
phase-survival limits remain the same bounded inputs described above.

`586320` is first before `586200` for all six opcodes in the retained eight
configurations. Its common guards precede a Thumb-byte test at `63d4fc`: ARM
skips the extra restrictions. In Thumb, base-register value 13 requires word
opcode `0x22`/`0x3f`; an odd producer immediate requires byte opcode `0x19`/`0x37`.
Negative even immediates pass the parity guard too. These are local guards,
not complete offset-range or encoding checks. Unlike the READ helper, DEF query
`50b800` has no null-stop fallback: the producer must be reachable backward.
This callback also dereferences the producer without a local null check.

The same-opcode replacement copies both complete PCode flag words and transfers
the **ADDI producer's base-definition association**, rather than the ADDI pointer. Helper
`501410` then propagates selected flag/first-operand effects and copies or clears
payload `+0x1c` according to primary bit `0x20`. Its closed body has no list or
Block-flag writes; insertion/deletion invalidate the old operation's owner with
net-zero final count. Constructor defaults, condition metadata and upstream
alias/IR production remain external. No new positive runtime capture is claimed.

`586200` follows `586320` for all six memory opcodes. Its resolved 39-slot
switch has these exact registered mappings; word outputs `0x24`/`0x41` are
unscaled `iLDWX`/`iSTWX`, rather than scaled `0x23`/`0x40`:

| Input opcode | Replacement opcode |
|---|---|
|`0x19`|`0x1a`|
|`0x1d`|`0x1e`|
|`0x22`|`0x24`|
|`0x37`|`0x38`|
|`0x3a`|`0x3b`|
|`0x3f`|`0x41`|

The producer is retained. The callback transfers the two ADD inputs' definition
associations, conditionally ORs secondary flag `0x02000000`, then calls `501410`.
That helper's own secondary-subset OR applies regardless of the earlier
primary-bit condition; this is **not a full flag-word copy**. Insertion/deletion
clear the consumer owner's scheduled bit despite net-zero final count. The
producer must be valid and backward-reachable for both DEF queries. The body
does not check for a null producer or compare its output with the second ADD input.
Current IR, constructor
metadata and phase/opcode survival remain inputs, with no new runtime positive.

All six registered opcodes select nondefault cases. Other raw switch inputs
call diagnostic `44d0a0`; if it returns, control reaches construction without a
defined mapped opcode. This raw domain has no established abort or return-zero
contract and is outside the supported registered-domain predicate.

`586400` registers only `0x24`/`0x41` in the four retained ARM configurations;
neither chain is registered in the Thumb configurations. Its body has no local
mode test or current-opcode whitelist. The two registered mappings are `0x24 -> 0x23`
(`iLDWX -> iLDWS`) and `0x41 -> 0x40` (`iSTWX -> iSTWS`).

The preferred trial queries the original base's producer association. An opcode,
register-inequality, raw-count-2 or DEF-query failure leads to the index-producer
trial; the fallback returns zero if its corresponding tests fail. Producer
pointers are dereferenced without null guards. Correct association/operand
invariants remain inputs: the body does not validate a shift-immediate tag or
compare the producer's output with the current address-register field. The raw
32-bit count comparison is not itself a shift operation or encoding check.
There is no zero-displacement test on the current memory operation.

| Successful trial | New base | New scaled index |
|---|---|---|
|Preferred base producer; construct `586500`, delete `58651e`|Original index register and its association|Shift producer's source and its upstream association|
|Fallback index producer; construct `58647b`, delete `586499`|Original base register and its association|Shift producer's source and its upstream association|

If both producers qualify, the preferred trial wins. Associations copied without
querying them are not separately tested for null. Both paths preserve the first
data register (load destination or store value), invoke `501410` and delete only
the current memory operation. They retain the shift producer, clear the owner's
scheduled bit through insertion/deletion and preserve final PCode count. There
is no full old flag/condition copy. Constructor defaults, metadata production,
phase eligibility and actual opcode survival remain inputs. The input numbers
also occur in `586200`'s mapping; no runtime predecessor relationship or new
positive observation is established by that numerical connection.

`586e60` registers singleton abstract `0x31 iSHLI` in all eight configurations;
registration does not prove survival to postallocation. Let `q = p[+0x42]`:
require opcode `0x0b iANDI`, dereferencing `q` without a null guard. The body
adds no current-opcode, global-mode, capability, coloring, condition or flag
gate. Call scalar helper `586e20` on raw `q +0x4c`; reject lengths 0 and 32.

The complete 24-instruction helper accepts every 32-bit input by value, with
only stack memory traffic and no calls. It returns length `n` for exactly
masks `2^n - 1`, `n = 1..32`; other inputs return zero. Thus zero input fails,
while `0xffffffff` returns 32 and is rejected by this caller. Accepted widths
are 1..31, not a Boolean result. No executable helper model was run.

Next require `q`'s destination absent from the fixed GPR bitmap at `63cc70`,
using signed 16-bit register indexing and masked native bit shifts. This is
the producer's output, not the current destination or a class-indexed query.
Valid bounds, bitmap backing and current state remain inputs. Only then query
`50b800(p,q,q +0x3c)` for no intervening DEF of the producer's first source.
The exclusive interval requires reachable earlier `q`; the helper has no null
fallback. No READ, alias or extra source/destination equality gate is added.
All zero-returns precede local construction and IR field writes.

Set `M = 32 - n`, then construct `n0` at `586ee7` before **current `p`**:
`0x31`, destination `q+0x32`, source `q+0x40`, count `M`. Transfer
`n0+0x42 = q[+0x42]`. After construction compute the wrapping 32-bit difference
`D = M - raw32(p+0x4c)` and classify it as signed. No local range check on the
old current count is supplied. Exactly one second constructor executes:

| Signed `D` | Second constructor / effect before current `p` |
|---|---|
|Positive|`586f3e`: `0x33 iSHRI`, old destination/source and count `D`.|
|Zero|`586f0f`: COPY old source into old destination.|
|Negative|First subtract `D`, with 32-bit wrapping, from the **existing new-node field** `n0+0x4c`; then COPY at `586f60`.|

All register arguments are sign-extended 16-bit fields. Every second node gets
`new+0x42 = p[+0x42]`, the literal old association, rather than an unconditional
pointer to `n0`. The negative arm reads and modifies the constructor-produced
field; substituting requested `M` for its prior contents requires an additional
initialization invariant. No full flag/condition/alias copy or `501410` call is
supplied. Delete only `p` at `586f1e`, return one and retain `q`.

All four constructor sites therefore mean one common insertion plus one
alternative insertion: final count **+1**, with owner scheduled bit 8 cleared.
No Block is created and no post-construction zero-return or rollback exists.
Descriptors identify abstract IR operations; source/shift-range/flag/condition
formation, constructor fields, definition/bitmap production and phase survival
remain inputs. No natural runtime positive, emitted encoding or C recipe is claimed.

`588300`'s complete body has 163 instructions and a two-slot table; the old
87-instruction partial inventory is not its boundary. It registers concrete
loads `0xab`/`0xac`/`0xad` and store `0xf1` in all eight configurations, after
earlier memory callbacks. Load formats are `=Rd,3`, store format is `Rd,3`,
all raw arity four. The literal format-code `3` parser remains outside this
contract; exact constructor arguments below do not imply an encoding recipe.

Require current mode `0x0c`, third-operand tag 2 and raw 32-bit zero payload,
in that order. Then dereference `q = p[+0x42]` without a null guard and accept
ADD `0x6d` or SUB `0xf3`. Require DEF `50b800(p,q,q+0x3c)` zero, then unsigned
16-bit `q.destination != q.first_source`, then READ `50b870(p,q,q+0x2e)` zero.
Both intervals exclude endpoints. DEF requires reachable earlier `q`; READ's
null-stop does not establish that invariant. There is no alias query, local
current-opcode whitelist or added `q.destination == p.base` test.

Compare unsigned 16-bit current first-data and base fields at `+0x32`/`+0x40`.
Equality bypasses the bitmap veto. Otherwise `q`'s destination must be absent
from the fixed GPR bitmap at `63cc70`, with signed 16-bit register indexing
and native masked shifts. Valid register/bitmap storage remains input. The
first-data field is a **store value** for `0xf1`, not always a destination;
there is no unconditional producer-output-dead requirement.

A two-slot table accepts only producer modes 1 and 2; other raw modes return
zero, without a diagnostic. The constructor arms are alternatives:

| Producer mode | Constructor and ordered local effects |
|---|---|
|1|Require signed 32-bit immediate in −255..255 inclusive **before** negating for SUB. At `5883fd`, pass current opcode/first-data, literal mode `0x0c`, producer first source, actual extra literal **0**, and the resulting offset. Write new `+0x42 = q[+0x42]`.|
|2|Require another DEF `50b800(p,q,q+0x4a)` zero. At `58844b`, pass current opcode/first-data, mode `0x0d` for ADD or `0x0e` for SUB, and producer first/second sources. Write new `+0x42 = q[+0x42]`, then `+0x50 = q[+0x50]`.|

Opcode/register constructor fields are sign-extended 16-bit values. The
register-arm mode is zero-extended; the immediate-arm mode is literal `0x0c`.
Offsets and copied pointer fields are raw 32-bit values. The immediate arm's
extra zero is retained without inventing its full parser meaning. No additional
producer source-tag, index-range or alignment test is added.

After either arm's association writes, `588461` calls the already contracted
`501410(p,new)`: propagate primary subset `0xc0`, secondary `0x02000000` and
first-operand effect `0x20`. If old primary bit `0x20` is clear, clear that
bit on the new node and copy old `+0x1c`; otherwise set the new bit and clear
the new payload. This is selected metadata transfer, not a full flags/condition
copy or alias query.
That helper was omitted by the old partial direct-callee inventory; its known
24-instruction contract is reused without treating the call as effect-free.

Then delete only current `p` at `588469`, retain `q` and return one. Exactly
one insertion and one deletion leave count unchanged and clear owner scheduled
bit 8. Every zero-return precedes local construction/IR writes. No Block
creation or local rollback exists. Constructor defaults, source/IR/mode,
metadata/alias/bitmap production, valid intervals and phase survival remain
inputs; no new runtime positive, emitted encoding or C recipe is established.

`58d660` registers ARM word/halfword/byte stores `0xee`/`0xf1`/`0xef` and
Thumb stores `0x20c`/`0x20d`/`0x20e`; all three Thumb opcodes are word-store
address forms. Chain priority includes earlier `58c2d0` for `0xee`/`0x20c`/`0x20d`
and capability-dependent `58bac0` for `0xf1`.

Current primary bit `0x20` requires nonnull alias payload `+0x1c`. For each
earlier candidate, owner mismatch, **PCode primary bit `0x8`**, or bit `0x20`
with null payload stops the scan. A positive same-opcode matcher result deletes
that candidate immediately, before its alias check. Otherwise `559ba0` is
called only when both payloads are nonnull; nonzero AL stops the scan. Missing
payload skips this query and does not establish source-level independence.
The matcher tests full EAX. No additional candidate-condition equality or
candidate-primary-`0x80` guard is present in this body.

Success deletes the earlier instruction and returns one: the count falls by
one, current store survives, and deletion clears the owner's **Block scheduled
bit `0x8`**. This differs from the PCode barrier tested while scanning. There is
no constructor or alias/operand-metadata transfer in this callback.

The alias-overlap contract and selected native ARM address comparisons are
reused from their existing proofs. The corrected v6 duplicate-load wrapper is
load-only; its rejection of a store does not supply a native store-matcher
answer. Selected same-opcode Thumb store cases are established below; other
Thumb/address forms remain outside that proof. Unmodeled forms must remain
unknown rather than advancing the scan as though the matcher returned false.
No new executable matcher model or runtime positive is claimed, and current
IR/alias production and phase eligibility remain inputs.

For Thumb mode, `58ce70` selects `58cbb0`. With both stores having opcode `0x20c`,
`0x20d` or `0x20e`, the shared prefix first requires zero from the DEF query on
the earlier store's base, then zero from crossed-memory query `58bdb0`. Their
valid list/operand/alias inputs remain required. Stored-value registers are
neither compared nor queried by that DEF check. After this prefix:

| Same opcode | Native address comparison |
|---|---|
|`0x20c`|Both third-operand tags 2: equal base-register fields and equal 32-bit immediate payloads. Both tags 4: equal raw two-dword reference payloads through `58cb70`, with no additional base-register equality check. Other tag combinations return zero.|
|`0x20d`|Equal base-register fields only; this branch does not compare third-operand tags or offsets.|
|`0x20e`|The actual default path clears EAX and returns zero after the shared prefix.|

All three descriptors have three operand slots, including the printed base-only
`0x20d` form. The tag-4 payload comparison uses fields at PCode `+0x4c`/`+0x50`;
these are distinct from alias metadata `+0x1c`. The crossing helper's alias
checks use crossed instruction/current store arguments and their own valid
alias domain; the outer scan's null-payload query skip does not remove those
requirements. For valid completed same-opcode Thumb `0x20e` queries, the matcher
therefore supplies no positive deletion match to `58d660`. This is a native
zero result, independent of the load-only wrapper's store rejection. The audit
closes these three native cases without extending that executable wrapper,
auditing other Thumb arms or establishing new store runtime positives.

`58e010`'s common checks use the current instruction's producer association,
without a local null guard, then `50b800` on the producer's source. The producer
must be reachable backward under the helper's valid-input contract. Here `r`
is the current destination and `s` is the earlier producer's source, rather
than the current source. After those checks:

| Path, in native priority order | Effect |
|---|---|
|`r == s`|Delete current instruction at `58e077`; no constructor.|
|Otherwise, either signed 16-bit field is in `8..15` inclusive|Construct `0x201` at `58e068`, then delete current instruction.|
|Both outside that range; feature word `63d4f2 & 0x08000000` nonzero|Construct `0x222` at `58e0b2`, then delete current instruction.|
|Both outside; feature bit clear; `50b920(current, producer)` returns zero|Construct `0x1df` at `58e0f1`, then delete current instruction.|
|That last query returns nonzero|Return zero without local construction/deletion.|

`50b920` tests for primary PCode flag `0x200` on the exclusive backward interval;
it is invoked only on the last feature-clear path. It is not a flag-read or
liveness query. All three constructor paths transfer the producer's own source
definition association and join the same deletion of the current instruction;
the earlier producer is retained. They clear the owner's scheduled bit through
insertion/deletion, while the equality path clears it through deletion alone.
There is no full flag/condition copy or `501410` metadata transfer in this body.
The three descriptors (`mov`, `cpy`, `mov`) have encoded size two and arity two;
that size does not establish a source-data width. The printed `h` register
format does not supply an extra range guard. Registration supplies opcode
`0x201`; local code adds no current-opcode, mode or coloring check. Constructor
defaults and upstream IR/phase survival remain inputs, without a new runtime
positive or encoding-correctness claim.

`58db80` registers concrete ORR `0xc0` in all eight configurations. Its
chain is `58dce0 → 58db80 → 589c90 → 589620 → 587910`; preceding callbacks,
deadness and opcode/phase survival remain inputs. The raw body does not validate
the current opcode set. Let `q = p[+0x42]`; it is dereferenced without a null
guard. Require equal opcodes and equal operand-mode bytes, with that mode 1.
Form raw 32-bit `merged = q.immediate | p.immediate` and call `58db10`.
Only its exact `0xffffffff` sentinel rejects; zero is accepted. Then ordered
DEF on `q +0x3c` and READ on `q +0x2e`, both over exclusive `(p,q)`, must return
full-EAX zero. DEF requires reachable earlier `q`; READ's null-stop behavior
does not establish reachability. No alias or extra equality/condition gate is added.

`58db10` is a scalar 32-bit helper with no nonstack memory traffic or calls,
established from its complete 45-instruction body. It tests sixteen candidate
positions starting with zero rotation, rotating the working word left by two
between positions and looking for an 8-bit value.
At the first byte fit, an inverse check must reconstruct the original word;
success returns `(rotation_index << 8) | byte`. Exhaustion or inverse mismatch
returns `0xffffffff`; input zero returns zero. Native x86 shift counts are
masked, including the zero-rotation case. The caller uses only the sentinel
test and retains raw `merged` as its payload; it does not insert the packed
helper result as the immediate. No executable model or whole-encoder proof is claimed.

The special branch requires `p.immediate == merged` and equal unsigned
16-bit first-source IDs at `p/q +0x40`. Only here test the current destination
in the fixed GPR bitmap at `63cc70`, using signed 16-bit register indexing and
native masked shifts. A live bit returns zero without local mutation; a clear
bit **deletes current `p` at `58dc31` and still returns zero**, with count −1
and producer `q` retained. Valid register bounds and bitmap state remain inputs.
The dispatcher advances the chain on zero without setting its changed flag;
this return is neither a mutation-free guarantee nor an automatic chain stop.

When the special predicate fails, construct one node before `p` at `58dc56`:
old opcode and destination, `q`'s first source, actual mode 1 and raw `merged`.
Opcode/register arguments are sign-extended from 16-bit fields; mode is
zero-extended. Transfer only new `+0x42 = q[+0x42]`. There is no explicit old
flag subset, full flag/condition/alias copy or `501410` call. If unsigned
16-bit `q.destination` equals `p.destination` or `q.first_source`, delete `q`
at `58dc84` **before** deleting `p` at `58dc75`; otherwise retain `q` and delete
only `p`. Return one. One insertion with one or two deletions gives net-zero
or −1 count, respectively, in the valid distinct-node domain. This optional
producer deletion has no destination-live test; that gate belongs only to the
special branch. Insert/delete clear affected owners' scheduled bit 8.

All other zero-exits precede local mutation. There is no Block creation or
local rollback. Actual IR/flag/condition formation, constructor metadata,
query/bitmap production and phase survival remain inputs; no source recipe,
emitted-encoding correctness or natural runtime positive is established.

`588930` registers `0x6f`/`0x70` (AND) and `0x7e`/`0x7f` (EOR) in all
eight configurations. The replacement is `0xf8` TEQ for EOR and `0xf9` TST
for AND. The raw body selects TST for any other opcode without validating
the registered set. Require current primary bit `0x800`, then the destination
live bit clear. This query uses the fixed GPR bitmap pointer at `63cc70`,
signed 16-bit destination and arithmetic word index; class-indexed lookup is
absent. Valid register bounds and current reverse-live state remain inputs.
Both zero-returns precede callback-local mutation.

The old descriptor `=Rd,Rn,s` has raw arity four; replacement `Rn,s`
has arity three. The result register is omitted. Each constructor uses the signed
16-bit old first-source register at `+0x40`, then literal mode 1 in the first
arm or the actual zero-extended mode in the other arms, then the payload below:

| Operand mode at current `+0x2b` | Constructor CALL | Remaining payload and association writes |
|---|---|---|
|1|`5889bf`|Raw 32-bit immediate at old `+0x4c`; new `+0x34 = old +0x42`.|
|2 or 11|`588a02`|Signed 16-bit register at old `+0x4e`; also new `+0x42 = old +0x50`.|
|3, 5, 7 or 9|`588a32`|Same register, then raw 32-bit field at old `+0x5a`; same two associations.|
|4, 6, 8 or 10|`588a64`|Same register, then signed 16-bit register at old `+0x5c`; same two associations plus new `+0x50 = old +0x5e`.|

The four constructors are alternatives: exactly one executes for a supported
mode. New `+0x34` is the first **input** definition link, copied from old
`+0x42`; it is not destination metadata. Association writes precede flag
writes. Only mode 1 ORs `old.primary & 0x188e0` into new primary and zero into
secondary; its old secondary load does not copy that value. Every supported
arm then ORs primary `0x800`, deletes only current `p` at `588a99`, and
returns one. Insert/delete clear owner scheduled bit 8 with net-zero count.
There is no DEF/READ interval query, `501410`, full flag/condition/alias copy
or producer deletion in this callback.

The switch zero-extends the mode byte, subtracts one and uses an unsigned
range check for eleven slots. Mode 0 or 12..255 reaches diagnostic `44d0a0`
after the primary/live guards. Opcode registration alone does not establish
valid operand modes. The diagnostic's full behavior is outside this contract;
**if it returns**, control deletes current `p` without a constructor and
returns one, giving the ordinary deletion count effect of −1. No abort,
false-return or effect-free diagnostic assumption is made. Constructor
defaults, mode/IR formation, bitmap production and phase survival remain
external; no runtime positive, emitted-encoding proof or source recipe is claimed.

`588b40` registers only `0x51` in the retained ARM configurations. Paired
descriptor formats expand into raw operand slots:

| Opcode | Raw operand roles |
|---|---|
|`0x51 lMUL`|Two destination slots and four input slots; arity six.|
|`0x4c lEXTW`, `0x4d lEXTWU`|Two destination slots and one scalar input; arity three each.|
|`0x66 lMUL32`|Two destination slots and two scalar inputs; arity four.|

The two definitions of each original input pair must point to the same
producer, `A` or `B`. The producers must share the accepted extension opcode;
they need not be distinct pointers. Each queried producer is dereferenced
without a null guard. Two ordered `50b800` queries test their scalar source
slots, under the helper's valid backward-reachability contract.

Let `d0`/`d1` be the current destinations and `x`/`y` the scalar sources of
`A`/`B`. Keep source order unless `x` equals either destination. In that case,
reject if `x == y`; otherwise swap the two source slots. There is no further
test of the newly first source against both outputs after swapping. This is
the literal local overlap rule, not a complete machine-register legality proof.

The successful sequence is construct, OR `old.primary & 0x188e0` into new
primary, OR zero into the secondary word, transfer the selected input definitions, delete current
instruction, then set/clear new secondary bit `0x02000000` from original
`A`'s opcode (`0x4c` sets, `0x4d` clears). The zero OR comes from a sign-mask of
the masked old primary value; the old secondary-word load does not copy its value.
Definition transfers target new `+0x50`/`+0x5e`, not `+0x42`, which belongs to
the second output slot in this layout. Producers are retained, and insertion
plus deletion clears the owner scheduled bit with net-zero final count.
There is no full old flag/condition copy or `501410` metadata call. Constructor
defaults, paired-IR production and phase eligibility remain inputs; no new
runtime positive, source recipe or emitted-encoding claim is made.

`588fe0` registers singleton `0x46` in all four retained ARM configurations;
the body adds no local mode or current-opcode check. `lADD` has six raw slots:
two destinations `d0`/`d1` and two input pairs. A pair supplies a candidate only
when both its definition pointers agree. Try the first pair, then the second;
null or non-`0x66 lMUL32` candidates are skipped. Rejections retry the next
candidate before any local IR mutation.

For selected `q`, the addend pair `U`/`V` is chosen by whether `q` equals the
definition pointer at current `+0x50`: equality selects current slots 4/5,
otherwise slots 2/3. This is an actual pointer test, not candidate ordinal.
Initialize source slots `S`/`T` from `q`'s two scalar inputs. The six queries,
all requiring zero, are DEF on each scalar input, then DEF/READ on output 0,
then DEF/READ on output 1. The DEF helper requires backward reachability; the
READ helper's null-stop behavior does not establish that invariant by itself.

Both producer-output live bits must then be clear. Each bitmap pointer is read
from `63cc70 + 12 * class`, using that slot's signed 8-bit class and signed
16-bit register field. Valid class/table/register bounds and current bitmap
state remain inputs; these are not unconditional fixed-GPR queries. The last
overlap test keeps `S`/`T` unless the first source equals either current output;
then equal source IDs reject, otherwise swap. No post-swap output recheck is
added. Only after every test passes do all three constructors execute:

| Constructor CALL | New operation |
|---|---|
|`589165`|COPY `U` into `d0`.|
|`5891a1`|COPY `V` into `d1`.|
|`5891eb`|`0x67 lMLA`, with read/write accumulator pair `d0`/`d1` and scalar sources `S`/`T`.|

The two COPY nodes initialize the accumulator; `0x67`'s `+H` descriptor is not
a definition-only pair. All three nodes are constructed even when a COPY's
register IDs are equal. After each constructor, OR `old.primary & 0x188e0` into
its primary word and zero into its secondary word; the old secondary loads
do not copy their values. COPY definition links come from `U`/`V`; the `lMLA`
input links come from `S`/`T`. Set/clear the `lMLA` secondary bit `0x02000000`
from `q`'s corresponding bit **before** deleting current `p` at `58923a`.

The multiply producer is retained. Ordinary success returns one with count
increased by two; all zero-returns precede local construction or field writes.
Insertion/deletion clear the owner's scheduled bit. There is no full old
flag/condition copy or `501410` transfer. Constructor defaults, paired-IR and
bitmap production, metadata and phase eligibility remain inputs; no new model,
runtime positive, emitted encoding or source-level recipe is claimed.

`58ca10` registers only opcode `0x6d` as the first chain link when C08 is
set: configurations 1, 3, 5 and 7, with either Thumb or C20 value. It is absent
from configurations 0, 2, 4 and 6. Retained ARM946 settings have C08 clear;
this predicate audit does not establish an opportunity on that default target.
The body itself adds no capability, global-mode or current-opcode check.

Require current operand-mode byte `+0x2b == 2`, then `q = p[+0x50]` with
opcode `0x231`, and `r = q[+0x5e]` with opcode `0x23b`. Both producer pointers
are dereferenced without a null guard. Two ordered `50b800` DEF queries must
return full-EAX zero: first for operand `q +0x3c`, then for `r +0x4a`.
**Both queries use `(q,r)` as their exclusive interval**, not an interval
ending at current `p`. Reachable `r`, valid operand records and list/ownership
invariants remain inputs. There is no READ/alias query, owner-equality test or
added register-equality predicate; survival through the later `p` is not proved
by those queries. All local zero-returns precede IR mutation.

The descriptors identify `0x231` SMLABB, `0x23b` SMULBB, `0x112` PKHBT and
`0x131` SMLAD. The `=Rn` first slot is a destination; trailing `Rd` on SMLABB
and SMLAD is an accumulator **input**. All three constructors execute in order,
with every register argument sign-extended from its 16-bit field:

| CALL / new node / insertion anchor | Constructor register and mode arguments | Immediate local association writes |
|---|---|---|
|`58caab` / `n0` / before `r`|`0x112`: destination `r+0x32`, base `q+0x40`, mode 3, register `r+0x40`, raw constant 16.|`n0+0x42 = r+0x42`; `n0+0x50 = r+0x50`.|
|`58cade` / `n1` / before `q`|`0x112`: destination `q+0x32`, base `q+0x4e`, mode 3, register `r+0x4e`, raw constant 16.|`n1+0x42 = q+0x42`; `n1+0x50 = q+0x50`.|
|`58cb12` / `n2` / before `p`|`0x131`: destination `p+0x32`, source registers `n0+0x32` and `n1+0x32`, accumulator `p+0x40`.|`n2+0x42 = n0+0x34`; `n2+0x50 = n1+0x34`; `n2+0x5e = p+0x42`.|

The association assignments read the values stored at those fields. In
particular, the last constructor's links come from new-node `+0x34` fields,
not unconditional `n0`/`n1` pointer assignments. The earlier raw field copies
are not a proof that each link identifies the constructor's register source;
constructor initialization and association correctness remain external.

After the last association writes, only `n2` receives
`oldp.primary & 0x188e0` ORed into primary and zero ORed into secondary. The
old secondary load does not copy its value. Then delete current `p`, producer
`q`, producer `r` at the three CALLs above and return one. In the ordinary valid
registered domain these are distinct old nodes: all three insertions precede
all three deletions, final count is unchanged and affected owners' scheduled
bit 8 clears. There is no producer retention, Block creation, local rollback,
full flag/condition copy or `501410` transfer. Mode/IR and definition
production, constructor metadata, capability/phase eligibility and actual
runtime survival remain inputs. No new runtime positive, encoding proof,
source recipe or full source-to-reschedule prediction is claimed.

`589630` is registered for `0x1fc`, a two-byte Thumb LSL form with descriptor
`=rd,rm,i5`, arity three. Its chain is `589630 → 589530` in all eight
configurations; this does not establish an ARM opcode or postallocation firing.
Let `q = p[+0x42]`, then `r = q[+0x42]`. Both are dereferenced without null
guards. Require `q` opcode `0x1d2` (Thumb ASR) or `0x1fe` (Thumb LSR), then
`r` opcode `0x1fc`. The raw body adds no current-opcode, global-mode,
capability, coloring or source-register-correspondence check.

Let raw 32-bit `C = p[+0x4c]`, `B = q[+0x4c]`. In order require:

1. `signed32(C) < signed32(B)`.
2. `signed32(wrap32(B + C)) < 32`.
3. Raw `r[+0x4c] == B`.
4. Producer `q` primary bit `0x800` clear.

No local nonnegative or individual shift-range guard is supplied; these native
widths do not justify unrestricted source-language shift arithmetic. Then
require DEF `50b800(p,q,q+0x3c)` zero, followed by READ `50b870(p,q,q+0x2e)`
zero. Both exclusive intervals end at **`q`, not `r`**. DEF needs reachable
earlier `q`; READ's null-stop does not establish it. Correct associations,
backed operands and predecessor-list/ownership invariants remain inputs.

Equality of unsigned 16-bit `q.destination` and `p.destination` bypasses the
bitmap veto. Otherwise require `q`'s output absent from the fixed GPR bitmap
at `63cc70`, with signed 16-bit indexing and masked native shifts. Valid bounds
and current bitmap state remain inputs. No unconditional output-dead, alias
or additional register-equality test is invented.

Success performs four writes to **existing current `p`**, in order:

1. Copy the 16-bit opcode from `q +0x28` to `p +0x28`.
2. Copy the 16-bit source register from `q +0x40` to `p +0x40`.
3. Copy the 32-bit upstream association `q +0x42` to `p +0x42`, not pointer `q`.
4. Write `wrap32(B - C)` to current immediate `p +0x4c`.

Then `589725` deletes **earlier `q`** and returns one. Current `p` and producer
`r` remain, with count reduced by one; no constructor or Block creation occurs.
There is no local flags/condition, operand tag/class/effect or alias copy from
`q`. Deletion invalidates `q`'s owner scheduled bit 8; the direct current writes
add no separate owner invalidator. Same-owner validity is a predecessor-list
input, not a local owner-equality guard. Every zero-return precedes these writes.

On success, the dispatcher reloads retained `p`'s changed opcode. The accepted
new opcode chains start `589910 → 58d3b0 → 589530`; old LSL's tail is not assumed
to be next. This is registry/dispatch behavior, not a new observed firing chain.
Actual Thumb opcode/count/flag/condition/effect formation, earlier-`r` lineage,
query/bitmap state and phase survival remain external. No emitted-encoding proof,
source shift recipe, natural runtime positive or full source predictor is claimed.

`589910` handles two-byte Thumb ASR `0x1d2` and LSR `0x1fe`, both
`=rd,rm,i5`, arity three. Their chain is `589910 → 58d3b0 → 589530` in all
eight configurations; default-ARM opportunity or postallocation firing is not
established by that registration. Its raw body does not check current opcode,
global mode, capability, coloring, condition or operand mode.

Dereference `q = p[+0x42]` without a null guard and require LSL `0x1fc`.
Require full raw 32-bit `q[+0x4c] == p[+0x4c]`; call this common count `B`.
Only then dereference `r = q[+0x42]`, also without a null guard, and require
ASR `0x1d2` or LSR `0x1fe`. With raw `A = r[+0x4c]`, require in order
`signed32(A) < signed32(B)`, `signed32(wrap32(A+B)) < 32`, then `r` primary
bit `0x800` clear. There is no additional individual count-range or
source-register-correspondence guard.

Require DEF `50b800(q,r,r+0x3c)` zero, then READ `50b870(q,r,r+0x2e)` zero.
Both queries use the exclusive **`(q,r)`** interval, walking backward from
`q.prev` to `r`. Reachable earlier `r`, valid records and predecessor-list ownership remain
inputs. The READ helper's null-stop does not establish endpoint reachability.
Next compare unsigned 16-bit destination IDs in this exact order:

| Test | Remaining tests |
|---|---|
|`r.destination == q.destination`|Success; bypass both the extra READ and bitmap veto.|
|Otherwise|Require READ `50b870(p,q,r+0x2e)` zero, an exclusive `(p,q)` query still targeting `r`'s output.|
|After that READ, `r.destination == p.destination`|Success; bypass only the bitmap veto.|
|Otherwise|Require `r`'s output absent from the fixed GPR bitmap at `63cc70`.|

Bitmap indexing uses signed 16-bit register values and native masked shifts;
valid namespace/storage/state remain inputs. There is no unconditional
output-dead requirement, alias query or additional `(p,q)` DEF query. Even
where accessed, zero READ alone does not prove `q` was reached from `p`.

Success writes **earlier `q`**, in order: its 16-bit source at `+0x40` from
`r+0x40`, 32-bit association at `+0x42` from `r+0x42` (not pointer `r`), then
32-bit immediate at `+0x4c` as `wrap32(B-A)`. It does not change `q`'s opcode.
Only then delete **inner `r`** at `589a57` and return one. Current `p` and
`q` remain, with count −1; no constructor or Block creation occurs. All zero
returns precede these writes.

The three writes add no separate modified-`q` owner or current-`p` owner
invalidation; deletion clears `r`'s owner scheduled bit 8. The valid `q/r`
predecessor-owner relation remains an input, not a local equality guard.
No local primary/secondary/condition, operand tag/class/effects, alias or full
metadata copy is supplied. Current `p`'s payload and opcode are unchanged;
return-one dispatch reloads that same opcode's chain. Source/IR/count legality,
associations, metadata/bitmap state and phase survival remain external. Native
wrapping tests are not a C-shift recipe, encoding proof, natural runtime
positive or complete source-to-reschedule predictor.

`589530` is the shared Thumb shift tail: `0x1fc` uses
`589630 → 589530`; `0x1fe`/`0x1d2` use `589910 → 58d3b0 → 589530` in all
eight configurations. The two-byte `=rd,rm,i5` descriptors and registration do
not establish a default-ARM or postallocation opportunity. The middle
`58d3b0` recursive-classifier predicate remains external, so these local
contracts do not complete a source-to-shift-chain predictor.

The 17-instruction wrapper loads `q = p[+0x42]`, dereferences it without a null
guard and requires the same unsigned 16-bit opcode as current `p`. It calls
103-instruction helper `589430` as **`H(q,p,0)`**, then forwards EAX unchanged;
there is no additional current-opcode whitelist or return normalization.
The third argument selects indexed operand fields. This Thumb contract binds
the actual zero selector; the ARM caller bindings are covered below.
An empty call-graph frontier did not establish this helper's semantics or purity.

For this caller, let `S = wrap32(q[+0x4c] + p[+0x4c])`. Require signed `S < 32`,
then producer primary bit `0x800` clear. No local individual count-range,
nonnegative or overflow guard is supplied. Require DEF
`50b800(p,q,q+0x3c)` zero, then READ **`50b870(p,q,p+0x3c)`** zero.
The READ target is the **current source operand**; it is not replaced by a
literal producer-output tuple, even if valid lineage relates their register IDs.
Both intervals exclude endpoints. DEF requires reachable earlier `q`; READ's
null-stop does not establish that invariant. Valid backed operands and producer
correspondence remain inputs; no producer-output equality check is added.

Compare current unsigned 16-bit destination/source IDs at `+0x32`/`+0x40`.
Equality bypasses the bitmap veto. Otherwise require the **current source** bit
clear in the fixed GPR bitmap at `63cc70`, using signed 16-bit register indexing
and native masked shifts. Valid bounds/storage/state remain external. No class
lookup, alias query, global-mode, capability, coloring or condition gate is added.

Success writes current `p` in this exact order:

1. 32-bit count `+0x4c = S`.
2. 16-bit source `+0x40 = q[+0x40]`.
3. 32-bit association `+0x42 = q[+0x42]`, not pointer `q`.

Then helper CALL `589518` deletes earlier `q` and returns one. Current `p`
remains with unchanged opcode; count decreases by one, with no constructor or
Block creation. There is no flags/condition/tag/class/effects/alias or full
metadata copy. The direct writes add no separate current-owner invalidator;
deletion clears `q`'s owner scheduled bit 8 under valid predecessor ownership,
which is an input rather than a local owner-equality guard. Every zero-return
precedes the writes. Return-one dispatch reloads the same current opcode.

Complete helper/wrapper bodies establish these effects; the helper has writes
and deletion despite having only known query/delete callees. Indexed backing,
source/IR/count legality, flags/effects/condition suitability, bitmap production
and phase survival remain inputs. No encoding proof, C-shift recipe, natural
runtime positive, never-fired conclusion or full source predictor is claimed.

The ARM wrappers `589610` and `589620` call unregistered helper `589560`
as `F(p,0)` and `F(p,1)` respectively, forwarding its full EAX return. Their
complete new scope is two six-instruction wrappers and a 71-instruction helper;
the existing 103-instruction `589430` contract supplies the shared effects.

In all eight configurations, `589610` is registered for `0x79`, `0x7a`, `0xb2`,
`0xbd`, `0xf8`, and `0xf9`; `589620` is registered for `0x6d`, `0x6b`, `0x6f`,
`0x72`, `0x7e`, `0xc0`, `0xc2`, `0xc4`, `0xc6`, and `0xf3`. These are
four-byte ARM descriptors. The first field at `p+0x32` is a source for
CMN/CMP/TEQ/TST and a destination for MOV/MVN and the `589620` forms. Carry
READ metadata on ADC/RSC/SBC does not establish complete flag correctness.
Registration is also present in Thumb configurations; it is not an ARM-only
registration gate. Chain membership establishes neither phase survival nor firing.
The exact callback chains are:

| Current opcode(s) | Chain |
|---|---|
|`0x79`, `0x7a`, `0xbd`, `0xf8`, `0xf9`|`589c80 → 589610 → 587520`|
|`0xb2`|`589c80 → 589610 → 58d270 → 587520`|
|`0x6b`, `0x72`, `0xc2`, `0xc4`, `0xc6`|`589c90 → 589620 → 587910`|
|`0x6f`|`58d500 → 589c90 → 589620 → 588930 → 587910`|
|`0x7e`|`589c90 → 589620 → 588930 → 587910`|
|`0xc0`|`58dce0 → 58db80 → 589c90 → 589620 → 587910`|
|`0xf3`|`58dce0 → 589c90 → 589620 → 587910`|
|`0x6d`, base configuration|`58dce0 → 589c90 → 589620 → 587910 → 5893c0`|

For `0x6d`, C08 prepends `58ca10 → 58a920`; C20 inserts `5893f0` immediately
before `5893c0`. Both changes apply when both configuration bits are set.
The Thumb configuration bit changes none of these sixteen chains. On a
nonzero return the dispatcher restarts current `p` at its opcode's chain head,
including preceding callbacks; unchanged opcode does not mean next-callback
continuation. Earlier callback and recursive-classifier effects remain inputs.

Helper `F(p,i)` accepts only operand modes `3`, `5`, or `7` at `p+0x2b`.
Its unsigned five-slot dispatch rejects modes `4` and `6` and values outside
that range. Load `q` from the selected current association, dereferencing it
without a null guard. Require producer opcode `0xb2`, equal producer/current
operand modes, and condition byte `0x0e` on both instructions. Then reject only
when all three tests in the appropriate row hold:

| Wrapper / selector | Signed argument count `p+0x2c` | Selected operand tag | Equal unsigned 16-bit register fields |
|---|---|---|---|
|`589610`, `i=0`|Greater than 1|`U8[p+0x3c] == 0`|`U16[p+0x40] == U16[p+0x32]`|
|`589620`, `i=1`|Greater than 2|`U8[p+0x4a] == 0`|`U16[p+0x4e] == U16[p+0x40]`|

The helper otherwise calls `H(q,p,i)` and forwards EAX. It has no direct
non-stack writes, constructors, PCode flag updates, or additional list mutation
around H.
For the actual selectors, the reused H contract binds these concrete fields;
all offsets are hexadecimal and every sum wraps to 32 bits:

| Field or query | `589610`, `i=0` | `589620`, `i=1` |
|---|---|---|
|Producer `q`|`U32[p+0x42]`|`U32[p+0x50]`|
|Count sum `S`|`U32[q+0x4c] + U32[p+0x4c]`|`U32[q+0x4c] + U32[p+0x5a]`|
|DEF query, must return zero|`50b800(p,q,q+0x3c)`|`50b800(p,q,q+0x3c)`|
|READ query, must return zero|`50b870(p,q,p+0x3c)`|`50b870(p,q,p+0x4a)`|
|Current source for bitmap indexing|`I16[p+0x40]`|`I16[p+0x4e]`|
|Equality bypassing bitmap veto|`U16[p+0x32] == U16[p+0x40]`|`U16[p+0x32] == U16[p+0x4e]`|
|First store, count|`U32[p+0x4c] = S`|`U32[p+0x5a] = S`|
|Second store, source|`U16[p+0x40] = U16[q+0x40]`|`U16[p+0x4e] = U16[q+0x40]`|
|Third store, association|`U32[p+0x42] = U32[q+0x42]`|`U32[p+0x50] = U32[q+0x42]`|

Require signed `S < 32` and producer primary `0x800` clear before the queries.
The bitmap veto uses fixed GPR bitmap `63cc70` and the current source above;
valid signed indexing and backed operand/query storage remain inputs. The
producer fields do not move with the selector. The READ target remains the
current source record, with no added producer-output equality guard.

On success, perform the three stores in the listed order, then delete `q` at
shared CALL `589518` and return one. A useful reschedule cause name is
**combine shifted operand and delete producer**, distinguished by selector
zero/one (current source at `+0x40`/`+0x4e`). No PCode is constructed, inserted, moved, or replaced.
Current `p` and its opcode remain; linked count decreases by one. Only the
deleted producer's actual owner has scheduled bit `0x8` cleared. Same-owner
predecessor validity is an input, rather than an added owner-equality test.
There is no independent current-owner invalidator, full metadata copy, or
`501410` call. Every zero return precedes the local IR writes.

This is a static input-bound contract. Source/IR association and operand
production, count legality, carry/condition suitability, bitmap state, preceding
callback effects and recursive classifier predicates remain external. Exact
configuration chains retain their differences, including the C08/C20 variants;
there is no new runtime positive, encoding proof, C recipe, or full-chain
source-to-reschedule predictor.

Registration also invokes preprocessing `5871f0`, outside callback dispatch.
For a block with flags mask `0x113` clear, a copy followed by an accepted
in-place operation can move that operation later: delete `5871ad`, then
insert-after `5871b7`. It scans at most 17 following instructions for a read
of the copy destination, rejecting source-register interference and the exact
branch/flag barriers. This uses actual register identities and leaves the
copy itself in place. The scheduled bit is outside that block exclusion mask,
so this preprocessing can invalidate a previously scheduled block.

Decoding 26 bounded native jump tables, with 362 indexed slots and verified
guard paths, closes the local CFGs of all 60 registered callbacks. The retained
call graph now proves helper paths for 58 callbacks. It also exposes additional
delete sites `5868f8`/`5868ff`, `586c68`/`586c6f`, `58822c` and `588469`; their
firing predicates remain unmodeled here. The other two callbacks have no known
helper path in their closed retained call graphs. For `58aa90`, that is a
negative about helper calls, not a proof excluding direct aliased writes.
Fifty callbacks still have external-callee frontiers, and local CFG closure
does not establish semantic firing or post-allocation opcode reachability.

## Four additional census callers

These native predicates classify the four call sites left unnamed in the
reported 80-draft census. Their observation counts are supplied by that census;
the predicate audit independently checks original native ownership and guards:

| CALL / exact owner | Trigger and effect | Phase / required state |
|---|---|---|
|4fcca3 / 4fcc40|Recognized frame-relative memory instruction has a signed effective offset above its encoding threshold. Construct a frame/address pseudo before it, then emit the adjusted memory instruction and delete the original.|After initial scheduling before allocation through `4fce80(0)`, and during spill cleanup through `4fce80(1)`. Retry prediction needs the resulting frame/spill state.|
|508ce3 / 508cb0|Every entry moves the existing instruction: delete at `508cd6`, then insert before the motion destination's current tail. Live callers require loop-motion candidate acceptance, or conversion-hoist cache miss.|Audited post-initial route is preallocation loop motion from a changed relative-address pass. Current loop/alias/dataflow state required.|
|58daf3 / 58d730|A backward same-block search finds a matching store with equal condition and no intervening definition of its value. Thumb selector is zero and capability `0x08000000` is clear. Replace the registered load with copy `0x7b`; delete original at `58d9c3`.|Current address identity, register effects and alias exclusion; no local coloring gate. Late identities reflect the surviving allocated IR.|
|586c19 / 586920|Zero-offset memory instruction has destination different from base and a reaching add/sub `0x6d`/`0xf3` with matching base. No intervening read of the producer destination. Fold its permitted small immediate or shifted index into the memory address; delete producer at `586c68` and original at `586c6f`.|Current producer/operand lineage and register dependency state; no local coloring/Thumb/capability gate.|

For `4fcca3`, word/byte ARM frame offsets use threshold `0xfff`, while the
corresponding Thumb case uses `0x3ff`; halfword/signed forms use `0xff`.
Other Thumb families use `0x7f` or `0x3ff`, with their own split masks. The
predicate compares the signed offset, not its absolute value. It includes
Object placement and argument-frame bias. One branch allocates a virtual
temporary, while another reuses a selected register; the site alone does not
imply a new temporary. Spill cleanup suppresses nested CSE/loop motion through
its argument, while still performing this relative expansion.

`508cb0` performs its move before validating its associated record. Its
apparent incoming CALL `509c1f` is infeasible in this binary because target
helper `585e40` always returns zero. The live candidate route checks loop
availability, flags, alias/use/definition records and target acceptance; the
conversion route additionally needs a compatible load alias and hoist-cache
miss. Syntactic C loop invariance alone is insufficient.

For `58daf3`, registered loads are `0xa5`, `0x1ed`, `0x1ee`, `0x1ef`, paired
with stores `0xee`, `0x20c`, `0x20d`, `0x20e`. Backward search stops at the
native barrier or block boundary. Matching includes the addressing subtype,
base/index/shift or symbol fields, and exclusion of intervening writes through
the actual alias predicate. The earlier store remains. Broad cached function
labels do not establish ownership: this is `58d730`, while `586c19` belongs
to `586920`.

`586c19` handles producer subtypes 1, 3, 5, 7 and 9. Subtype 1 requires an
unsigned immediate at most `0xff`; register forms require the additional
no-definition test for the index and their opcode compatibility exclusions.
Subtype 2 instead constructs at `586bf5`, and subtype `0xb` at `586bca`.
Both the replacement and exact deletion order consume current IR; a source
address expression alone does not predict which form survives to this pass.

## Additional mode-sensitive callback contracts

Three further callback contracts are established statically. Their registrations
are unconditional, while their usual opcode families are Thumb. Registration
alone does not prove that these inputs survive an ARM initial schedule:

| Callback / mutation sites | Exact local trigger | Allocation boundary |
|---|---|---|
|589290: construct `589376`, delete `58939e` / `5893a5`|Coloring inactive; increment-by-four `0x1ca`/`0x1cb` with the required same-register form; nearest preceding `0x20c` store has matching base and zero offset; no intervening read/definition of the tested increment operand. Replace store/increment with `0x20b` and a one-register mask.|Actual physical register equality and dependency interval.|
|58de60: construct `58deb7`, `58def1`, `58df05`, `58df3f`, `58df53`, `58dfa4`, `58dfc4`; delete `58dec0`, `58df14`, `58df62`, `58dfd3`|Coloring inactive and no conditional use before the next flag definition. First matching recipe: byte constant; complemented byte plus complement; negated byte plus negate; or permitted byte decomposition plus left shift `0x1fc`.|Arithmetic/list predicate on actual `0x1e7` input; no local physical equality or liveness-bitmap test.|
|587370: delete `587498`|`0x1d4` branch follows compare `0x1dc` to zero with invertible condition and an eligible reaching flag producer; exclusive intervals contain no forbidden flag definitions/uses; block flag `0x40` clear. Mark producer `0x800`, delete compare and invert branch.|Producer lineage and current IR. Coloring active adds restrictions; there is no blanket coloring-inactive gate.|

The fourth constant recipe in `58de60` also requires the distinct edge-byte
guard: either low byte or high byte is zero. Rotated-immediate eligibility
alone is insufficient. The first three recipes use signed 32-bit comparisons
against `0..255`; the fourth uses rotation/bitmask guards, in native priority
order. For `587370`, the producer must define flags, lack flag `0x8`,
and avoid opcodes `0x1e6`/`0x1ea`; active coloring additionally excludes `0x1df`
and intervening PCode flags `0x6`. Unlike `587250`, this fold
does not increment the producer opcode. No fresh positive runtime observations
are claimed for these three callbacks.

## Mutations after final scheduling

The following concrete invocations occur after the final scheduler on the
canonical immediate and deferred emission routes. Their helper calls can
invalidate bits, but cannot cause an earlier schedule:

| Owner / CALL sites | Source/IR or layout condition |
|---|---|
|514b90: append `514c18`|Emit each pending literal-pool entry as a four-byte data PCode in a fresh block flagged `0x100`; append preserves its already-clear scheduled bit.|
|515130: construct `515208` Thumb / `515253` ARM; delete `51531e`|For every recorded literal-use reference, construct its PC-relative pool load after displacement/alignment checks, then delete the old pseudo. Reference-chain membership is the input.|
|5153e0: append `515426`|Special `0x1000` block at a non-word offset has a previous emission-list block; append a two-byte NOP to that previous block.|
|5153e0: delete `5154a1` / construct `5154bf`|After higher-priority special/alignment arms are excluded, a nonempty pool block has a removable leading NOP at a word offset, or needs a NOP at a non-word offset.|
|515500: construct `515624`, delete `51562d`|Ordinary Thumb block's tail opcode `0x1d5`, label operand kind 6, has displacement outside `[-0x800,0x7fe]`; expand to a long branch.|
|515500: construct-after `5156a7`|Tail opcode `0x1d4` remains outside `[-0x100,0xfe]` after native relay selection; insert a skip branch, invert/retarget and split the block.|
|517010: constructs `517079`, `5170b4`, `5170dc`, `5170f0`, `517134`, `51718e`, `5171ca`, `5171ec`; delete `51719f`|Expand actual call pseudos `0x76`, `0x77`, `0x1d9`, `0x1da` immediately before encoding, selecting direct, register-transfer or interworking forms from opcode/mode/register inputs.|

The pool-use displacement is measured from the aligned old instruction offset
plus PC bias four in Thumb or eight in ARM. Normal word-aligned ranges are
`-0x1000 < D < 0x1000` in ARM and `0 <= D < 0x3fc` in Thumb. Invalid input
enters diagnostic paths, rather than a modeled clean rejection. Thumb alignment
uses ordered special-block, explicit-alignment and pool-head cases; the order
determines which mutation can occur. General long-branch/layout iteration and
full constructor metadata remain separate contracts.

For nonzero-interworking Thumb indirect calls, `517010`'s normal reconstructed
contract requires target register zero through seven. The native out-of-range
switch edge lacks a defined replacement pointer on that path; it is outside
the supported input contract. The cold two-transfer expansion remains part
of the same function. The entry CFG proof includes these out-of-line blocks,
all eight switch targets and all 19 listed helper/constructor sites.

## Block flag writers and bounded indirect targets

A separate type/provenance audit identifies twelve additional literal writes
to actual Block flags. Every one preserves scheduled bit `0x8`:

| Native site(s) | Operation and phase |
|---|---|
|47196e / 471a27|Set entry `0x1` / exit `0x2` during setup, before initial scheduling.|
|472804|Clear alignment `0x400` on the proved post-final emission route.|
|4f876c|Set unlink `0x20`; generic utility inherits caller phase.|
|4f8a37 / 4f8a5c / 4f8a9e|Clear/set reachability `0x4` while walking actual Block chains/edges.|
|51487a|Set saved entry `0x1000` during delayed emission after its final schedule.|
|514bbf|Set fresh literal-pool block `0x100`, after final scheduling.|
|5262c8 / 526364|Set inline-assembly `0x480` / `0x80` during initial lowering.|
|598f6b|Set switch-table block `0x10` during initial lowering.|

Preserving `0x8` does not make other bits irrelevant: entry, exit, switch
and literal-pool bits are in the scheduler exclusion mask. Other flags affect
peephole eligibility. Block flags and PCode condition/flag fields must retain
their actual types even when their offsets coincide.

Four Block allocators zero the complete fresh allocation, so a new block
starts unscheduled without a literal flag-word store. This initializes a new
object rather than clearing a previously scheduled block. Late suffix transfer
`514ca0` can move lists and counts directly into a fresh block while preserving
the old block's flags; no delete/insert helper owns that whole-list operation.
Its proved routes are after final scheduling.

The current scheduler descriptor also supplies bounded immediate targets for
nine indirect CALL sites; its five nonnull callbacks and two guarded null
fields do not target the list/scheduler helper entries. Two guarded switches
and the registered peephole dispatch have separate finite target proofs.
Alternate bindings, aliased/wider stores and other computed calls remain
unresolved. The residual raw-writer and indirect-call inventories are candidate
sets, rather than proven live Block mutations or post-first-schedule paths.

## Distinguishing the two copy-deletion stages

Graph coalescing deletes equal representatives at `50aff3`, or accepted unions
at `50afdd`. Color rewriting deletes at `513ba6` only after successful coloring
maps a surviving copy's operands to the same physical register. A copy must
survive the final successful graph-build iteration; rejection in an earlier
generic-mode scan does not suffice.

For target-mode scalar unpaired ARM copies with valid physical endpoints,
an ordinary interference edge prevents equal colors. Without an edge, the
copy normally coalesces unless its higher representative is in blocked set
`617494`. That constraint also creates conflicts with caller-list registers.
A shared legal non-caller color can still remain. A consistent graph witness
has blocked virtual register 16 copying r4; both can receive color 4, leaving
`513ba6` an identity copy to delete. That particular witness is a graph example;
the source-compiled ARM mechanism below separately demonstrates the path.

One blocked-set producer consumes register-backed Objects in a gated current
statement context. An ordinary call, assignment, inline assembly or `setjmp`
alone is not proved sufficient to create it. A separate C99 VLA control reaches
that context and populates the blocked set, but the initial pointer-alias
controls without a CSE-region join lose the alias copy before coalescer entry. This establishes the
source gateway, not an ARM identity-deletion recipe.

A fixed neutral C fixture does demonstrate the distinction in Thumb mode.
Its four arguments are an unsigned seed, an unused unsigned value, a volatile
input pointer and a volatile output pointer. Eight explicitly unrolled scopes
each load one input word and perform eight stores, adding that word to eight
further volatile input loads; the function returns the saved seed. It requires 72
readable input words and 64 writable output words. A loop spelling is not the
tested fixture. Standard sp1p5 `-O4,p` flags plus `-thumb` retain the incoming
input-pointer copy through the final coalescer scan, then delete it at `513ba6`.

The final scan has distinct representatives r2 and v17, no interference edge
between them, and twelve neighbors of v17 whose degrees are at least eight.
Thumb's conservative test rejects merging a physical/virtual copy after eight
such neighbors; it counts graph neighbors, not simultaneously live C locals
or their eventual colors. Successful coloring nevertheless assigns both r2.
The same PCode survives the complete final scan and enters color rewriting,
where its operands become equal and the identity deletion occurs. Named Object
records and the incoming ABI register identify v17 as the input pointer; null
graph-node Object fields do not supply that attribution.

Mode and argument-order controls use the unchanged unrolled body:

| Mode / argument roles in order | Incoming input-pointer copy | Outcome |
|---|---|---|
|ARM: seed, unused, input, output|r2 to v17|Accepted union deletes at `50afdd`; no rewrite deletion.|
|Thumb: seed, unused, input, output|r2 to v17|Final scan rejects merging; both color to r2; deletes at `513ba6`.|
|Thumb: seed, input, output, unused|r1 to v17|Final scan rejects merging; colors r1 and r3 differ; copy remains.|
|Thumb: seed, output, unused, input|r3 to v18|Final scan rejects merging; colors r3 and r1 differ; copy remains.|

All six mode/header pairs produce identical complete original/observer ELF
objects under PC53 and observed CW `0x027f`. Independent native and source
audits pass, and fresh parent runs reproduce the positive and two controls.
The exact fixture, source pins, graph inputs and observations remain private.
This is a sufficient bounded Thumb example, not an ARM recipe or a general
source-to-color rule; the conservative veto alone does not imply equal colors.

Diagnose the stage from actual phase, copy identity and graph/color facts.
Assembly without a MOV does not identify which stage deleted it. The observer
counts every relevant deletion: all three observed positive-case deletions
occur with scheduled bit `0x8` already clear, so a first-invalidation-only
mutation log would miss them. No earlier Thumb schedule is implied.

## ARM source controls and the VLA mechanism

The ordinary ARM controls below delete their scheduling-relevant copies during
coalescing at `50afdd`. A separate C99 VLA example reaches `513ba6`, but is a
mechanism study rather than a recipe for game source. It does not establish
that every possible non-VLA ARM source excludes identity deletion.

The VLA fixture bounds its unsigned element count to 1..16, initializes the
first and last elements, and declares a pointer alias after the array. A real
two-predecessor join follows alias definition and precedes its uses: the two
arms call distinct opaque functions. A later call uses the alias, followed by
reads through both alias and array. Recorded options enable C99 and exceptions
and disable frontend propagation, common-subexpression elimination and lifetime
splitting; individual option necessity has not been established.

Without the join, backend CSE `505100` forwards alias uses and `509d00` removes
the dead alias copy before the first graph scan. The post-definition join
starts a separate CSE region and preserves those uses. Earlier coalescing maps
the allocation-result register into the array's register 21. The final rebuilt
graph retains a copy from register 21 to alias register 20: the higher root 21
is blocked, while the endpoints have no interference edge. Both receive r4,
and the same surviving PCode is deleted at `513ba6`. A two-join control also
succeeds with r5; a join only before definition does not. Two joins are thus
unnecessary in this measured fixture. Four fixed cases and two fresh parent
controls give six neutral ELF pairs and three identity-deletion observations.

Three requested non-VLA controls use the same enabled C99/exception gates:
an address-taken scalar passed to an unknown function, an escaping fixed-size
array, and a struct copy whose address escapes. Each invokes the context helper
with a null list. None supplies special effect-8 register operands, inserts
into `617494`, or produces an identity deletion. Addressed scalar/array/struct
Objects have register number -1; a separate pointer alias can have a register
without acquiring the context constraint. These are three bounded negatives,
not closure of all source contexts or aliased writers. The VLA route remains
the only demonstrated ARM source gateway in this investigation.

The original register-allocation table's scratch sources were not retained.
New causal controls therefore specify the caller ABI explicitly and use
`void f3(int, int, int)`:

| Source / caller ABI | Actual copy history |
|---|---|
|`f3(k, 0, 1)`, sole parameter k in r0|Early `505100` removes the outgoing k-to-r0 copy; `509d00` removes the dead incoming copy. The two `50afdd` deletions belong to literal arguments 0 and 1, into r1 and r2.|
|`f3(k, 0, 1)`, caller `(o, k)` with k in r1|Coalescing additionally deletes the incoming r1-to-k copy. The outgoing r1-to-r0 copy remains because its endpoints interfere.|
|`f3(8, o->b = 6, 1)` with nonvolatile byte field b|An eligible copy is present at the first schedule; later `50afdd` deletion clears block flags `0xC` to `0x4`, and the same block is scheduled again.|
|`o->c = o->b = 6` with nonvolatile byte fields|The same first-schedule/copy/union-deletion/second-schedule sequence occurs.|
|Split constant-store controls|No corresponding union deletion clears scheduled bit `0x8`; their observed union deletions find it already clear.|

The byte fields in these controls occupy offsets zero and one. Direct hooks
observe both actual scheduler calls, first with coloring active and then after
color rewriting with coloring inactive. The copy's exact identity is retained
through the first schedule and coalescer deletion and is absent from the
second schedule. Thus an after-allocation reschedule can follow invalidation
during coalescing, before assigned-color rewriting.

Byte-store forwarding removes the intermediate reload before the first
schedule. Its observed `58d939` constructor returns an AND-with-`0xff`
instruction; the eventual copy has a different PCode identity. The intervening
AND-to-copy producer is not established by these observations. In particular,
the alternative `58daf3` direct-copy constructor has zero hits in these byte
controls. Complete original/observer ELF pairs, source pins, native CALL bytes,
phase records and independent audits remain private. Volatile assignment
controls are separate: their extra reloads prevent treating them as equivalent
access sequences to split stores.

## Associating observed changes with their current block

Use a mutation's current native Block identity rather than the instruction's
owner in an earlier schedule list. Instructions can be moved or appended into
another block before deletion. Two apparent unlogged reschedules in the census
were explicit `5033d8` deletion records misattached through stale PCode ownership;
the recorded affected Block identifies the correct invalidation. These cases
do not establish an additional native flag clearer. Fresh blocks without an
earlier schedule are a separate case.

## Evidence and outstanding coverage

Seven fixed translation units produce identical complete original/observer
ELF objects at the same paths under PC53 and observed CW `0x027f`. The boundary
model replays 1,055 helper outputs and 256 actual block-scheduler calls. The
fold model predicts all 153 captured callbacks, including two folds, and
checks complete retained instruction bytes, ordered lists, count and flags.
Optimization-level and Thumb controls separately exercise driver gates.

The corrected merge model predicts 313 preserved callbacks, four merges and
eight ordered deletions across seven old neutral pairs. One additional neutral
scalar pair supplies the ten native helper controls above. The new verifier
re-extracts raw traces, authenticates separated inputs/outcomes and rejects
silent loss of supported callback coverage. Frame/tail/allocator rows also have
entry-based native CFG ownership proofs; static branches without positive
runtime controls retain that limitation.

The native direct-call inventory contains 300 list/scheduler helper sites.
Observed sites and approximate call-graph reachability do not establish
complete post-first-schedule coverage. Other registered peepholes, CFG/CSE
paths, complete deferred spill-state construction, indirect targets and typed flag writers need
their own exact conditions and phase proofs. This document is a bounded
reference for the rows established above, not a complete source-level
rescheduling predictor.
