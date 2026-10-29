# Front-end CSE temporaries and register numbers

Target: mwccarm 2.0/sp1p5, SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`, with the normal 53-bit x87
launcher. Compiler reconstructions and raw evidence remain in the private
`mwccarm-decomp` repository. This note describes measured behavior and its
source-backed mechanism; it does not describe a replacement compiler.

## Preparation does not create the observed counter Object

The loop-counter results in [mwcc-regalloc.md](mwcc-regalloc.md) reproduce with
the original fixtures and pragmas. Their earlier attribution to preparation
at `0x579430` needs correction. Preparation requires two mutable callbacks,
including `0x63a810`. The ARM initialization table supplies a null pointer for
that callback, and the exact-fixture observations also find it null. The routine
returns before its cloning walk. Its helper `0x5793c0`, when reached, allocates
and copies a Linear IR record and gives that record a new index; it does not
create an Object, temporary name or backend virtual register.

The enabled preparation path is reconstructed statically. It requires reference
flag `2`, an eligible Linear kind, target and tree predicates, exact kind `1`
with an Object operand, a variable record, an unseen variable index, and the
preparation callback's acceptance. Those individual branches are not exercised
by the null-callback runtime cohort.

## The actual creator is standard CSE

The separate standard CSE pass, `IRO_CommonSubs` at `0x579fa0`, discovers and
groups expressions, computes availability and providers, then runs temporary
unification at `0x579e00`. The optimizer's common-subexpression flag gates both
preparation and standard CSE; this does not make them the same operation.

Temporary unification walks the ordered blocks and their Linears. A redundant
expression's provider list determines the temporary. Existing provider Objects
are unified using the lowest nonzero native signed Object handle. If every
provider has no Object yet, the pass creates one using the first provider
Linear's result Type, registers it as a variable, and writes it to the providers.
The call to `0x4a49c0` is at `0x579eb8`; observers record its return address
`0x579ebd`.

The new Object is prepended to the function's local-Object list. Later backend
reservation follows that list, so a newly created Object can receive an earlier
virtual-register number than older named locals. The Object UID, generated name
UID, optimizer variable index and backend virtual-register number are distinct
namespaces. A final physical register is a further allocation result.

## The exact loop-counter example

The original `build/research/cse/` fixtures use `opt_propagation off`,
`opt_strength_reduction off` and `opt_lifetimes off`, with the project's
`-O4,p` ARM flags. Their declaration and source-position experiments should be
read under those conditions. Simpler loops without these pragmas are a different
experiment.

In the `u32` fixture, the first standard CSE pass creates 17 Objects. The
second creates one more: Object UID `50`, generated name `@51`. That expression
is a same-width conversion from unsigned-int Type ID `8` to unsigned-long Type
ID `10`, above a load of the named counter. The newly prepended Object receives
`v16`; the original named `i` receives `v34`. The loop-carried interference node
has flag `0x40` and is owned by `v16` / `@51`.

In the `long` fixture, the loop-carried owner remains the named `i` at `v30`.
The shared expression is the whole multiplication, with signed-long Type ID
`9`. The counter's width alone therefore does not explain the distinction:
the compiler retains different same-width integer type classes, and the
conversion expression changes what CSE can share.

The conversion-specific eligibility rule accepts an integer-kind result whose
operand size is no greater than the result size, after the earlier general
eligibility guard. It does not compare signedness or integral Type IDs. The
generic operator-table override is zero for this cast operation in the observed
ARM setup. This describes the cast specialization, not all CSE eligibility.

The public observation of an early temporary stands. The mechanism is a
conversion temporary created during the second standard CSE pass, followed by
Object-list reservation order. It is not a variable copy inserted by preparation
at the start of the function.

A discriminating control keeps the `long` counter but casts every index to
`int`. It restores the early conversion temporary at `v16` and three multiplies.
The declaration alone therefore does not provide a late-counter recipe.
Enabling propagation, enabling strength reduction, taking the address or making
the counter volatile also changes other parts of this test's IR or loop shape.

One ordering control adds a second independent cleanup loop. Its later-created
counter temporary reserves `v16`, shifting the first loop's temporary to `v17`.
This demonstrates reverse creation/reservation order; it adds a loop and is
mechanism evidence rather than an equivalent source rewrite.

## Verification and limits

The parent independently reproduced the six original source fixtures covering
unsigned/long counters, inline/direct forms and conditional/switch positions.
Every original/observer output object was byte-identical; no preparation clone
was observed. An independent reviewer checked the native preparation guards,
temporary-unification loop, signed handle comparison, first-provider Type and
inclusive block traversal against the original binary.

The portable evidence contains 17 neutral fixtures, including the exact six,
34 CSE invocations and 277 temporary allocations. An input-only replay consumes
the original ordered provider graphs, executes the actual reconstructed C, and
compares its allocation demand, Type order and 886 final expression handles
against an independent Python predictor and the held-out native outcomes.
Every preparation invocation is a no-op in this cohort.

The replay requires zero initial provider handles and fresh positive, increasing
signed native handles. Allocator failures, arbitrary existing handles and
sign-boundary crossings are outside its observed boundary. Synthetic handles
model allocation order, not the compiler heap. The enabled preparation path has
static evidence only.

The normalized private C sources pass strict C11 syntax checks. Provider
discovery, alias kill sets, target predicates, the shared UID stream and native
allocator addresses remain separate inputs or previously documented contracts.
Syntax checks alone do not establish behavior. A source form producing the
required late loop-counter number remains an open question; changing a counter
to `long` also changes the shared expression and cannot establish that recipe.
