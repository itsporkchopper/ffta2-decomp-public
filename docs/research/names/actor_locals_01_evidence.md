# Actor scoped naming pass01

Read-only scoped proposals against exact baseline d457ef95 after Script05 names were applied. Coordinator confirms gate10 passed original SHA-1 and main/naming remain exactly at that commit with no integration delta.30 owners reviewed/changed,0 noops;214 declaration bindings renamed across865 identifier tokens. Frozen source SHA-256 values remain authoritative.

Only build/research artifacts and proposed copies written. No production edits,git operations,compiler code generation or builds. All30 paths are the unique registered .c entries in current delinks;no assembly-selected stale C draft or thunk is included.

## Evidence discipline and coordination

Exoskeleton SCAN: Script05 proved common actor command headers and producer/consumer roles,animation queries and linked group ownership,fade callbacks,palette lifecycle and color arithmetic. Initial assumptions requiring verification: command payload members have consistent names across kinds;palette getters return pointers rather than sizes;actor blend weight matches31-based color helpers. VERIFY refuted those broad assumptions. Processor union payloads and mixed fields remain opaque;GetSourcePalette returns byte size and writes pointer bits to out;actor blend denominator32 remains distinct from color-helper denominator31. Actual constructors,full consumer,animation predicates,fade workers,resource/palette consumer and renderer guards were reread before naming. No unverified role accepted.

Coordinated exact30-owner set with name_script_04. Script06 is global discovery only and its60 live candidate rows have zero normalized old/final owner overlap. Current registry normalizes owners in9 prior scoped maps;zero overlaps,including vm_locals01,render,sound,heap and script_locals02. Snapshot/dependency files used as evidence are not claimed as editable owners.

## Command pool,queue and payload boundaries

UnitActor_FindFreeCommand reads manager+0x1170 + index*0x20 for144records;activity is bit0 in flagsu16 at record+0x12. It returns available record without marking it. Append/prepend constructors set flags1 and insert at actor+0xc4. Pool size/stride,active behavior,success/failure behavior and raw offsets are unchanged. Loopi remainsi.

Common command header is kindbyte+0x10,facingbyte+0x11,flagsu16+0x12. Constructor/processor agree on animation kind0,animation wait1,delay5,task6,task wait7 and sound9. No numeric enum or guessed flag-category identifier introduced. In processor actor.commandHead is the actual list node removed through List_Remove after completion;setting flags0 returns that record inactive.

Processor union at+0x14 has mutually different animation ID,delay,task callback,palette accumulator and other roles. All union fields,aliases/macros h14/h16_/b14/f14,and mixed fieldsf18/h1c remain EXACTLY named as before. Unknown actor hda,animation guardb61,opaque queryx,localb/f1 and extractedf40/f80 retain original names. Payload flags are not assigned gameplay semantics. Local commandFlags has three distinct declarations:two oldhh in sibling animation branches,and oldh in pause branch;AST binding checks preserve each lexical scope independently. paused is exactly IsAnimationPaused result,remainingDelay is kind5countdown,task is Task_Create result with userData at task+8,and colorCount is paletteSizeBytes/2 for tint processing.

The animation command constructor's private O view only constructs kind0,so its+0x14 field can specifically be animationId. AnimationWait's+0x14 merely receives0 and stays f14. Sound constructor's private O view is kind9 only:delaySteps+0x14 and soundEffectId+0x16 are proved by consumer countdown and Sound_PlayBattleEffect;original ARM also confirms incoming argument stores. Type representations and exact calls remain unchanged.

QueueAnimation's unclassified parameterf controls a kind2follow-up and stays f. Only manager,actor,animationId,facing,flags,prepend and constructor-proven groupActor are named. Insertion order and follow-up condition remain source-identical. QueueAllAnimationWaits names manager.actors at+0x25a0 and follows actor next links.

## Runtime animation and linked group

Actor+0x74 is animationEntry,whose+0x10 pointer is runtime SpriteAnim. Queries call exact SpriteAnim_IsLooping/Paused/Finished;their flag tests use0x400/0x200/0x80 at animation+0x144. GetAnimationId reads+0x14a,which SpriteAnim_Create stores as animation ID. Missing-animation defaults remain false looping,true paused/finished,and0 ID. Unused I/W fields remain anonymous.

Looping setter names only runtime flags word,animationEntry/animation and looping parameter;it changes the exact0x400 predicate bit. No unit-status flags are named. GroupPaused/Looping names manager+0x25a8 groupActor and+0x25b0 linkedAnimationEntries. Constructor020597e8 allocates pointer array0x14 and five instance records;02058e9c synchronization copies owner's transforms,alpha/color. This proves only linked animation ownership. No selected/giant/weapon/shadow/UI category inferred.

GroupLooping's anonymous slice A.s stays s rather than being named a fabricated group subobject containing its large unrelated prefix. Existing short loopi remains unchanged. GroupLooping local groupActor,animationEntry,animation follow exact pointer transfers,including original integer/pointer representations and volatile flag accesses.

## Fade task protocol and alpha

QueueFade builds kind6 with callback selecting exact RunFadeOutTask versus RunFadeInTask and8-byte context{actor,stepCount},then kind7wait marker. Its local T view represents only task command/marker,so callback+0x14/context+0x18 are truthful there while processor's generic union remains opaque. Processor creates callback task and stores context at task+8. Workers read it through task.context and yield via task+0xc.

Primary actoralpha is byte+0x5a,verified by SetAlpha and renderer02065780. Setter ignores writes when exact lockbit4 at actor+0xf4 is set;SetAlphaLocked modifies that bit. FadeOut temporarily unlocks around its own updates,then zeros alpha,hides actor,clears flags/removes its queue marker and frees context. FadeIn shows actor,updates alpha,sets full31,resumes animation and releases marker/context.

alphaFx12 and alphaStepFx12 carry alpha multiplied4096. Count is stepCount,not an asserted wall-clock/frame unit. FadeIn's original condition tests shifted alphaFx12 against0x1f rather than0x1f000;it remains unchanged. No interpolation normalization or new lock/visibility behavior. Renderer uses secondary factor alone for existing guarded modes or factor*primaryAlpha/31 and exits for nonpositive effective alpha. Those unknown mode/actorflag names remain unmodified.

## Palette source,working buffer and renderer binding

Actor paletteBuffer+0xe4,sourcePalette+0xe8,paletteSizeBytesu16+0xec are established together by SpriteAnim_GetPaletteData,source getter,preparation/reset and transfer consumers. SpriteAnim_GetPaletteData returns byte size and writes source pointer into outputu32. GetSourcePalette calls it through manager sprite-manager pointer+0x25a4/current animation,and falls back to cached source/size. Thus paletteDataOut contains pointer bits and return paletteSizeBytes is NOT a pointer. All originalu32/raw-pointer representations remain intact.

PreparePaletteBuffer creates working allocation when missing,records source changes and refreshes its bind. Opaque Unit property8mask0x20 helper chk and actorf4flag0x40 are unchanged;no category or dirty/ownership interpretation invented. Meaningful ret remains ret. paletteData is a copied source pointer value passed unchanged as original extra allocator argument;the wrong-looking Mem_AllocHeap6 prototype is not corrected.

BindPaletteOverride writes paletteBuffer into runtime animation.paletteOverride at+0x14c,marks the original anonymous O.da bit and invalidates cached uploads. SpriteAnim_Update passes this pointer to eligible layer updates;SpriteAnimLayer_Update uses nonzero override as upload source while retaining all original layer/disabled-update restrictions. Binding does not promise an immediate GPU transfer. PollPaletteReady treats disabled updates as ready and otherwise polls preparation.

ResetPaletteBuffer copies exactly paletteSizeBytes from source to working buffer or calls full Palette_Desaturate when originald8==1. d8 remains anonymous;no ailment meaning inferred. Color count is bytes/2. No color-data copies,flags,conditions or returned statuses changed.

## Palette transform versus color blend units

UnitActor_BlendPalette has working/source pointers and paletteSizeBytes in its narrow O view. It extracts RGB5 color channels,uses unchanged mode to select callback from original table,and interpolates original channels toward callback-modified values. transformColor describes that actual callback;its table and mode categories remain anonymous because Script06 owns their separate discovery. sourceRed/Green/Blue preserve pre-callback channels,colorRed/Green/Blue are supplied callback inputs. Existing r/g/b/i/mode remain meaningful and unchanged.

Actor palette blend computes(source + ((blendWeight*(transformed-source))>>5)),so its denominator is32. No claim31 means exact transformed endpoint. This differs from Color_BlendBgr555 and Color_BlendFx32Channels,which divide by0x1f000 in fixed12. Their strength denominators and all original clamps remain unchanged.

Color_Bgr555ToFx32 establishes packed channel order:low5red,next5green,next5blue,and12fractional bits for unpacked values. BlendBgr555 start/end channel variables become startRedFx12/etc;strength initially integer then shifts12 in place,so name avoids claiming one representation for all uses. Meaningful r/g/b and static fxm helper/operands remain unchanged.

BlendFx32Channels output pointers and start/end fixed12channels plus strengthFx12 are explicit. Palette_AddTint converts tint to fixed12,builds saturated additive targetRed/Green/BlueFx12,then blends source toward that target. Source green/blue temporaries preserve exact values through argument passing. dst/src/tint and loopi retain their existing meaningful names. Original unsigned long count and all rounding expressions/casts preserved. No standardized colorimetry,luminance or alpha-bit semantics inferred.

## By-unit wrappers

GetAlphaByUnit and GetColorByUnit resolve unit through Battle_GetContext()+0x9db8 actual actor manager,then read established alpha or invoke color getter. Missing actor defaults0/white0x7fff remain unchanged;lock handling remains delegated. BlendPaletteByUnit's actual incoming order is unit,mode,color,blendWeight and called order actor,color,blendWeight,mode. Source and Script05 ARM evidence agree;the scoped names preserve that rearrangement with no signature change.

## Binding,registration and mechanical proof

All30 owners have exactly one registered delinks entry matching their .c path. No .s-selected draft is patched and the register-preserving palette binder thunk is excluded. Registration audit is recorded per owner. Old names in9 prior scoped maps are normalized through current registry before overlap checks;Script06 candidate old/final names were checked too.

Generator uses Clang armv5te-none-eabi syntax-only AST,selecting exact ParmVarDecl/VarDecl/FieldDecl IDs and only their DeclRefExpr/MemberExpr references. Complete before/after reference graphs include unchanged references and compare transformed declaration positions,kinds,types/source order. Proposed declaration names are checked at adjusted offsets. Member/parameter namespaces,sibling local commandFlags,unchanged helper parameters namedn and multiple O/N/T views remain independently bound.

Processor's four payload macros are byte-for-byte unchanged. No selected identifier spelling is macro-expanded;pre/post expanded reference graphs still include their unchanged union-member targets. Other29files define no macros. Helper chk and fxm definitions remain unchanged. No union shape,field order,bitfield,array extent,padding,type,prototype,cast or control flow altered.

Independent lexical scan checks every token including whitespace,comments,literals,operators,pragmas and preprocessor lines. Only selected complete identifier tokens differ. Reversing865 edits reconstructs each original byte.214 counts distinct declaration bindings,not expanded references or token occurrences.

Verifier independently parses/reconstructs all30 changed files from unified patch hunks,checks30 exact base/proposed SHA-256 pairs,and runs patch --dry-run with no offsets/rejects. No source file is written by generator/verifier. There are no noops in this selection.

## Reviewed owners

| Owner | Bindings | Identifier edits |
|---|---:|---:|
| `UnitActor_FindFreeCommand` | 1 | 3 |
| `UnitActor_PrependCommand` | 4 | 11 |
| `UnitActor_ProcessCommandQueue` | 19 | 168 |
| `UnitActor_QueueAnimationCommand` | 11 | 25 |
| `UnitActor_QueueAnimationWait` | 8 | 22 |
| `UnitActor_QueueAllAnimationWaits` | 3 | 10 |
| `UnitActor_QueueAnimation` | 7 | 33 |
| `UnitActor_QueueSoundEffect` | 10 | 26 |
| `UnitActor_IsAnimationLooping` | 3 | 8 |
| `UnitActor_IsAnimationPaused` | 3 | 8 |
| `UnitActor_IsAnimationFinished` | 3 | 8 |
| `UnitActor_GetAnimationId` | 3 | 8 |
| `UnitActor_SetAnimationLooping` | 5 | 16 |
| `UnitActorManager_SetAnimationGroupPaused` | 5 | 16 |
| `UnitActorManager_SetAnimationGroupLooping` | 9 | 25 |
| `UnitActor_QueueFade` | 13 | 41 |
| `UnitActor_RunFadeOutTask` | 11 | 63 |
| `UnitActor_RunFadeInTask` | 11 | 58 |
| `UnitActor_GetSourcePalette` | 8 | 26 |
| `UnitActor_BindPaletteOverride` | 5 | 17 |
| `UnitActor_PreparePaletteBuffer` | 8 | 44 |
| `UnitActor_PollPaletteReady` | 2 | 5 |
| `UnitActor_ResetPaletteBuffer` | 5 | 19 |
| `UnitActor_BlendPalette` | 15 | 55 |
| `Color_BlendBgr555` | 9 | 31 |
| `Color_BlendFx32Channels` | 10 | 37 |
| `Palette_AddTint` | 14 | 61 |
| `UnitActor_GetAlphaByUnit` | 2 | 5 |
| `UnitActor_GetColorByUnit` | 2 | 5 |
| `UnitActor_BlendPaletteByUnit` | 5 | 11 |

Map includes per-binding model evidence. Proposed copies,manifest,generator and independent verifier are saved alongside requested artifacts.

## Completion check

All snapshot/model/unit assumptions resolved;ambiguous command payloads,unitflags,group categories,callback modes and helper predicates retained.30 unique registered C owners,zero prior/Script06 owner overlaps,30 immutable hash pairs/patch reconstructions/dry-runs,214 bindings and865 identifier edits verified. Coordinator confirms exact d457ef95 baseline after gate10.

Patch SHA-256: `c30659bb52381acb64afc0ba2ea59a1f75387b320c3bd14477f5e74819c62c55`.
