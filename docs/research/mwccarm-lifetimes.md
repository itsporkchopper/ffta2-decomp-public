# mwccarm lifetime splitting and temporary numbering

Source reconstruction and neutral runtime observations for mwccarm
2.0/sp1p5, SHA-1 `6153c610734690650e563e03c5bbf45c9a060ee6`.
The compiler source, models, observers and fixtures remain in the local-only
`../mwccarm-decomp` repository. No replacement compiler is being deployed.

## Lifetime graph and rename rule

`IRO_SplitLifetimes` (0x5811f0) walks the existing VarRecord chain, bounded
by the highest record ID at pass entry. It considers DLOCAL objects,
including parameters, when they are nonvolatile, have zero `usedAtCall`
and `noregister` flags, no bitfield type at VarRecord+0x1c, and no recorded
inline-asm IR. ARM checks the bitfield TYPE, unlike the PPC reference's
replacement-expression check; ordinary scalarized struct temps can split.

Definitions and uses form a bipartite graph. An edge exists if the def ID
is in the use's reaching-def set OR the assigned IR leaf is the exact same
pointer as the use IR. The second condition connects read-modify-write
operations that a reaching-def-only model splits incorrectly.

Real def/use records prepend to per-variable chains; synthetic null-IR
entry definitions prepend afterward. The pass repeatedly seeds the first
unvisited definition and walks its connected component:

```
first component: retain original Object
last component:  retain original Object
every middle component: rename to a newly created temporary Object
```

For an ordinary overwritten local, the first component is usually its
unused entry def. Reverse definition order then makes its earliest real
web last, retaining the original Object, while later webs receive temps
from latest to earliest. This derives the common empirical rule without
introducing a source-line sort. An incoming parameter read-modify web can
occupy the first component: the tested `x += g(1); ...; x = g(2); ...`
retains BOTH real webs and creates no temp. Loops and joins affect graph
connectivity; there is no general loop/join exclusion.

New Objects prepend to the frontend locals list; new VarRecords append
with consecutive IDs and are excluded from this invocation's iteration.
Selected IR references change immediately. Existing def/use records still
belong to the old VarRecord until later use-def rebuilding.

## Three counters and the allocation walk

| Namespace | State / helpers | Ordering |
| --- | --- | --- |
| Frontend UID | 0x606862; getter 0x4448f0 | Shared across ordinary functions in a TU |
| Optimizer VarRecord ID | 0x63a144; append 0x54b360 | Initial optimizer IR discovery |
| Backend vreg | 0x63d00c; reserve 0x4fb430 | Starts at 16 per function |

`create_temp_object` (0x4a49c0) consumes an Object UID, then a name UID.
`ExpandIR1` (0x581e40) directly allocates the Object and consumes only the
name UID. Declared locals, labels and aggregate buffers also consume UIDs.
Saved inline clones restore Object UIDs; renames consume name UIDs, so Object
UIDs can repeat across fresh clones (see mwccarm-static-inline.md).
For t23, input counter45 yields Object45/name46,
Object47/name48 and Object49/name50; later ExpandIR names are @51..@55.
An extra unused declaration or eliminated named label shifts names by one
without changing vreg reservations in focused controls.

ARM allocation (0x4fb670) walks ABI arguments forward and then the single
transformed locals prepend list. It has no name sort or separate temp
pass. Eligibility includes used/non-noregister/nonvolatile scalar guards;
the argument callback has additional ABI handling. Scalar widths above
four bytes reserve pairs. A wide parameter occupies16/17, the next pointer
18, and an addressed scalar is skipped in the width fixture.

Block-local objects can reserve unused vregs while anonymous codegen
registers hold their computed values. t5 reserves u19/t20 (degree0), then
computes into anonymous21/22 (degree7); t6's cross-block objects themselves
carry those values. Some handlers reserve outputs before lowering operands
and later discard them, so final instruction order omits reservations.

`opt_lifetimes off` disables web splitting, not conditional lowering,
inline cloning, aggregate buffering or IR expansion. All four families
produce observed `@N` locals with the pragma off.

## Anchors, validation and limits

Lifetime helpers: AddDefToRange0x580f90, AddUseToRange0x580f00,
SplitOffRange0x5810f0, ReplaceAssigned0x581020, ReplaceUsed0x581080.
Frontend helpers: NewLocalDataObject0x444d40, GetUniqueName0x444990,
prepend0x4a3e90, argument walk0x4fb4c0, backend init0x4fe1d0/0x5269b0.
Whole original pseudocode: `build/research/ghidra/mwccarm.c`; PPC comparison:
`extern/ref/mweppc/src/optimizer/IROUseDef.c:1520-1716`.

Frozen lifetime set:17 complete ELF-neutral fixtures,15 pass invocations,
98 predicted components and11 created temps. The two no-entry controls are
pragma-off and inline asm suppressing the whole optimizer. Isolated
`usedAtCall` and per-variable asm rejection remain static evidence.
Frontend set:37 successful complete ELF-neutral fixtures,38 allocation
boundaries and267 object assignments; existing invalid t27 is recorded
separately. Parent reruns used independent output directories. Review also
checked the first/last rule and leaf-identity edge against original code.

Private artifacts:

- `src/lifetime/{split_lifetimes.c,model.py}` and `tests/lifetime/`.
- `src/frontend/{numbering.c,numbering.py}` and `tests/frontend-numbering/`.
- Detailed evidence and input contracts in `notes/lifetime-splitting.md`
  and `notes/frontend-numbering.md`.

The lifetime model predicts from PRE-pass records, reaching-def sets,
leaf identity and actual guards. New names used to check POST rewrites are
observed alpha-renamings; the separate UID model predicts names from a
known counter and creation events. Neither model reconstructs the full C
frontend. Allocation replay covers the tested ordinary ABI state; unusual
stack-only argument handling, every temp creator and arbitrary codegen
handlers require further work. Volatility is directly observed for the
lifetime tests; frontend replay is bounded to nonvolatile fixtures because
its observer does not record the volatile predicate. Replaying those legacy
traces requires an explicit nonvolatile-fixture premise and checks the
manifest-pinned source hashes; this is not a captured runtime guard. The
bounded Python model rejects unknown required guards, high-bit/wrapped UIDs
and vregs outside its positive signed16 range rather than inventing results.

Reproduce with unique output directories in the local compiler repository:

```sh
python3 tests/lifetime/probe.py --ffta2-root /path/to/ffta2-research --out /tmp/lifetime-proof
python3 tests/lifetime/test_model.py
FFTA2_ROOT=/path/to/ffta2-research python3 tests/frontend-numbering/probe.py --out /tmp/numbering-proof
python3 tests/frontend-numbering/validate_model.py --out /tmp/numbering-proof --assume-nonvolatile-fixtures
python3 tests/frontend-numbering/test_contracts.py
```

Each probe holds a per-output-directory lock and requires complete ELF byte
equality against the original compiler before accepting model checks.
Original PE and shared launcher remain unchanged.
