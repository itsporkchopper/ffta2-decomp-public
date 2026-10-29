# Reusing a register for a literal constant

In the `func_02050e28` research case, a literal-zero call argument can become a
copy from the loop counter's register. The responsible pass is post-allocation
backend local CSE, `0x505100(1)`. Source propagation changes its inputs, but is
not the pass that performs this register substitution.

The original sp1p5 compiler is identified by SHA-1
`6153c610734690650e563e03c5bbf45c9a060ee6`. Readable reconstruction and portable
evidence remain in the private compiler research repository. This investigation
compiled observable fixtures without game matching or source adoption.

## What the lookup requires

The local-CSE lookup at `0x5044e0` needs an existing expression with a live
register holder. Candidate opcode, condition, mode, flags, operand count and
input operands must agree; integer constant values compare all 32 bits. The
destination operand is excluded from expression equality. Holder selection
prefers the original expression destination if it is still live, then the
first live holder.

A register's source-level value alone is insufficient. The pass also needs the
corresponding expression and live-holder facts in its current scope. Its state
continues through single-predecessor successors; a join can reset that scope.
Register writes and calls can invalidate the facts. A general call-clobber or
alias model was not reconstructed by this work.

## Why the pre-allocation pass declines the same reuse

Before allocation, `0x502130` has an additional profitability veto. When coloring
is active and a loop tree exists, its cheap-constant classifier `0x502050` checks
the candidate. For a recognized cheap materialization, reuse is rejected if
either instruction's block is a preheader in the actual loop tree. Membership
uses the loop node's preheader pointer, rather than block position or a source
label.

After allocation, coloring is inactive and this veto is bypassed. Candidate
equality and a live holder are still required. The selective veto is consistent
with avoiding a longer register lifetime before allocation; that rationale is
an inference, while the predicate is established by the native code and probes.

## The observed zero argument

The fixed controls keep `opt_lifetimes off` and enable source propagation. One
retains the original separated initializations; another places `i = 0` and
`z = 0` together in the loop preheader. Literal zero remains in the call source.

In the joint-preheader control, the pre-allocation lookups find a live zero
holder but the preheader veto rejects reuse. After allocation, local CSE finds
the zero expression held by `r8` and replaces the literal materialization into
`r5` with a copy `r5 <- r8`. In the original baseline, the relevant later lookup
has an empty expression bucket. Knowing that `i` is zero in the source does
not supply the missing local-CSE fact.

The replacement also explains a scheduling side effect. It constructs a new
copy and inserts it before the literal load, then deletes the load. The insert
CALL at `0x504c02` (recorded return address `0x504c07`) clears the owning block's
scheduled bit from `8` to `0`. The subsequent delete CALL at `0x504c17` (return
`0x504c1c`) sees that bit already clear. This is an actual list replacement,
not merely an operand edit.

## Proof boundary

Nine fixed original/observer compiler pairs produce byte-identical complete
ELF objects under PC53, with CW `0x027f`. A model predicts 162 supported
integer-constant lookups from separate pre-call inputs, including three reuses
and 14 candidate denials by the pre-allocation preheader veto. Another 651
lookup events are explicitly unsupported. The parent independently reran all
nine sources and replayed the predictions; an independent native-code and
evidence audit passed.

The model consumes candidate order, live-holder chains, value-number facts and
the loop tree. It predicts eligibility, the preheader veto and holder selection;
it does not derive those upstream facts from arbitrary C source or reconstruct
the whole CSE pass. Its supported forms are ordinary ARM scalar integer
materializations. Thumb, floating forms, general alias behavior and arbitrary
ABI effects remain outside this proof.
