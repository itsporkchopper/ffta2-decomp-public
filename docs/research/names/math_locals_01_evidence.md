# Math and afterimage scoped naming pass 01

Read-only proposal against coordinator baseline `04cceb27`, after Script07 global names. Thirty active registered C owners change; zero no-ops. The map contains **264 declaration bindings**, producing **1,350 identifier-token edits**. Production sources, types, layout, declarations, arithmetic, statements, control flow, pragmas and macros remain unchanged. Only research artifacts and proposed copies were written. No Git mutations, builds or compiler code generation occurred; Clang was used for syntax/AST/layout inspection only. Coordinator confirmed gate13 passed the original SHA-1 with main/naming still exactly `04cceb27` and no integration delta. Application belongs to the coordinator.

## Evidence and scope

Exoskeleton investigation: verify domain/units, ownership and existing scoped coverage before proposing identifiers. Directly read every selected current C body, actual constructor/consumer/renderer/List definitions and the existing Script07 original-ROM disassembly. Complete prior Script07 proof is in `script_extra_07_evidence.md`, `script_extra_07_validation.json`, `script_extra_07_formats.json`, `script_extra_07_callers.json` and `script_extra_07_disasm.txt`; their current hashes and direct dependency hashes are in `math_locals_01_evidence_hashes.json`. The frozen source snapshots under `script_extra_07_sources` are validated against the original 213-file manifest. For all thirty selected owners, the original accepted snapshot becomes the current base through **registered global namespace substitutions only**, independently of this patch. Exact transition hashes are retained in the token audit.

All twelve earlier `*map.tsv` scoped maps were checked after normalizing owner symbols through the current registry. None overlaps these thirty owners. Each selected path has one active `complete` C registration in `delinks.txt`; no assembly-selected stale draft is included. Script09 investigator supplied its reserved texture/palette-heap, unit-list, cursor, file, map and native owners and confirmed no Script07 owner overlap. Address checks and coordination are recorded in the audit. Generic short loop/axis indices remain as written except Curve_EvaluatePointF32's `i`, whose value is specifically a curve segment, not a loop counter.

## F32 curves and camera parameters

`Curve_EvaluatePointF32` operates on 16-byte float control vectors. The two-point path interpolates XYZ and leaves W unwritten. The other path splits the input parameter into integer `segment` and fractional part, forms cubic parameter powers and transforms them by one of the three complete 16-float basis matrices, then by the selected four control vectors. The terminal path copies the complete final vector. These exact operations support `controlPoints`, `pointCount`, `pointMatrix`, `weights`, `parameterPowers`, and the component names x/y/z/w. No standard spline-family claim is added, and no out-of-range behavior is changed.

The curve natives' actual argument formats prove integer XYZ inputs and `%f%d%d%d` evaluation input/output roles. Context+0x0c has a dual endpoint/count role (`curveEnd`), +0x0d is the selected start (`curveStart`), and control vectors begin at +0x10. Add converts three integers with `_fflt`, increments `curveEnd` and returns it through VM+0x208. SetRange stores start and start+count. Evaluation selects [start,end), invokes the original struct-return/hidden-output ABI and converts the returned XYZ float words with `_ffix`. Its `parameterBits` **remains s32**; E/R component words remain u32. The nominal one-element backing arrays and all padding remain unchanged.

Camera initializers get the current map view, scale its XY by 0.1 and build start/intermediate/destination points. The three-point initializer uses an 80-percent intermediate; the four-point initializer uses 20/80-percent intermediates. Fields +0x40/+0x44/+0x48 hold `parameter`, `curveEnd`, `parameterStep`. `curveEnd` remains a float serving both terminal parameter and updater point-count conversion; the unchanged-position path uses value1. The requested `stepCount` appears directly in the original 3/count or 4/count increment and correction expression; the four-point path clamps it to maximum absolute view-axis displacement. These names do not assert elapsed milliseconds or an external tick rate.

`CameraCurve_Update` advances the parameter, evaluates into `point`, scales XY back by10, passes them through the existing rounding function and calls Map_SetViewPosition. `point` deliberately has no single-unit suffix because its values change scale in place. The three-point destination's three independent scalar fields are named only XYZ; its fourth scalar and the later padding remain unchanged. No records are combined or replaced.

Battle camera wrappers set existing state1/2 and forward view destination/stepCount to the curve at context+0xc594. The world-position native projects worldX/worldHeight/worldZ, subtracts viewport center128/120 and selects curveMode0/1. Negative height still calls the anonymous terrain sampler, whose encoding/slope behavior remains unresolved.

## Fx32 quaternion and radian units

Actual integer unity4096, half2048, rounded products `(s64(a)*b+0x800)>>12` and FX_Div/FX_Sqrt establish quaternion/matrix coefficients with twelve fractional bits. They are independent of the F32 curve representation.

FromMatrix sums the diagonal into `trace`, uses a square `root`, and computes half-scale W and scaled antisymmetric XYZ differences when trace>=0. The other branch chooses the largest diagonal and follows the unchanged gQuaternionNextAxis cycle. `componentScale` is deliberately broad: the original zero-root path retains zero instead of calculating a reciprocal. Short axis indices i/j/k remain unchanged. Matrix input is not retyped; all unsigned intermediate wrapping stays exact.

ToMatrix separately computes x/y/z/w squared values, sums `normSquared`, and calculates `normalizationScale=8192/normSquared` only when positive. `scaledX/Y/Z` are the components multiplied by that scale, not a second normalized quaternion. Existing wx/wy/wz and xx/xy/etc product names remain. All nine rotation coefficients and three zero translations remain exact. Dot sums four separately rounded x/y/z/w products; the V4 fields are established by matching offsets and actual quaternion consumers.

`Math_AcosFx32` has a dimensionless `cosineFx32` input scaled4096. Its divide-by4096 precedes the actual double arccos implementation; PI/PI2 constants and inputs +1/-1/0 establish **radians**. The local `angleRadians` is an unscaled float narrowed from that result, and `roundedAngleScaled` holds4096*angle plus/minus0.5 before integer conversion. It therefore returns radians*4096, not degrees or a turn-table index. The ROM literal at02043c64 is IEEE4096.0 (0x45800000); instructions02043c08..60 prove the conversion/rounding sequence.

Interpolation names start/end, factorFx32, dotFx32, sign-adjusted end components and start/end weights directly follow arithmetic and endpoint tests. The signed end vector and positive dot are selected together. `angleRadiansFx32` is the Acos result. The local table result is conservatively `lookupValue`. The original helper `sn`, raw `ang` parameter and lookup conversion remain unchanged: divide by0x6488, multiply by360, then original integer wrapping/shifts and paired-table access (ROM02043d38..60 and repeated weight paths). No conventional slerp formula, 65536-per-turn normalization, trigonometric repair or changed failure handling is introduced. Weight64 locals remain s64; neither those types nor FM/FM64 macros/helpers are modified.

FromLookAt's position/up/target parameter order is established by the actual MTX_LookAt body, not guessed from three vector arguments. The local rotationMatrix first receives that matrix, then has translation zeroed and is inverted in place before FromMatrix. All twelve words and call signatures remain exact.

## Afterimage ownership and retained partial views

The constructor allocates `(capacity-1)*0x54+0x70` bytes and zeroes exactly that span. The owned record's unitKey at+0xc is used by List_FindByKey; actor at+0x10, signed-halfword capacity at+0x14 and color at+0x18 match actual stores and consumers. Snapshot storage starts+0x1c with stride0x54. The constructor's fixed N view remains only0x1c bytes; no flexible-array/type changes are made.

Actual UnitActor_GetAnimationId/SetAnimationLooping establish actor+0x74 as animationEntry and its+0x10 as animation. SpriteAnim_Draw walks animation+0x150 `instances`; the owner view of that pointer is named consistently. Snapshot fields alpha+0x3e, color+0x44 and depthOffset+0x40 have direct renderer consumers, while +0xc is the self/list key and +4 is List prev. Acquire returns a zero-key slot, otherwise removes/clears the least opaque record. Update computes alphaDecay=max(1,31/capacity), subtracts/clamps alpha, detaches exhausted owned slots and copies the actor's complete embedded render instance into an acquired snapshot. Destroy only detaches its own snapshots present in that list, clears keys, then frees the allocation. Constructor/native context+0x11c owns the unit-keyed afterimages list.

Unknown E.f8, h24/h26, f48/f4c, actor h40/h42/f68 and related mixed views remain untouched. Although some have corroborating position/polygon/callback uses elsewhere, this patch avoids forcing a single payload meaning. The exact draw flag mask0x1000000 is preserved and not classified. The update native's `mode` is only known to call update when zero; it is not named pause/disable. Allocation-size underflow, zero/negative capacities, null handling, copy extents, volatile reads and ownership order are unchanged.

## Typed actor natives

World setter writes signed halfwords+0x30/+0x32/+0x34, matching UnitActor_GetWorldPosition, so worldX/worldHeight/worldZ are direct roles. The effective getter optionally reads SpriteInstance world halfwords+0x14/+0x16/+0x18 through actor+0x70 `positionSource`; otherwise it calls the getter. Its local worldPosition remains s16[3] and source fields remain u16; sign extension and truncation are untouched. The block-local worldX/worldHeight bindings are checked independently by declaration identity.

Get/SetColor, IsVisible and SetAlphaFactor forward decoded typed arguments to their named consumers. VM+0x208 `result` is established by the native dispatcher and getter stores. IsVisible preserves absent-actor false. No actor unit flag meanings, factor scale, terrain category, gameplay class or command payload meaning is added.

## Validation and artifacts

- `math_locals_01.patch`, `_map.tsv`, `_base_hashes.tsv`, `_manifest.json` and `_proposed/src/main/*.c` are review/application inputs. Declaration binding count is264, independent from1,350 changed tokens.
- `_generate.py` and `_plans.py` use ARMv5TE Clang AST declaration IDs, complete DeclRefExpr/MemberExpr graphs and exact spelling locations. All old/new declaration kinds, types, positions/order and reference targets are equal after transforming identifier offsets. Whole-graph comparison includes unchanged references and static helper bindings.
- Forty selected token edits occur through four macros; all are **argument spelling locations** (6 FromMatrix,12 ToMatrix,16 Dot,6 Interpolate), with no macro-body/formal edits. Full macro definitions are byte-identical. The pre/post expanded reference graph is equal; tokens shared by repeated expansions must agree on one declaration binding. Macro formals named x/y/a/b remain separate from renamed members/parameters.
- `_extra_verify.py` compares actual `-target armv5te-none-eabi -fdump-record-layouts-complete` results for all30 base/proposed pairs: each field offset, nested-record depth, sizeof and alignment matches. AST FieldDecl types/order, all array bounds/bitfield widths and alignment/packing tokens are independently unchanged. Partial views are intentionally retained, not made to resemble an assumed modern model.
- The independent lexer preserves all nonidentifier tokens, including comments, literals, whitespace, types, operators, bounds, pragmas and control flow. Reversing the exact identifier edits reproduces every base byte.
- `_verify.py` independently parses/reconstructs every unified hunk, checks exact base/proposed SHA256 and runs `patch --dry-run -p1`;30 files pass with no offsets/rejects. `_extra_verify.py` rechecks prior scopes, registrations, reserved owners, snapshot provenance, actual layouts and immutable base hashes. Token audit records individual edits and validation results.

No no-ops are included: every selected owner had supported unnamed bindings. Remaining Script07 natives were omitted to stay within thirty owners, including queue/wait natives, sound wrappers and opaque mode-heavy wrappers. Unknown fields/flags/payloads and all Script09/prior scoped owners remain excluded.

## Owner inventory

| Owner | Declaration bindings | Identifier tokens |
| --- | ---: | ---: |
| `Curve_EvaluatePointF32` | 11 | 253 |
| `BattleScriptNative_ClearCurvePoints` | 5 | 11 |
| `BattleScriptNative_AddCurvePoint` | 10 | 37 |
| `BattleScriptNative_EvaluateCurvePoint` | 11 | 34 |
| `BattleScriptNative_SetCurveRange` | 7 | 19 |
| `CameraCurve_InitThreePointMove` | 20 | 106 |
| `CameraCurve_InitFourPointMove` | 22 | 160 |
| `CameraCurve_Update` | 5 | 29 |
| `Battle_StartThreePointCameraMove` | 3 | 6 |
| `Battle_StartFourPointCameraMove` | 3 | 6 |
| `BattleScriptNative_MoveCameraToWorldPosition` | 9 | 32 |
| `Quaternion_FromMatrix33Fx32` | 9 | 66 |
| `Quaternion_ToMatrix43Fx32` | 11 | 54 |
| `Quaternion_DotFx32` | 10 | 30 |
| `Math_AcosFx32` | 3 | 10 |
| `Quaternion_InterpolateFx32` | 17 | 99 |
| `Quaternion_FromLookAtFx32` | 5 | 16 |
| `UnitActorAfterimage_AcquireInstance` | 11 | 39 |
| `UnitActorAfterimage_Update` | 19 | 120 |
| `UnitActorAfterimage_Destroy` | 10 | 33 |
| `BattleScriptNative_CreateUnitActorAfterimages` | 13 | 42 |
| `BattleScriptNative_DestroyUnitActorAfterimages` | 6 | 20 |
| `BattleScriptNative_UpdateUnitActorAfterimages` | 7 | 18 |
| `BattleScriptNative_GetUnitActorEffectiveWorldPosition` | 14 | 46 |
| `BattleScriptNative_SetUnitActorWorldPosition` | 5 | 14 |
| `UnitActor_SetWorldPosition` | 4 | 10 |
| `BattleScriptNative_GetUnitActorColor` | 3 | 8 |
| `BattleScriptNative_SetUnitActorColor` | 3 | 8 |
| `BattleScriptNative_IsUnitActorVisible` | 5 | 16 |
| `BattleScriptNative_SetUnitActorAlphaFactor` | 3 | 8 |

Patch SHA256: `7f5d4d2834220699836e5753b60b28c2b564971d4b09834c67f3a38238ca9616`.
