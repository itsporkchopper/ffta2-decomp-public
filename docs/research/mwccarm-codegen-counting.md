# Raw PCode counting and per-statement hooks

The code-generation cut tests the current Block's linked-PCode count. The
cheapest proven expression-statement hook is CALL `500361 -> 4ffcf0`, with
return PC `500366`: sample the current block and count before and after that
original call, retaining its saved caller EBX as the FNode token. This covers
statement kind `04`; it is not an all-statement or recursive-expression hook.

This reference targets original mwccarm 2.0/sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`. Original bytes, schemas and audit
packets remain private. Existing count/dispatch contracts were reused; the only
new body audit was the 31-instruction location routine `4f8f20`. No new compiler
run, fixture, model execution or game-code experiment was used.

The unit rule is independent of PCode opcode and eventual instruction width:

| Operation on a valid linked list | Counter effect |
|---|---:|
|Append `4f87d0`|+1|
|Insert before `4f8870` or after `4f88f0`|+1|
|Remove `4f8820`|-1|
|Prepend `4f88c0`|+1 through append or insert|
|Construct/cache an unlinked node or create an IR/CSE link alone|0|
|Transfer a node between blocks|-1 at old owner, +1 at receiver|

Thus a linked COPY, BRA/branch, CALL, load, store, ALU, constant or address
materialization PCode is one item. Separate argument/result copies are separate
items if linked. A control-flow edge or IR BRA is not thereby a linked PCode.
A CSE chain contributes only the PCodes actually linked, not its IR links or
reserved registers. Deletion before a check affects its current count; deletion
afterward cannot change the count that check already saw.
A source statement can produce zero, one or many items; the historical per-C
examples are scoped observations, not a complete source-expression predictor.
Counting constructor calls or final ARM words is a different measurement.

Block `+0x28` is the native 16-bit count; the cut compares its signed value.
A new empty block starts at zero. The counter is not reset at each statement
or source line. `4ffc90` checks it before selected statement lowering: 100
stays; strictly greater than 100 starts an empty successor before the statement.
The old list remains in its old block. A statement can overshoot 100 before
the next eligible check. Later expansion, cleanup and scheduling cannot
retroactively move that earlier decision.

FNode unsigned-16 `+8` is weight, not a source line. `4ffc90` stores the weight
at `63a328` and uses it for an empty block's `+0x24`; it does not add it to the
PCode counter. The seven check CALLs are `500316`, `500358`, `500370`, `500390`,
`5003ad`, `5003cc`, `5003f4`. A separate `63d733 != 0`, positive-count,
optimization-level-at-most-one path can also open a block. Record the actual
before/after owners and reason rather than labeling every new block a 100 cut.

A wrapper around `4ffc90` measures that boundary decision, not the following
statement's emitted contribution. For example, a check may see old-block count
101 and return with a new block at zero; the following lowerer then adds its
PCodes there. Subtracting the old 101 from the new counter is invalid.

The following exact outer CALL intervals cover the supported dispatcher actions.
All numbers and FNode kinds are hexadecimal; argument counts are cdecl words.

| FNode kind | CALL | Target | Return PC | Args |
|---|---|---|---|---:|
|10|50031d|526270|500322|1|
|0c|50032d|500240|500332|1|
|0e, first action|50033d|5002a0|500342|1|
|0d / 0e, second action|500349|500270|50034e|1|
|04|500361|4ffcf0|500366|1|
|06|50037e|4ffd80|500383|3|
|07|50039e|4ffd80|5003a3|3|
|03|5003b6|4ffd50|5003bb|1|
|02|5003c0|4ffd10|5003c5|1|
|08|5003e5|500140|5003ea|3|
|05|500400|5000d0|500405|2|

Kind `0e` performs its two actions sequentially for one FNode. Aggregate those
records under the same invocation and statement token, not as two statements.
Do not count overlapping parent/child intervals twice. Ordinary expression
subcalls of `4ffcf0` are not these outer intervals; an address-range filter is
not a substitute for the exact site/return map. Unsupported/diagnostic cases
must not silently become zero-count statements.

For each paired event, retain procedure/epoch, invocation/parent ID, site and
kind, saved entry EBX/FNode, actual `63a89c` at entry, and before/after tuples
`(currentBlock=U32[63a224], rawU16count, signed16count)`. Keep the saved statement
on an observer stack across the original call; nested lowering can change or
clear `63a89c`. At these CodeGen hooks, procedure `63a7b0` is authoritative after
`4718b3`; CALL `47194b -> 4f8240` provides the reset/epoch boundary.
Preserve original arguments, return bits and machine state.
Do not infer mutation absence from the callee's return value.

Equal-owner counter subtraction is that owner's NET change, not gross creation
or changes to every other block. Different owners require separate records.
For a complete contribution across blocks, retain all affected memberships or
ordered link/delete/transfer events. Summing valid per-block counts gives a net
linked footprint, not the current cut-block count or gross constructors.

The location key passed at CALL `5002f4 -> 4f8f20` is the embedded record address
`FNode + 0x16`, not a pointer loaded from that offset. CALL `500435` passes zero
at dispatcher completion; it does not end every individual loop iteration.
The 31-instruction routine does not dereference its input or decode line/file
fields. Its helper-dependent updates to opaque word `63a1e4` do not prove that
zero always clears state, nor that an early return preserves global state.
The separate helper bodies remain outside scope. Use the FNode token and raw
location address for the coordinator's line mapping; never use weight `+8` as
line number or invoke an unproved compiler helper merely to inspect it.

The count unit and outer-lowering hooks are closed at this scope. Source-line
decoding and a universal C-to-PCode footprint predictor are not claimed. The
location audit stopped without helper or parser expansion.
