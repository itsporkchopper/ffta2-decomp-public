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
|5861b0 / `5861e2`|Opcode `0x14` references a producer with opcode `0x2f` and immediate `0xff`; replace with copy opcode `0x0e`.|Surviving producer/IR; no local register-equality or coloring gate.|
|5874b0 / `58750f`|Opcode `0x1d1` references producer `0x203`, whose destination/source differ, with no intervening definition of the tested source; replace with `0x1d6`.|Actual register identities and dependency interval.|
|588ad0 / `588b2e`|Opcode `0x1d1` has flag `0x800` and destination absent from reverse liveness; replace with `0x21c` and preserve the specified metadata/flag.|Actual reverse-live bitmap; precedes 5874b0 in this opcode's chain.|
|58dce0 / `58dd66`|Opcode `0x6d`, `0xf3` or `0xc0`, mode 2, references constant producer `0x81`; native split helper returns nonzero encodable part. Insert two same-opcode immediate operations, then delete original.|Producer/constant/encodability IR contract; full constructor metadata remains external.|
|58dc90 / none|Coloring inactive, opcode `0x1e0` or `0x1e1`, and no conditional use before the next flag definition; change opcode to `0x1df`, add flag `0x200`, return success.|Closed local CFG has no list helper; scheduled bit is preserved.|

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
