# Inline formal materialization and numbered Objects

Inlining has an Object materialization route distinct from frontend CSE,
loop-invariant hoisting and multiple reaching definitions. The tested inline
formal was renamed and reserved before computed temporaries, but its reservation
was unused: the live value remained anonymous. This supplies a bounded producer
example, not a source recipe for a live early-numbered Object in coloring ties.

The target is original mwccarm 2.0/sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`. Compiler source, neutral source,
observer and raw evidence remain private. No game source, capture, matching,
configuration registration, ROM build or push was involved.

The already established ordinary inline binder `4a1eb0` can materialize a used
formal during a real transform (`609067 == 0`). Its gate, after the used test,
is force byte `table+0xe`, actual expression kind `0x36`, substitution disallowed
at `table+0xd`, or native `49cc80` rejecting the actual expression. That checker
returns its Boolean in AL; unrelated upper EAX bits are not part of the result.
Special-reference and cost-only paths are separate from this ordinary case.

This route assigns the actual to an existing deserialized formal clone, gives
the clone a new temporary name and prepends it to the transformed locals.
It preserves the clone's Object UID. It is not a fresh `4a49c0` allocation:
Object UID, temporary-name suffix, optimizer VarRecord identity and backend
virtual register number are different namespaces.

One independently authored source passed an opaque call result to an unsigned
by-value static-inline helper. The helper observed the formal by value and
returned it, without writing the formal or taking its address. There were no
loops, padding or source variants. Under the explicit optimized ARM946E profile,
one original compile and one observer compile produced byte-identical complete
2440-byte ELFs; strict trace validation passed. Execution then stopped, with no
repair.

The real caller and distinct inline callee were recorded. The used/substitution/
force bytes were 1/1/0; actual kind was `0x38`, and the safe checker returned
raw EAX `0x6c340700`, whose AL is zero. Thus this invocation took the ordinary
materialization gate through rejection of the opaque actual, rather than a force
flag or the special `0x36` case. This demonstrates this scalar parameter and
actual-expression combination, not every parameter type or inline eligibility.

| Observed role | Result |
|---|---|
|Cloned formal|Name changed from `value` to `@11`; Object UID stayed 3|
|Named Object reservation|Class 0, virtual register 18, before computed register 19|
|Reserved node 18|Object association is the clone; degree 0; no captured PCode operands|
|Live node 19|Object association is null; degree 7; colored to r4|

The captured pre-color lists contain one explicit COPY definition and one
explicit read of register 19. The same instructions become r4 moves in the
original output, preserving the opaque result across the observe call.
Those are definition/read counts at the recorded backend phases, not a complete
post-optimizer IR reaching-definition proof. An unused reserved Object cannot
stand in for the live anonymous value. This study did not identify the missing
intermediate transformation that left the formal reservation unused.

The prefix evidence is also bounded. Its assignment-form root and actual right
child were recorded, but a child below the kind-`0x04` left operand was outside
the finite walker. The target binding therefore uses the accepted binder
contract together with the actual gate/table/prepend records; direct raw
left-leaf-to-clone equality is unproved. Full VarRecord and Object lifetime
coverage is likewise unavailable. A source initialization, name or reservation
alone does not establish a surviving single-definition optimizer Object.

A separate 52-instruction audit of ExpandIR service `581d00` proved a local
factory-request gate: expression kind other than `0x33` and supplied second word
zero calls accepted `581e40` with the raw field at expression `+2`. No local
use-count or single-definition test exists there. The factory creates an Object
as a side effect but returns an IR wrapper; the service's return words must not
be typed universally as Object pointers. Recursive and external helper effects,
upstream invocation and C-source meaning remain outside that single-root proof.

Both scoped investigations stopped. The inline materialization family is
established, while the requested live early-Object witness and general source
condition remain unproved. No additional helper body, source variant or target
run was used to fill those gaps.
