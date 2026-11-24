# Actor scoped naming pass02

Read-only scoped proposals against baseline2339b5d0 after Script06 global/function names were applied.30 registered C owners reviewed/changed,0 noops;120 declaration bindings renamed across467 identifier-token edits. Exact owner SHA-256 values are authoritative and checked again after generation/verification. No production edits,git operations,compiler code generation or builds. Only build/research artifacts/proposed copies written.

## Evidence discipline and ownership boundaries

Exoskeleton SCAN: Script06 proved physical actor/instance fields,projection cache,list ownership,palette transforms and battle native dispatch. Assumptions requiring verification: copied record+8 is a count;generic vectors carry one coordinate interpretation;C prototypes capture attach/detach arguments and dispatcher return ABI;all tint strengths share units. VERIFY retained copied word+8 as opaque,retained generic V.x/y/z and terrain temporaries,kept incomplete C signatures untouched,and used only proven units. Actual constructors,source/effective getters,proxy consumers,renderer,position updater,sorter,color conversion and native argument readers were reread. No unresolved naming guess accepted.

Coordinated exact30-owner set with name_script_04. Script07 is global discovery only and has no Script06 owner overlap. Checked30 concrete Script07 reserved addresses supplied by investigator plus any live candidates file;zero overlap.10 prior scoped maps normalized through tools/renames.txt have zero owner overlap. Each target has exactly one active registered .c delinks entry;no assembly-selected stale C draft or texture thunk included.

## Actor and embedded render instance

Actor embedded SpriteInstance is0x54bytes at+0x1c. Instance world vector+0x14/+0x16/+0x18 maps actor+0x30/+0x32/+0x34:worldX,height,worldZ. Projected vector+0x20/+0x22/+0x24 maps actor+0x3c/+0x3e/+0x40. Map projection and existing tile getter use horizontal first/third components and vertical second;these are distinct from screen X/Y/depth. Getter/scale/color/alpha stores match actual SpriteAnim_Draw fields and current SpriteInstance_Init neutral defaults. Original signed/unsigned16/32-bit representations stay unchanged.

CopyRenderInstance copies exactly0x54bytes then resets list links at0/4 and assigns self at+c to new instance. List_Append/Remove prove next/prev offsets,and02058bd8 uses instance pointer as List_FindByKey key at+c. Word+8 stays f8 because a count role was not independently established. Bulk-copy B.a[21] remains anonymous. By-unit copy/get wrappers retain their original null preconditions and integer output-pointer representations.

Optional actor.positionSource at+0x70 feeds only effective position queries shown here. Effective render position copies source.projected vector or falls back to embedded projected vector;effective tile getter independently reads source.world vector. Proxy client0207d2a4 copies an instance/installs its pointer,while0207d230 clears source before freeing proxy. Names do not call this replacement drawable animation or transfer ownership. Pt.a/b bulk-copy fields remain anonymous.

## Instance setters and list operations

SpriteInstance_SetScale writes scaleX/scaleY at+0x30/+0x34,neutral0x1000. SetAlpha caps unsigned input31 at+0x3e. SetWorldPosition stores the world vector,SetColor the packed RGB5 field+0x44. UpdateFlags names clearMask/setBits and computes(old&~clearMask)|setBits;setBits is not claimed restricted to the mask and no arbitrary flag categories inferred. InitForProjection clears0x54bytes,seeds prior-world cache-1 and invokes neutral setters. Raw accesses/layout and existing flag masks remain unchanged.

Attach/Detach names only animation parameter. List head is animation+0x150. Original ARM preserves incoming instance r1 into list operation despite one-written-argument C calls/prototypes;two-argument02058bd8 callers corroborate. No missing argument or declaration is added. Default instance-position updater traverses that same list. Its opaque extra c and custom-dispatcher's c remain c;only animation/instance/positionCallback roles are named.

## Projection cache and draw ordering

Instance L view has worldPosition+0x14,previousWorldPosition+0x1a,projectedPosition+0x20,cachedResourceId+0x42,positionCallback+0x4c,callbackData+0x50. Source compares world/cache/resource ID before recalculating and updates caches afterward. Shared projector02092058 uses the verified isometric sums/differences;renderer consumes resulting screen coordinates/depth.

CallbackStatus<0returns;positive callbackStatus sets preserveDepth. Saved depth is captured AFTER callback,then restored after ordinary projection if requested. This names the observed preservation effect without inventing callback categories. Unknown r4 flag,resource-specific cases0x64/0x129,terrain helpers,local struct vectors and f26array remain unchanged. Generic V.y means world height in one vector but screen Y in another,so V.x/y/z are intentionally NOT renamed to world-specific fields. No slope/cell/footprint interpretation added.

Comparator is passed by SpriteAnim_DrawAll to MATH_QSort over animation pointers,so firstAnimSlot/secondAnimSlot are addresses of table elements. It reads first attached instance's projectedDepth,then worldSumDelta=(first.worldX-second.worldX)+(first.worldZ-second.worldZ). Original mutation of first projectedDepth and pointer tie-break remain unchanged;it is not normalized to a pure comparator.

## Color and palette units

Color_Bgr555ToFx32 proves low/middle/high RGB5channels and12fractional bits after conversion. Weighted-gray helper names channel/contribution values Fx12,uses exact0x4c8/0x963/0x1d5coefficients and retains original rounding/clamp. grayLevel has no Fx12suffix because it changes representation from rounded fixed12 to integer. No standard gamma/luminance/colorimetry meaning inferred.

Three renamed channels are passed through function-like macro fxm. Their exact macro-argument spelling locations bind to the same local variable declarations before/after. The macro definition/parameters/body remain byte-for-byte unchanged;three source argument tokens and three expanded DeclRef targets are independently counted. Contributor temporaries t0/t1/t2 in inner block are separate bindings.

PulseTint obtains frameCount from actual getter0204925c,whose body returns gFrameCounter. Source gray shifts the30-period phase;actual sine table samples prove sineFx12. pulseStrength preserves original mask rather than claiming clamp,then pulseStrengthFx12 scales tint channels through existing fixed division. q initially holds gray level then phase offset,and ang changes phase/index representation;both retain original names. Existing output r/g/b and static fxm helper are already meaningful and untouched.

Palette_PulseTint maps exact operation across colorCount. Palette_TintByGrayLevel converts weighted-gray integer to grayFx12,scales tint target channels and calls established Color_BlendFx32Channels with strengthFx12. The four gPaletteColorTransforms callbacks add,subtract,multiply or tint mean-gray channels. Inputs redAmount/Factor/tintRed etc reflect actual arithmetic only;mutable r/g/bl pointers remain meaningful. Multiplication and mean-gray tint use>>5,denominator32,not31. No preset ailment/category meaning added.

## Battle dispatcher and alpha natives

BattleScript_DispatchNative parameters vm/functionId are established by ScriptVm_DispatchNativeFunction and actual115-entry gBattleScriptNativeTable. Negative lookup delegates to fallback020ee244. Existing void-return omission remains untouched;Script06 ARM proof preserves result inr0 through both paths. This is distinct from packed EventScript descriptors/default28builtins.

Actual ARM9 strings at0211dc20/0211dc24 are %d and %d%d. ReadArguments copies those typed-stack words into unit/alpha locals. Getter writes actor primaryalpha+0x5a into private typed-VM view integerResult+0x208;setter invokes exact UnitActor_SetAlpha with originalu8cast. No null guards,unit status meanings,alpha factor substitution or precondition changes.

## Binding,layout and patch proof

Generator parses original/proposed files with Clang armv5te-none-eabi syntax-only AST. Exact ParmVarDecl/VarDecl/FieldDecl IDs select declarations and their DeclRefExpr/MemberExpr uses. Complete pre/post reference graphs include unchanged references;transformed declaration positions,kinds,types/source order match. New declaration names are checked at adjusted offsets. This proves member/parameter namespaces,local shadowing,macro-argument binding and generic L/N/A/V views remain correctly scoped.

Separate lexical scan permits only complete selected identifier-token changes. Whitespace,comments,literals,operators,casts,pragmas,packing/alignment tokens,array bounds,bitfield widths and declaration/member order remain identical. Types and layout inputs therefore remain unchanged. Reversing467 edits reconstructs every original byte.120 counts distinct declaration bindings,not macro expansions or token occurrences.

Independent verifier parses unified patch hunks,reconstructs30 proposals from immutable bases,checks all30 exact base/proposed SHA-256 pairs and performs patch --dry-run with no offsets/rejects. It separately checks one unchanged fxm definition and precisely three selected macro-argument spellings/expanded references;other29files define no macros. No source files are written. No noops in this selection.

## Reviewed owners

| Owner | Bindings | Identifier edits |
|---|---:|---:|
| `UnitActor_GetWorldPosition` | 4 | 10 |
| `UnitActor_CopyRenderInstance` | 5 | 15 |
| `UnitActor_CopyRenderInstanceByUnit` | 2 | 4 |
| `UnitActor_GetRenderInstanceByUnit` | 2 | 5 |
| `UnitActor_GetEffectiveRenderPosition` | 3 | 13 |
| `UnitActor_SetPositionSource` | 2 | 4 |
| `UnitActor_SetPositionSourceByUnit` | 2 | 4 |
| `SpriteAnim_AttachInstance` | 1 | 3 |
| `SpriteAnim_DetachInstance` | 1 | 3 |
| `SpriteInstance_SetScale` | 3 | 7 |
| `SpriteInstance_SetAlpha` | 2 | 6 |
| `SpriteInstance_SetWorldPosition` | 4 | 10 |
| `SpriteInstance_SetColor` | 2 | 4 |
| `SpriteInstance_UpdateFlags` | 5 | 13 |
| `SpriteInstance_InitForProjection` | 1 | 9 |
| `SpriteInstance_UpdateProjectedPosition` | 11 | 120 |
| `SpriteAnim_UpdateInstancePositions` | 2 | 8 |
| `SpriteAnim_DispatchPositionUpdate` | 2 | 6 |
| `SpriteAnim_CompareProjectedDepth` | 11 | 54 |
| `Color_GetWeightedGrayLevel` | 9 | 28 |
| `Color_PulseTint` | 10 | 30 |
| `Palette_PulseTint` | 2 | 4 |
| `Palette_TintByGrayLevel` | 13 | 57 |
| `Color_AddChannels` | 3 | 6 |
| `Color_SubtractChannels` | 3 | 6 |
| `Color_MultiplyChannels` | 3 | 6 |
| `Color_TintGrayChannels` | 4 | 10 |
| `BattleScript_DispatchNative` | 2 | 6 |
| `BattleScriptNative_GetUnitActorAlpha` | 3 | 8 |
| `BattleScriptNative_SetUnitActorAlpha` | 3 | 8 |

The map contains per-binding model evidence. Proposed copies,manifest,generator and independent verifier accompany required patch/map/base_hashes/evidence/token_audit.

## Completion check

All accepted model/unit/snapshot assumptions verified. Opaque copied word,terrain flags/slopes,ambiguous vector/intermediate roles and forwarded arguments retained.30 unique registered C owners,no prior/Script07 overlaps,30immutable hash pairs/patch reconstructions/dry-runs,120bindings and467identifier edits checked. Parent owns final application and ROM gate.

Patch SHA-256: `ebf44e9c6bd564d6cf1736a4e9d5cb63cc1e4a1978540c8e45e447c71e52e642`.
