# Remaining x87 decisions and the approved 53-bit runtime

The shared launcher now defaults to 53-bit precision under the user-approved
rollout at `af9b7f3`. `WIBO_X87_PRECISION=64` reproduces the former mode for
experiments. This audit separates local numerical decisions, source-reachable
rewrites and matched-object evidence; those are different claims.

## Aggregate profitability can change its ordering

Original sp1p5 comparator 0x5746b0, used by aggregate recomposition 0x575d20,
can return opposite sorting signs at 53 and 64 bits. Original helper 0x574190
computes a mean from selected definitions' loop-membership cardinalities:
its sum wraps to uint16, then division rounds at current precision and the
mean is stored as binary64. Delta helper 0x5744d0 returns destination loop
cardinality minus that mean.

The comparator stores one delta as binary64, computes the difference from
the other and compares its absolute value with stored binary64 0.1. If
outside tolerance it recomputes in the opposite order, multiplies by 10 and
converts to integer. This asymmetric spilling and recomputation matter.
Conversion uses round-nearest FIST followed by a residual correction to
truncate toward zero; invalid intermediate FIST results are outside the model.

The original functions reproduce this constructed numerical control:

| Candidate | Destination cardinality | Wrapped sum | Definition count |
| --- | ---: | ---: | ---: |
| A | 1 | 2473 | 2051 |
| B | 1 | 22679 | 20510 |

The comparator returns−1 at 53 bits and+18459 at 64 bits. The first mean
double-rounds differently by one binary64 ULP, changing the tolerance branch
and selecting the count tie-break at 64 bits. Both deltas are nonpositive.
The separate finite zero-profitability gate retains its sign in the modeled
domain; that does not make sorting invariant.

This is an original-helper result on constructed records. Seven source
controls generated no candidates, so builder reachability and applied-IR
impact remain unproven. Parent runs check 14 complete-ELF-neutral compiler/
observer pairs, 28 synthetic comparisons and 56 independently predicted means.
Nine model tests, original instruction anchors and strict C11 checks pass.
The observer restores the coverage pointer and x87 environment; original
popcount lazy initialization may persist. Full ELF neutrality is checked
independently for the tested sources.

## Other comparison sites

The inventory contains 32 comparison opcodes in 16 enclosing ranges, including
stack-cleanup comparisons. It is not an exhaustive floating-arithmetic audit.

| Site family | Finding and boundary |
| --- | --- |
| Encoding detector0x450180 | Counts at most 256 bytes and compares with exact 0.5. All 32,640 feasible ratios preserve the decision. |
| Formatter 0x41abb0 and parser helper 0x41ad40 | Explicitly select64-bit precision around their arithmetic, then restore entry control. |
| Supplied-double comparisons | Same binary64 inputs produce the same local comparisons; upstream arithmetic is a separate question. |
| Finite double→u64 helpers0x4d2fc0/0x4d3090 | Powers of two and selected subtractions are exact in the bounded finite-input model. |
| Spill selector 0x513590 | Signed32 cost/positive signed16 degree ordering has the prior spacing proof. Quotients must not be rounded to binary32. |
| Switch grouping 0x585b90 | Known precision-sensitive2/5 versus stored0.4 threshold; formatter discriminator retained. |

Integer64→double0x4d30f0 can also change output by one ULP and has no compare
opcode, illustrating the inventory's limits. NaN/exception policy, arbitrary
upstream production and whole-compiler precision invariance are not established.

## Matched-input and runtime evidence

Parent audit at `4cd9adb5bbb50db82159a45360d9e66e4fa3330b` confirms that all
prior 7,246 registered source blobs and their compiler inputs remain unchanged
from the earlier `27a468d` proof. The registered formatter is the sole new
mode-sensitive input. Required archives come from the pinned Git tree and are
authenticated before decoding; compiler/DLL bytes are checked against them.
Unexpected known environment overrides fail the audit. The current launcher
matches its authenticated archive and tracked rollout provenance.

The earlier strict 7,246-pair normalized-ELF comparison remains historical
evidence. It is not a newly rebuilt corpus under the patched launcher; its
stock side was cache-enabled and research53 bypassed that cache. The
integrator's rollout ROM checksum is separate evidence. This audit ran no
ROM build or checksum gate.

Fresh direct formatter compilations bypass the compile cache:

| Mode | ROM score | Size difference |
| --- | ---: | ---: |
| Default | MATCH | 0 |
| Explicit53 | MATCH | 0 |
| Explicit64 | 14 | −4 bytes |

Default and53 have identical complete normalized ELF bytes;64 differs, with
both hashes reproducing the historical controls. Cache-key checks also confirm
default=53 and different64 keys, without reading or writing cache entries.
There is no claim that the new 7,247-function corpus is mode-invariant.

Private artifacts in local-only `../mwccarm-decomp`:
`src/aggregate-profit/`, `notes/aggregate-profit.md`,
`tests/aggregate-profit/`, `notes/x87-remaining-sites.md` and
`tests/x87-remaining/`. Their READMEs provide isolated rerun commands,
input hashes, mathematical tests and recorded limitations.
