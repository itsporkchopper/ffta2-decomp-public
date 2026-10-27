# Per-loop strength reduction eligibility

Original sp1p5 SHA1 `6153c610734690650e563e03c5bbf45c9a060ee6`.
Private reconstruction: `../mwccarm-decomp/src/strength-reduction`, tests and
`notes/strength-reduction.md`. The model predicts candidates and marks from
captured prior loop analyses. Full induction discovery and rewrite generation
remain outside it.

## Why a global pragma is too broad

Current `func_020fb4c4` scores 175 at exact size `0x7f4`. Disabling strength
reduction for the function scores 203 and adds 48 bytes. Its baseline has four
stride-producing loops; their expression marks can be changed independently.
A source view confined to one loop disables that loop's four roots while
retaining the other loops, but worsens the score to 179 and adds 12 bytes.
This proves a per-loop distinction without supplying a matching-source repair.

Global helper `4f4c70` requires strength enabled and size optimization disabled.
Common-loop driver `54e0a0` also needs a usable preheader insertion target.
Strength reduction shares preceding address/invariant preprocessing with other
loop work, so switching the pragma is not an isolated MUL-versus-ADD toggle.

## The per-loop checks

After analysis/preprocessing, marker `598350` visits expression records in
order. A record reaches matcher `596d10` only if its block belongs to this
loop, its side-effect byte is zero, and it either cannot trap or is in a
must-reach block. The model predicts this exact query order.

The supported matcher recognizes scaled Object references and pointer/integer
additions, including constant/invariant multiplication and constant left shifts.
It selects an Object reference through supported value-preserving conversions
and requires VarRecord state 2. Strict narrow-unsigned checks precede lookup of
that variable's induction record for this loop; update-overlap and invariant
factor/killset guards also apply. The same variable name or similar assembly
shape does not establish those inputs.

Native induction discovery `54e420` recognizes a single static constant or
invariant step and can classify it state 2; another recognized update can
invalidate that classification. Other definitions/escape effects also matter.
A conditional increment can qualify: the checked `conditional_step` fixture
does reduce. “Incremented on every iteration” is therefore not the rule.
The complete discovery/escape analysis is an input boundary of this study.

## A checked source distinction: conversion preservation

Helper `545240` strips integer conversions when unsignedness is unchanged and
width does not decrease, or when an unsigned source becomes a wider signed
destination. A same-width signed-to-unsigned conversion fails this test;
signed int to signed long at the same width passes. The matcher does not use
the observed nonnegative loop range to override this conservative type rule.

The baseline's signed conversions expose the index Object and permit reduction.
Explicit `(u32)i` views at product/address uses prevent that stripping and can
block selected candidates while leaving the signed index and loop comparison
unchanged. The controls introduce no bound or narrowing and preserve the
baseline's defined domain; the existing local `E w[8]` accesses constrain valid
indices. This is diagnostic source evidence, not a recommendation to add casts
or a claim about unknown original declaration types.

| Loop anchor / local header block | Baseline accepted / marked roots | Single-loop view |
| --- | --- | --- |
| b5: `func_020642b0`, block 100 | 2 / 1 | 2 / 1 |
| b4: `func_0206c800`, block 79 | 12 / 6 | 12 / 6 |
| b3: `func_020fb060`, block 51 | 7 / 4 | 0 / 0 |
| append counter: `func_02062464` and `func_020fae50`, block 32 | 1 / 1 | 1 / 1 |

Native membership, Objects, VarRecords, induction records and calls in the
member blocks anchor these loops. The mapping does not depend on ROM register
alignment. Eight other baseline marking invocations accept no candidate.

| Control | Score / size | Accepted / marked roots |
| --- | --- | --- |
| Baseline | 175 / exact | 22 / 12 |
| Single-loop unsigned view | 179 / +12 | 15 / 8 |
| Strength off | 203 / +48 | 0 / 0; marking not invoked |
| All index views unsigned | 203 / +48 | 0 / 0; marking still invoked |
| Unsigned explicit products | 200 / -8 | 20 / 10 |

Accepted nested expressions do not imply separate rewrites. Callback `597840`
clears descendant RIS flags before the accepted parent becomes the marked root.
The model predicts this ordered clearing and final `0x800` root set. Application
`598430` then consumes marks. Across the captures, all 40 marked roots leave
the post-apply linear expression list; this is observed application evidence,
not a prediction of generated initializers, updates, reuse or final code.

## Verification and bounds

Parent reproduced six whole-ELF-neutral invocations: a 13-function fixture and
five game snapshots. Replay checks 74 gates, 62 marking invocations, 418 matcher
calls, 72 accepted candidates, 40 marked roots and 62 application observations.
Five tests pass, including 256 C/Python scalar vectors; Python 3.9 and strict
C11 checks pass. No control improves the game source or yields a MATCH.

Independent audit removed or poisoned 602,817 output/non-input records; query
order, decisions and marks stayed unchanged and equal to native output.
All 97 final evidence members authenticate. Captured expression records were
loop members; membership-false behavior has static/scalar coverage.

Inputs include induction state/list, membership, invariant flags, killsets,
types and side-effect/must-reach facts. Division/right-shift, non-32-bit
candidate results, floating constants, direct-add forms requiring unrecorded
register eligibility, and unsignedness queries needing enum/bitfield unwrapping
raise Unsupported. Ordinary native type/shape rejections remain false results;
this is not a general wrapped-type model. None of those unsupported paths occurs
in the captured queries.
Loop normalization, full discovery/escape analysis and application rewriting
are not reconstructed. Explaining the draft's reductions does not establish
the original source responsible for the ROM's four MULs.
Parent proof: private `evidence/strength-reduction-parent-verification.json`.
