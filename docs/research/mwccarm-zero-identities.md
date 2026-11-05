# Algebraic zero identities with propagation off

Target: original mwccarm 2.0/sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`.
Compiler reconstructions, source fixtures and raw evidence remain private.

An independently authored unsigned self-subtraction is rewritten to an integer
zero by the IRO algebraic identity helper `5618c0`, through `560c40` and
`51c300`, with `opt_propagation off`. This identifies an actual deleting
mechanism for the inner subtraction. It does not identify the original game's
natural spelling or the later writer that removes a surrounding addition.

## Observed rewrite

The fixed subject adds a parameter to the difference of another parameter with
itself. There are no calls, volatile accesses, loops, signed-overflow assumptions
or game-derived control flow. The two loads in the recorded SUB are distinct
IR nodes that resolve to the same parameter Object; their scalar Type records
are the same canonical four-byte Type. This is not a pointer-identical-child
shortcut inferred from source spelling.

In the named function's live IRO frame, CALL `563bab → 5618c0` receives the
recorded nonconstant `kind 3 / opcode 0x10` SUB. Actual option bytes are:

| Option | Byte | Observed value |
|---|---|---:|
|Propagation|`63d6e3`|0|
|Arithmetic transformations|`63d6f5`|1|
|Constant folding|`63d71e`|1|

The observed chain is:

1. `5618c0` accepts the typed operands and its three native query results.
2. CALL `561982 → 560c40` receives the same SUB record and actual words `0, 0`.
3. The non-floating constructor call receives those words and the actual
   post-cleanup Type. It returns an integer descriptor with payload `0, 0`.
4. The completed replacement has `kind 1 / opcode 0x34` and points to that
   returned descriptor. Its original right-pointer word remains stored; this
   is an in-place representation change, not proof of a list unlink.

The third query's full EAX was not the integer one: its low AL was one.
Preserve that distinction when observing or reconstructing these predicates.
A subsequent snapshot sees the old SUB and outer ADD marked kind zero already
on entry to another helper invocation. That does not locate the outer ADD's
writer or prove permanent retention of the new constant node.

## Exact local rule

`5618c0` has 75 reachable instructions. It first requires current kind 3 and
excludes Type-kind byte 2 for the parent and both captured children. It then
requires, in order:

- Full EAX from `51bb50(left)` equals zero.
- Low AL from `51ba10(left)` equals zero.
- Low AL from `519a40(left,right)` is nonzero.

There is no separate right-hand safety query. The current opcode is reread
only after these calls; the captured children are not simply reloaded then.
Query effects, valid records and the accepted comparator domain matter.
These literal guards are not a universal theorem about identical C text,
volatile reads, calls, arbitrary qualifiers or floating-point expressions.

The 30-slot dispatch normalizes opcode by subtracting `0x0e`. SUB `0x10`
(index 2) and XOR `0x1a` (index 12) share target `561934`, requesting
`560c40(current, U32[630ee0], U32[630ee4])`. XOR uses the same native request;
this study did not compile a second XOR subject. The pair is in BSS, with no
file-backed bytes: its actual zero value was recorded, not inferred to be
immutable from a reference name or loader initialization.

The 34-instruction replacement helper calls `51a5d0(current)` first, writes
kind 1, and reloads the Type. For its actual non-kind-2 branch it calls
`51c300(low,high,Type)`, stores the returned descriptor pointer, then writes
opcode `0x34`. It finally copies current word `+0x06` into descriptor word
`+0x06` and returns the descriptor pointer, not a Boolean changed flag.
The parent's earlier Type tests do not alone guarantee the post-cleanup Type.

The 25-instruction constructor passes the address of its actual incoming low
word to `544d90`, calls `51da20(0x34)`, then reloads both payload words before
storing them at descriptor `+0x18` and `+0x1c`. Its Type-result pointer is stored
at `+0x02`. The six-instruction cleanup wrapper only forwards to
`51a6e0(current,51a5b0,0)`. General normalization, allocation, Type equivalence
and cleanup/lifetime effects remain external. In this case the returned payload
is zero and the returned descriptor's raw Type-pointer word equals the captured
input Type pointer. Pointed-to Type bytes after construction were not captured;
this is not a Type-equivalence result.

## Parser cost and source forms

The earlier operand-order study describes cost propagation on its examined
non-folded binary-construction path: it takes the larger child cost and adds
one when the costs tie, capped at 200. That boundary does not establish the
child costs or
parser-folding behavior for this exact subject. This witness did not measure
the parser's cost byte or ordering decision; it establishes that the unsigned
self-SUB survives until the recorded algebraic rewrite.

Using this as a source-level operand-order technique would also require the
earlier parser behavior for the chosen form. Multiply-by-zero, AND-with-zero,
casts of zero and unused-index expressions need their own phase evidence.
This study supplies no new result for those forms or the game's original
source spelling.

Other dispatch arms request a second loaded pair, call opaque `560cb0` or
`51a110`, or rewrite another operand. Their source-level effects
are not proved merely by reference operator names. In particular raw `0x2a`
and `0x2b` have reference-enum names that are not corroborated for this ARM
compiler; they should not be offered as natural C identities.

## Validation and limits

Exactly one original and one observer compile were run on the frozen source at
identical executable, source and output paths, with the same arguments, working
directory and complete controlled environment. Both complete 2,032-byte ELF
objects are byte-identical. The accepted trace has 11 paired invocations,
one named IRO frame, no unsupported records and observed x87 CW `0x027f`.
Independent source, native and provenance audits check raw records rather than
treating a parser match as semantic proof.

The observation is a bounded positive for this source and native helper path.
It does not establish an earliest compiler-wide writer, all possible helper
callers, an outer ADD cleanup rule, a Type-cloning theorem, the game's original
source or a complete source-to-code predictor. No game compile, score,
registration, source adoption or ROM build is part of this study.
