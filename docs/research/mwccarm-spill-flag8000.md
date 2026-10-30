# The interference-node spill-cost flag 0x8000

This study concerns original mwccarm 2.0/sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`. Compiler source, raw bytes and
independent audit packets remain private. No game source or capture, new
compiler run, model execution or source variant was used for this audit.

The interference node has stride `0x36` and unsigned 16-bit flags at `+0x2c`.
Its bit `0x8000` is distinct from PCode primary flags at `+0x0c`; PCode `+0x2c`
is the operand count. The known incoming-load PCode flag and spilled-definition
deletion rule do not establish a transfer into the interference-node flag.

The already established cost routine `592340` checks the rematerialization
pointer first. Its wrapped signed 32-bit formulas are:

| Condition, in order | Cost |
|---|---|
|Rematerialization pointer nonnull|L - D - C|
|Otherwise interference-node flag `0x8000` set|2L - 1 - C|
|Otherwise|2L + D - C|

The estimator clears mask `0x480`, preserving an incoming `0x8000`. The bit
selects a cost formula; it does not by itself guarantee a spill. Protected
scores, degree, candidate order and optimistic coloring remain separate inputs.
No source-level meaning follows from the subtraction in the formula.

A bounded producer audit examined four complete native root CFGs, totaling
323 instructions under a 600-instruction cap:

| Routine | Instructions | Identified direct interference-node flag writes |
|---|---:|---|
|`50b5e0`|11|None; calls build and metadata routines|
|`50b260`|148|OR `0x20`, OR `0x10`|
|`50b170`|72|OR `0x4`, OR `0x8`|
|`50b4a0`|92|OR `0x40`|

No direct `0x8000` producer or whole-flag copy was identified in those bodies.
These low-bit ORs preserve any existing `0x8000`; they do not explain its origin.
The audit tracked actual typed destinations and raw register value paths rather
than treating every `+0x2c` store as a flag write. It does not assume that Object
or VarInfo roles establish pointer inequality or silently normalize ambiguous
Object transfers.

This is a local negative. Eight external call sites remain outside the body
scope, and unproved alias or initialization effects remain boundaries. A prior
literal-byte search of `.text` likewise does not prove global producer absence:
computed masks, byte writes or copied values require typed provenance coverage.
The bit is not proved unreachable, and no C construct that sets it or lowers a
value's cost this way has been established. This scoped question stops here;
there is no wider writer census or source experiment behind this result.
