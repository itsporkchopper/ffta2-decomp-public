# Non-level option signatures for regional build research

No additional SDK-versus-game option setting is established by this inventory.
It lists source-conditioned code shapes that could test other settings, and
what the existing records constrain. Optimization levels, rotation and the
level-4-only effects belong to the separate
[optimization-level study](mwccarm-optimization-level.md).

The current regional split is main below `0x0201d9d0` plus itcm for SDK, and
main at/above that boundary plus overlays for game. Known SDK islands inside
otherwise game-classified regions remain exceptions. Historical surveys used
`0x02020000`; their cohorts and denominators must stay explicit.

Selected option descriptors and native gates were checked against original
sp1p5, SHA-1 `6153c610734690650e563e03c5bbf45c9a060ee6`. The retained
source/option artifacts document historical contrasts; their original argv
and CW were not captured in an immutable manifest. They are not new replicated
experiments or original/observer neutrality pairs. No new compiler invocation,
game score or ROM scan was used for this inventory.

## Optimizer candidates

| Option | Required opportunity and visible contrast | Limits on a regional inference |
|---|---|---|
| `opt_collapselogicalselectionintobittest` | An eligible comparison against a small constant set can become a range/shift/mask test; OFF can retain a CMP/CMPNE chain. | The pass also needs profitability, width/representability and IRO eligibility; its 64-bit choice has another gate. Explicit bit-set C can produce the same shape. Several comparisons with no collapse do not prove OFF. |
| `opt_rearrangemultiplesubscripts` | Eligible nested ADD/multiply address arithmetic can combine indices before scaling, rather than forming a row stride and then adding the column. | The native entry checks an ADD expression, not an array type. A multidimensional source access is only an example; explicit flattened indexing, strength reduction, types and CSE can reproduce or suppress the contrast. |
| `opt_repositioncode` | With control-flow optimization also enabled, eligible exit/body blocks can move and change the tail-branch arrangement. | Source goto/early-return structure, loop heuristics and later block layout make this a weak standalone detector. |
| `opt_serializeassignments` | OFF can restore source-order loads or chained-assignment order before later optimization. | In the retained controls most changing outputs coincide with propagation OFF. This is a narrower source lever, not a unique regional signature. |
| `opt_decomposeaggregates` | An accepted aggregate assignment can lose its stack copy while surviving fields load from the constant object. | Explicit field initialization or separate scalar locals can look identical. Address escape, size, aliasing and later scalarization matter; the observed case did not fold all fields into immediates. |
| `opt_scalarize` | A qualifying unescaped local aggregate can become scalar values; OFF can retain stack fields. | Address escape, volatile fields, whole-object operations, separate locals and ordinary spills independently change stack evidence. |
| `opt_scalarizeliveranges` | Inside scalarization, an attempted live-range transform can remove a dead member store while retaining the aggregate copy. | Requires `opt_scalarize`. Success selects one path; failure falls back to the ordinary scalarizer. Merely omitting the dead assignment in source gives the same result. |
| `float_constants` | An unsuffixed, non-exact literal in an observable double expression can be rounded as float and then promoted. | Explicit `f/F` or a cast produces the same value. Exactly representable constants and float-only contexts can be unchanged. This changes literal typing, not FP argument/result ABI. |
| `always_fold_floats` | Known constant FP arithmetic in a function body may remain runtime arithmetic when folding is disallowed. | OFF still permits folding for some expression/environment states. An initializer-parser path temporarily forces folding ON. Folded data therefore does not identify the baseline setting; helper calls also have other causes. |

For `float_constants`, binary64 `0.1` is `3fb999999999999a`, while binary32
`0.1f` promoted to binary64 is `3fb99999a0000000`. These model payloads explain
a possible read-only lead, not a flag-specific ROM detector. The floating
environment flags used by the fold-permission checks belong to the expression,
not to its CType object.

The small-set and address-arithmetic contrasts are the clearest remaining
candidate leads. Their ROM-only specificity has not been established. Aggregate,
serialization and block-layout changes need stronger source knowledge.

Existing CSE, propagation, strength-reduction, invariant-motion, lifetime,
dead-assignment, arithmetic/conditional rebuilding and constant-folding studies
supply further candidates. Shared expressions, pointer increments, hoisting,
removed stores, conditional MOVs and register/spill changes all have equivalent
source spellings or interacting passes. The emitted register order alone does
not identify a flag. `opt_scalarizeliveranges` is not an independent pass, and
`opt_removetailrecursions` is distinct from ordinary backend tail calls. The
retained study reports a recursion-removal miscompile; it is not a recommended
lever here.

Earlier surveys of unrolling, counter/reversal transforms, unpromotion and
byte-access avoidance reported no positive unique compiled-code ROM signature.
That absence does not determine their regional settings. A `peephole` pragma
should not be treated as a substitute for the known level gate on the reviewed
backend work. Do not rerun the completed matrices merely to recover context.

## Code generation and ABI

The project explicitly supplies `-proc arm946e -enum int -char signed -fp soft
-interworking`. Those are the current reconstruction settings, rather than
unqualified compiler defaults or proof of the original settings in both regions.

| Setting | Useful source-qualified observation | Main ambiguity |
|---|---|---|
| Processor/ISA | A surviving indirect call can use BLX; surviving narrow conversions can use target-specific extension instructions. | Capability rows are shared by several processor names. ARM946E's feature word is shared with eight other names; absence without an eligible operation is uninformative. |
| Interworking | A qualifying leaf return can distinguish MOV PC,LR from BX LR; a qualifying tail call can change form. | ARM946E may use POP `{pc}` in both modes. Frame/save state and handwritten assembly must be checked. |
| Plain-char signedness | A real plain-char load used at full width, with high-bit values possible, can select signed versus unsigned extension/comparison. | Explicit signed/unsigned char types bypass this choice. Stores and values known below 128 can be identical. Char width stays one byte. |
| Enum storage | A known enum object's load/store width, array stride or struct offset can expose its chosen storage size. | Enumerator range, minimum enum size, promotions and explicit integer fields can hide or mimic it. Enum constants alone are insufficient. |
| Reversed bitfields | A known non-symmetric field can move its extraction/store mask within a container. | Manual shifts, declaration order, explicit layout and byte order can give the same mask. |
| Alignment modes | Known type-layout opportunities can affect offsets and sizes. | Unchanged C-struct controls do not show a dead option: native C++ class/template metadata readers exist. Attributes, language mode and ABI rules need binding. |
| FP mode | The exposed `-fp` CLI group advertises `soft`. | No `-fp hard` or VFP matrix is justified from generic ARM knowledge. Macro/assembler readers alone do not establish another selectable FP ABI. |
| Byte-access avoidance | Eligible accesses can use SWPB stores or word loads/masks/read-modify-write sequences. | Actual Object ownership, allow-local/global settings and promotion/spills control eligibility. Handwritten lock SWP/SWPB sequences are not compiler-option evidence. |
| Thumb, profiling, PID | Instruction mode, paired entry/exit instrumentation, or static-base-relative global accesses are potential context signals. | Assembly wrappers, explicit helper calls and source/linker structure can mimic them. The retained ARM survey does not cover the 27 current Thumb functions. |

## What the existing records constrain

The raw sweep rows are recorded variant-to-ROM scores. A zero is not a retained
baseline/variant byte comparison or a new MATCH check. Matched drafts may contain
local pragmas and source workarounds; a prepended pragma can be overwritten.
A source with no eligible transformation supplies no negative flag evidence.

| Recorded test | Cohort and result | Permitted conclusion |
|---|---|---|
| Rotation OFF, current boundary | Game goto 1731/1731 zero; other game loops 151/160 zero. SDK main 114/174 zero; itcm 8/9 zero. | Rotation remains the established regional distinction. The same 61 SDK nonzero scores remain after moving 23 all-zero rows into game. |
| Level 2 | Old game cohort: 1667/1868 zero, 201 nonzero; no SDK/itcm rows. | It does not reproduce every recorded matched-draft result. The 23 newly game-classified loop rows are missing, so this is not the full current game cohort. Level interpretation belongs to the level study. |
| Size ON | Old game cohort: 920/1868 zero, 948 nonzero; no SDK/itcm rows. | A uniform size-ON model does not fit these recorded draft variants. The SDK size setting is not tested here; the newly moved 23 rows are absent. |
| Level 3 plus rotation OFF | Old game goto cohort: 1671/1717 zero, 46 nonzero. | This is a level-study observation, not evidence for one of the other toggles. Fourteen newly game-classified goto rows are absent. |
| Other options above | No corresponding regional flip matrix in the reviewed inputs. | No additional regional setting is established. Native gates and retained source/option contrasts identify opportunities for a future source-qualified test. |

The older level-form capture contains 7,620 ARM rows. Reclassification gives
873 SDK-main rows, 60 itcm rows and 6,687 game rows. It is a historical corpus,
not today's symbol registry: 21 tiny unmatched/no-source captured locations have
no exact current ARM symbol starts, and their origin is unresolved. Its original
denominator is kept;
the separate current registry has 7,599 ARM and 27 Thumb functions. That coverage
and the shell-derived goto classification must accompany any absence claim.

See [the regional build record](game-build-flags.md) for the original sweeps and
known SDK islands. New evidence should bind the effective pragma, eligible source
opportunity and target mode before treating a code shape as a build setting.
Compiler source and raw provenance remain private; this note publishes findings
and their limits.
