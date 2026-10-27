# mwccarm sp1p5: alias offsets and optimizer gates

2026-10-26, mwccarm-rnd. Target SHA-1:
`6153c610734690650e563e03c5bbf45c9a060ee6`.
First results from `mwccarm-decomp.md`; original build compiler unchanged.
Compiler reconstructions and the single address map are private in
`~/misc-repos/mwccarm-decomp` (local Git repository, no remote).

## The half-size alias effect is explained at the propagation boundary

In func_020eae64, varying only `data_02131aa0`'s `s16` array bound gives:

| elements | relocation-aware score | compiled bytes |
|---|---:|---:|
| 52, 53, 54, 55, 84 | 0 | 3504 |
| 85, 86 | 13 | 3504 |
| 100, 101, 102 | 43 | 3504 |
| 103, 104, 108, incomplete | 47 | 3504 |

The largest index is 51, so all these accesses are in bounds. The source's
other extern declarations were held unchanged. A separate 92-byte test with
two halfword loads into an escaped stack struct reproduces the transitions
at bounds 85 and 87 without the full function's unrelated declarations.

The private observer records an address alias already holding displacement
84, followed by a halfword instruction with immediate displacement 84.
`propagate_alias_to_use` (0x591bf0, call 0x591fde) passes both to
`make_displ_alias` (0x5597e0). That function adds them, then calls
`make_alias` (0x559450, call 0x559809) with offset 168 and width 2.

The ordinary bounds check returns the worst-case alias set if the declared
object size is less than offset plus width. A 108-byte object fails the
170-byte request; a 170-byte object passes it exactly. An incomplete array
skips that bounds check. The same phenomenon occurs for later loads.

This is **alias displacement plus instruction displacement**, rather than a
universal half-size rule. For the second load, an early 86+86+2 request
fails for P[86] and succeeds for P[87]. Later commoning can reduce it to
84+86+2, but propagation retains an existing worst-case alias set. That
persistence explains why the later, smaller request does not move the
threshold back to P[86]. The observer confirms both requests and the
instruction's alias after each propagation.
The earlier rewrite that first leaves overlapping displacement metadata has
not been identified. Do not derive a blanket array-sizing mutation from it.
Keep real accesses in bounds when selecting an equivalent declaration.

The add is at 0x559803. The bounds test computes offset plus width at
0x559536, compares against declared size at 0x559539, and accepts equality
with signed `jle` at 0x55953c. An incomplete array skips the check through
0x559530/0x559534. Displacement addition also requires nonzero requested
width and a partial alias rather than a whole-object alias.

An additional 48 original/observer controls test two halfword accesses at
bytes 12 and 14 across complete object sizes 16, 24, 26 and 30:

| tested source shape | load | store |
|---|---|---|
| global array, constant index | retained displacement added again | same |
| global struct, constant field | retained displacement added again | same |
| direct stack array or struct | no doubled request observed | same |
| global or stack array, masked variable index | whole-object alias path | same |

The variable test uses `(i & 1) + 6`, so all its accesses are in bounds.
The whole-object path uses requested width zero and displacement zero;
there is no numeric variable index to double in these observations.
Negative results cover these source shapes only. Banjo's reported stack
case needs its exact source before a general rule can cover it.

Reproduce this matrix with `alias/matrix.py` in the scratch directory;
`alias/matrix/matrix.json` records every observed request and object hash.
All 48 controls have complete original/observer ELF equality.

Reproduce from the research worktree:

```
/usr/bin/python3 build/research/mwccarm-rnd/alias/variants.py
/usr/bin/python3 build/research/mwccarm-rnd/alias/minimal.py
/usr/bin/python3 build/research/mwccarm-rnd/alias/instrument.py
```

`variants.json` records hashes and ROM scores; `minimal.json` records the
small test's output groups. The observer compiles six controls using the
same source and output filenames as the original and asserts complete ELF
equality, including relocations. All six pass. Raw dumps and the private
hook remain in that scratch directory; durable copies of reproducer source
and results are kept in the local compiler repository.

## The five pragma gates, observed in the real compiler

The pragma descriptor reader/writer establishes compiler-options base
0x63d4e2. The IR optimizer dispatcher is 0x4f3f40.

| pragma | live byte | principal observed entries |
|---|---|---|
| opt_propagation | 0x63d6e3 | copy/constant 0x567de0, expression 0x568650, range 0x57da90, self-assignment 0x56a3b0 |
| opt_common_subs | 0x63d6e1 | CSE 0x579fa0 |
| opt_loop_invariants | 0x63d6e2 | pull invariant assignments 0x57db00 |
| opt_strength_reduction | 0x63d6e5 | mark 0x598350, apply 0x598430, through effective gate 0x4f4c70 |
| opt_lifetimes | 0x63d6e9 | split lifetimes 0x5811f0 |

Useful confirmed consequences:

- `opt_propagation off` suppresses four distinct propagation passes.
  Constant folding is independent: its entry 0x577640 still runs with
  propagation off. Conversely, `opt_foldconstants off` leaves the four
  propagation entries enabled on the loop probe.
- Effective strength reduction requires its flag **and** size optimization
  off (size flag 0x63d6de). Both `-O4,s` and `optimize_for_size on` prevent
  its mark/apply entries, even with `opt_strength_reduction on`. The probe's
  speed output advances an index by 3; size output recomputes i*3. Size mode
  changes other decisions too, so the whole output difference cannot be
  attributed to this one gate.
- A scalar common expression can survive a call: in the test
  `sink(a*b+1)+sink(a*b+2)`, CSE on emits one multiply in 36 bytes; CSE off
  emits two in 48 bytes. This predicted output distinction was confirmed
  with the original compiler; it is not a claim of a new ROM match.
- `opt_loop_invariants off` alone leaves shared invariant/address
  preprocessing active when effective strength reduction is enabled. The
  helpers at 0x57f0c0, 0x57fa10 and 0x57f300 run with either optimization
  enabled and stop when both are off. Five observer controls confirm this,
  including size mode suppressing strength reduction while invariants is off.
  A search aimed at preventing this preprocessing must consider both gates.

Reproduce the gate observations:

```
/usr/bin/python3 build/research/mwccarm-rnd/pass-gates/probe.py
/usr/bin/python3 build/research/mwccarm-rnd/loop-preprocessing/probe.py
```

Ten controls cover each pragma, independent constant folding and three size
forms. All ten observer objects are byte-identical to the original using
the same input/output paths. `results.json` records hashes and entry counts;
counts are pass invocations, not numbers of expressions transformed.
The five loop-preprocessing controls also pass complete ELF equality.

## Evidence and remaining work

REA/Ghidra 12.1.4 independently decompiled the original binary. Evidence
bundles are local at `mwccarm-decomp/evidence/`; relevant records:

- make_alias: `ev_c3d16e2d9b1436771109ec55210bc713f7a89730c5bfffff9e0ccb1cf3db8895`
- make_displ_alias: `ev_aac0afea797e04aac3ccaf81d3e97e67a3df5cdde109c0358a7e811eefa28f37`
- alias propagation: `ev_4fb775333853e05de6891c94986d95d6ee52daa8ac8b42de2bd98e4fb32fd138`
- optimizer dispatcher: `ev_fe46d83c130b5ea430c4a984ec3778b362c3af5e6f15954d34464278d8ccc2c3`

Private readable C currently reconstructs the two alias helpers and selected
propagation predicates with normalized types and opaque helper contracts.
It is partial, not a compiler rebuild. Detailed expression-substitution and
copy-across-loop predicates remain static observations until IR boundary
tests validate them. Frontend temporaries, instruction selection and spill
cost are later tasks in the original brief.
