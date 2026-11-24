# EFX attachment point/matrix scoped bindings

Ready for independent review: 27 productive registered main C owners, 92 declaration bindings (61 parameters, 20 fields, 11 locals), 325 identifier-token edits, zero no-op owners. Patch SHA-256: `fb1b2cf78549a354f413fc66861035c5b452e177bbd561745e784cd833232cbb`.

Source root is `/Users/jocole/misc-repos/ffta2-decomp-naming`, resolving to `/Users/jocole/misc-repos/ffta2-decomp-worktrees.noindex/naming`. Exact baseline: `923799fd729ce7296cc191a1d626724b4b39229b`. Snapshot stage was mechanically observed before editing: all 40 landing22 registry mappings exist, all 39 renamed function paths exist and their old paths are absent, the canonical ledger has 2515 rows, and 23 scope-map files exist, including legacy `locals_heap_map.tsv`. These observations are recorded independently of earlier stage labels.

The exact 27-owner partition was announced and frozen before extended investigation. It consists of three omitted relocation helpers, control-point generators 020283a0/020284b8, four point/matrix dispatchers, sixteen endpoint adapters, `Curve_EvaluateAttachedPositionCore`, and its matrix sibling 0202ac50. The initial partition, exact owner hashes, 81 current registered source/header model snapshots, and 197 namespace/history/queue/map input snapshots are preserved. Root's pre-edit brief loop reports all27 registered and matched; the exact log is copied as `_briefs.txt` with its original hash. The matching guide and relevant current notes were read before selecting bindings.

## Eligibility and independence

Every prior/pending scope map is checked, not just maps inferred from campaign labels. All23 are disjoint after current registry normalization, including Transform35 and the selector scope. Full canonical history and queued accepted/verified tables were audited: four selected functions have the already applied Sound04 export names, while no selected owner has prior scoped edits. The historical lookup is not selected. This patch adds no export/global proposals and changes no ledger decisions.

GameUnresolved01's13 inventory/joblabel/icon/selectability owners and OverlayExtra02's Auction32 functions plus one global are disjoint. Actual owning module, complete registered C path, current symbol address/size, original source hash and ROM interval are checked individually for all27. Frozen model sources are selected from actual module registrations, excluding stale unregistered alternate drafts. No same-address overlay/main union is used.

## Physical output-address contracts

The important correction is to local interpretation, with original ABI unchanged: the old second-parameter names `msg`/`x` in these dispatchers/adapters are output addresses, not delta values. Current `EfxTransform_BuildMatrices` supplies `&v` to the point dispatchers and `&m` to the matrix dispatchers. The four dispatchers load descriptor+0xe0 and raw kind+0x9e without changing incoming r1, then call their selected adapter.

All sixteen adapters are exactly nine ARM words. They move runtime r0 to r2, load the bound descriptor, move incoming r1 to r3, move runtime to r1, add descriptor/state offsets, and `bx ip` through a literal target. Point adapters target `Curve_EvaluateAttachedPosition`; matrix adapters target 0202ac50. The full word sequence, target, descriptor offset and state offset are asserted for each adapter in `_rom_validation.json`. These checks establish `positionOut`/`matrixOut`, `transform` and the private pointer field `resource`.

Integer parameter types remain exactly `s32` or `u32` where the original source used an integer placeholder for an address. Raw `u8 *` views, void/nonvoid differences, incomplete prototypes, original tail forwarding and return behavior remain intact. Output names do not promise that every selector path writes output or returns a meaningful status. Raw resource modes remain `mode`; no numeric mode or gameplay category is introduced.

| Adapter family | Point descriptor/state offsets | Matrix descriptor/state offsets |
|---|---|---|
| Attached path | +0xac/+0xfc for both endpoint adapters | +0xac/+0xfc for both adapters |
| Linear path | +0xbc/+0xfc, +0x140/+0x148 | +0xbc/+0xfc, +0x140/+0x148 |
| Three-point path | +0xac/+0xfc, +0x130/+0x148 | +0xac/+0xfc, +0x130/+0x148 |
| Four-point path | +0xac/+0xfc, +0x130/+0x148 | +0xac/+0xfc, +0x130/+0x148 |

These are exact original offsets, not new structures or inferred complete owners. Existing one-field/partial record views and every offset expression are preserved.

## Bounded curve and control-point names

The three relocation helpers receive descriptive descriptor/curve-block and `relocationBase` parameter names. Their actual scalar/vector relocation calls, pointer arithmetic and return advances of0x80/0xac/0x84 remain unchanged. No flags, appended bytes or allocation ownership are classified.

The two control-point generators get `controlPointCurves`, `curvePosition`, `startPoint`, `endPoint`, `positionOut`, and bounded local `basisMatrix`, `axisWeight`, `radius`, `angle`, `trigIndex` names. Actual current callers supply whole curve progress and endpoint vectors. Primary overlay000 implementations show subtraction, rounded Fx12 vector scaling and basis construction. The first scalar curve scales the endpoint difference before adding the start point; the second scales the paired trigonometric plane components; the third supplies the angle in the first generator. The second generator retains its existing caller-supplied `ang` parameter.

The actual ROM lookup window read by `((u16)angle >> 4) * 2` contains4096 signed16 pairs. Cardinal pairs are (0,4096), (4096,0), (0,-4096), (-4096,0); every pair obeys the quarter-turn identity, and maximum squared-norm error from4096² is5043. The window SHA and exact checks are recorded. This supports the local radius/angle roles without naming or claiming ownership of the whole table: configured interior aliases remain possible. No new global bounds or data names are proposed.

The mixed `v40`/`v50` temporaries are left unchanged: they change between endpoint differences, basis vectors, center positions and final points. Original signed products, shifts, truncation, index arithmetic, rounding, units, overflow behavior and field layouts remain identical. No spline formula, physical-time unit or unknown control flag is inferred.

## Two large evaluators: small, macro-safe edits

The position core changes only `a` -> `descriptor`, `self` -> `transform`, the established +0xf0/+0xf6 fields -> `positionWhole`/`contextIndex`, +0x48 cache bit -> `cacheValid`, and two locals loaded directly from the progress/context fields. Current constructor, common updater and attached-state initializer prove these offsets and roles. Macro-bound parameters `m`/`out` remain unchanged.

The matrix sibling changes only its descriptor/runtime parameters, mutable64-byte input/cache prefix parameter -> `attachmentMatrix`, and the established descriptor/progress/context fields. Macro-bound `out` and mixed-unit `loc` stay unchanged. All temporary matrices, volatile trigonometric reads, original0xffff/360 angle conversion, opaque G/P/A fields, unit-property selectors and actor/map/view branch contracts remain untouched. The cache prefix is not a complete state or child owner.

`Curve_EvaluateVector` returns a16-byte vector and has the existing hidden ARM return-buffer argument. Both cores still supply r0 as return-buffer, r1 as descriptor and r2 as whole curve position, while saving their incoming output address from r3. Exact instruction words and call targets prove this. The named position wrapper remains `ldr ip,[pc]; bx ip; literal` to the core. No missing source argument, type, prototype or return value is repaired.

Original partial-output paths, cache-valid writes outside some map guards, empty-bound temporaries, early failures and zeroing only the first0x40 bytes remain unchanged. Unknown cached words +0x40/+0x44 are not renamed; a low-halfword key in another view does not prove the whole-word meaning here.

## Macro, binding, token and layout proof

There are92 changed declaration bindings and325 changed identifier tokens. Separately, the macro audit checks294 existing macro-reference records:168 in the position core and126 in the matrix core. These294 are a subset of the complete AST reference proof, not extra edited tokens or declaration bindings.

For every macro reference the supplemental audit records spelling offset, expansion offset, macro-argument marker, target declaration kind/offset, expression type and target type. Base records translated through identifier-length changes exactly equal proposed records. Every macro definition is byte-identical, and there are zero selected macro-reference edits. This proves the MINIT/TAIL/FIN/ADD bodies and their captured bindings are preserved, instead of relying only on a text check.

Clang targets `armv5te-none-eabi`. The full pre/post declaration lists, types/order, complete `DeclRefExpr`/`MemberExpr` target graphs and written call target/arity/result/callee types are serialized in `_ast_proof.json`. Shadowed locals and field/local namespaces are checked by declaration identity. The macro audit complements this full graph; it does not replace it.

An independent lexical scan includes whitespace, comments, strings/chars, numbers, punctuation and preprocessing tokens. Only selected whole identifiers differ; reverse edits recover every original byte. Every type, padding byte declaration, bit width, array extent, statement, label, operator, literal, cast, pragma and control-flow token remains unchanged. No helper type or export/global identifier is renamed.

The verifier independently reconstructs every unified-diff hunk from immutable base copies, verifies all context/removal lines and exact proposed hashes, then runs `patch --dry-run -p1` on current sources. All27 pass without offsets or rejects. Separate ARM record-layout checks compare every field/bitfield offset, nesting, sizeof and alignment for all27 base/proposed pairs. Exact current/base/proposed hashes and registration/ROM provenance are included. All81 model and197 namespace input snapshots remain byte-identical at this freeze.

## Artifacts and repeat checks

Prefix `efx_curve_locals_02` includes patch/map/manifest/base hashes, immutable base/proposed/source/namespace copies, current partition and stage observations, caller index, unresolved leads, full ROM/model disassembly, ROM/invariant/token audit, full AST proof, macro binding audit, pre-edit briefs and complete artifact hash inventory. The preparation/generation scripts write research artifacts only.

```
PYTHONDONTWRITEBYTECODE=1 python3 build/research/names/naming-pass1/efx_curve_locals_02_verify.py
PYTHONDONTWRITEBYTECODE=1 python3 build/research/names/naming-pass1/efx_curve_locals_02_rom_verify.py
PYTHONDONTWRITEBYTECODE=1 python3 build/research/names/naming-pass1/efx_curve_locals_02_extra_verify.py
```

All three repeat verifiers also pass under the system Python3.9.6; exact commands, script hashes and results are recorded in `_python39_validation.json`.

No production source, config, records, tools or Git state was changed. No production build or subagent was run. The coordinator owns independent review, application and matching/ROM gates. No additional owner expansion is included.
