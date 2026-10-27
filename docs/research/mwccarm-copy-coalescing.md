# Copy coalescing and surviving moves

Original sp1p5 SHA1 `6153c610734690650e563e03c5bbf45c9a060ee6`.
Private source, fixtures, native captures and audit are under
`../mwccarm-decomp/{src,tests}/copy-coalescing` and `notes/copy-coalescing.md`.
This reconstructs coalescing from compiled graph/PCode inputs, not a complete
source-to-interference or final-MOV predictor.

## Copies can disappear at different stages

Frontend propagation and backend CSE can substitute values before graph
coalescing. `509d00` separately iterates dead-instruction deletion. The earlier
seven-copy padding experiment disappeared there before first scheduling; it
does not provide a plausible original-source recipe.

Coalescer `50b610` runs first with generic-phase global `63a0b4=1`, then after
target expansion/local optimization with that global zero. It initializes a
representative map, builds interference and target constraints, and scans
`50ad60` repeatedly until no new union. Allocation's graph builder `50b5e0`
runs this scan again before coloring, including later attempts after spills.
Merged nodes retain their already-reserved vreg numbers; metadata associates
them with their representatives rather than renumbering the input namespace.

Later CSE, peepholes, physical rewriting and conditionalization can still
change a surviving instruction. The stage ledger records observations at
these boundaries; it does not reconstruct those later algorithms.

## What the scan accepts

Only PCode with copy flag `0x10` and a source in the current register class is considered.
Source/destination representatives are resolved through the parent map.

1. Equal representatives delete the copy immediately, without reporting a new
   union through the driver's changed flag.
2. An interference edge rejects a merge. Enabled paired-register handling
   additionally checks the following physical half when applicable.
3. A physical endpoint with native state byte 2 rejects merging. In the generic
   phase, either physical endpoint rejects it regardless of graph overlap.
4. The Thumb-only guarded neighbor test can reject a physical/virtual merge.
5. The higher-numbered representative must not belong to the captured hard
   operand constraint set. This test does not reject a constrained lower root
   merely because it belongs to that set.

An accepted union points the higher root to the lower root, adds its neighbors
to the lower node, updates weighted degrees, deletes the copy and sets changed.
Following copies see these new roots and edges. Surviving register operands are
rewritten through the final representatives. Copy traversal order can therefore
matter; a count of source assignments does not predict the result.

There is no separate ARM degree/profitability test in this scan. Its input
graph still contains liveness and target constraints, including the physical
register clique. The model consumes that graph and constraint set; it does not
derive them from source syntax.

## Source evidence

- Disabling propagation/lifetimes preserves some source locals but does not
  disable backend CSE, dead cleanup or coalescing. `direct_off` still loses a
  dead copy before the first graph scan and emits no unconditional final copy.
- Passing one value to four argument registers lets target coalescing share
  one producer/root. The remaining ABI registers still need moves: the checked
  `repeated` fixture retains r1/r2/r3 copies from r0.
- Keeping an incoming value live over a clobbering call affects interference;
  the checked `across_call` fixture retains three unconditional final copies.
  Declaration order alone does not explain that storage requirement.
- Two `loopcopy` merges occur only during the allocator's later scan, after
  earlier target scans rejected them. The scan algorithm is unchanged; its
  graph input changed. No source-only explanation of that graph transition
  is claimed by this model.

The actual `ov003_02137820` copy at emitted `+0x26c` is tracked by PCode
identity within a procedure. An earlier target-scan union represents its source
v229 by physical r0; its destination is physical r3. The physical clique edge
then rejects merging in subsequent scans. It reaches final code as `r3 <- r0`,
copy flag `0x10`, rank 0. Adding source aliases cannot erase the ABI distinction
between those two physical registers. This is native operand provenance,
not register correspondence inferred from ROM assembly alignment.

Conditional moves need separate treatment. The final `join` fixture emits
`moveq r0,r1`, but its PCode now has flags `0x400`, not copy flag `0x10`.
Thus ledger `final_copies` counts eligible unconditional copies, not every
emitted MOV. The exact late conditionalization helper remains unobserved.

No game-source gain or MATCH is claimed. Useful source distinctions concern
actual sharing, surviving uses, calls and constraints; arbitrary local creation,
declaration reordering or blanket pragma changes are not guaranteed recipes.

## Validation and bounds

Parent reproduced five whole-ELF-neutral invocations: two synthetic TUs with
15 functions and unchanged `02041af8`, `ov003_02137820`, `020c4f6c` drafts.
The actual drafts remain scores 4, 5 and 2 at exact sizes. Complete replay
checks 91 scans, 2,347 decisions and 491 deletions, including representatives,
deletion order, changed flags and all surviving register operand rewrites.
First reasons: 823 generic physical-boundary rejections, 1,033 interference
rejections, 482 merges and nine redundant copies.

Eight tests pass, including C/Python agreement on 16,384 scalar vectors;
strict C11 and Python 3.9 checks pass. These vectors are model checks, not
additional original-compiler invocations. Paired and Thumb globals were zero
in all native captures, including the 64-bit fixtures. Captured node flags and
effect-`0x20` following-register operands were also zero. Those extra-half,
paired-weight and rewrite paths have static/scalar coverage. Reserved-physical
and constrained-root runtime coverage is limited by the captured decisions.
Post-scan graph/degrees were not directly captured: their updates are checked
against native code and indirectly exercised by later decisions and rewrites.

The original graph, ordered PCode, copy flags, phase guards, register metadata
and hard-operand set are inputs. Liveness/graph construction, eligibility-flag
creation, spilling/coloring and later cleanup are outside this reconstruction.
Unsupported register domains/degree overflow are rejected. Object correlation
uses address and procedure context because saved inline Object UIDs can repeat.
Parent results: private `evidence/copy-coalescing-parent-verification.json`.

Independent audit stripped or poisoned 43,230 result/post-scan records without
changing any predicted scan or operand rewrite. It also found a malformed-input
negative-index guard gap; both raw register endpoints are now checked before
representative lookup. Six invalid-endpoint cases reject, and all valid native
predictions remain identical. Frozen observers and captures were unchanged.
