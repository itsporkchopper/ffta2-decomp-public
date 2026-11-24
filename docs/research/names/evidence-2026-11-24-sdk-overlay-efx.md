# SDK member views, overlay operations and EFX local naming

Seventeenth checkpoint:40 verified symbol names and133 scoped EFX bindings.
The28 padded resource-string proposals remain explicit drops:zero-valued
alignment gaps alone do not prove storage ownership. All previous decisions
are retained byte-for-byte. Types,layout,declarations,expressions and control
flow remain unchanged. No previous canonical drop is resolved by this group.

## SDK member-view evidence

# SDK14: eight exact strided member views

`sdk_extra_14_out.tsv` contains **eight accepted descriptive data aliases, 0 keep / 8 fix / 0 drop**, with SHA256 `52da7a16a594b3782e4d541a0778f318640e94fc3b4e72f5a80e19fb465260ba`. No new API/function identity or whole ambiguous storage owner is claimed. No source/config/tool/doc mutation, Git operation, dsd invocation or build was performed.

These names describe the existing C access representations: an extern array is based at a particular member, and indexing moves by the **containing record's stride**, selecting that same member in each parent record. The names deliberately end in **View**. They do not describe independent homogeneous arrays, and their raw automatic dsd symbol intervals are **not** claimed as allocated ownership. Every selected field, width, stride, index domain and containing owner is proved by the primary definitions and actual registered code. This is the specific semantic naming gap previously deferred in SDK state/SDK13 research, not a new inference that unknown surrounding bytes belong to the first scalar.

## Primary and actual source proof

Twelve primary NitroSDK/NitroSystem snapshots and URLs/hashes are in `sdk_extra_14_reference/sdk_manifest.json`. They include IRQ record definitions/table/callbacks, PM record/header/FIFO decoder, NNS player declarations/setters/initializer and texture-load table/hardware maps. Every cached snapshot was rehashed. The pinned dsd source investigation is separate below.

`sdk_extra_14_models.json` gives native ARM32 models and **every addressed field range** for the eight views. `sdk_extra_14_candidates.json` includes all configured symbols in each parent range, raw next-label extents, aliases at start/end and explicit limits on ownership. `sdk_extra_14_callers.json` / `primary_definitions.json` preserve exact source expressions and primary declaration/use lines. Nineteen registered source consumers/model dependencies are hashed in the snapshot; unchanged types, expressions and existing view construction are retained.

| Existing label / proposed name | Primary parent and actual selected member |
|---|---|
| `data_0211e940` → `gOsIrqCallbackEnableView` | `OSi_IrqCallbackInfo[8].enable`: field offset4,width4,stride12. Shared callback reads `view[index].v` and disables the corresponding IRQ only for a zero enable value. |
| `data_0211e944` → `gOsIrqCallbackArgumentView` | Same table's `arg`: offset8,width4,stride12. Shared callback passes the selected value into the saved function. |
| `data_02120a50` → `gPowerRegisterOutputBufferView` | `PMi_RegisterBuffer[5].buffer`: offset4,width4,stride8. FIFO command0x70..0x74 maps exactly to index0..4, stores through this pointer and sets the flag in the same indexed record. |
| `data_0212423c` → `gNnsPlayerPlayableSequenceCountView` | `sPlayer[32].playableSeqCount`: offset24,width4,stride36. Actual setter takes player index then count, truncates the supplied count to u16 and stores the resulting word, matching primary. |
| `data_02124240` → `gNnsPlayerAllocatableChannelMaskView` | Same players' `allocChBitFlag`: offset28,width4,stride36. Actual setter stores the supplied channel mask into this exact indexed field. |
| `data_02118888` → `gGxTextureFirstBankPageBaseView` | `sTexStartAddrTable[16].blk1`: offset0,width2,stride6. Actual begin-load multiplies the selected page base by4096. |
| `data_0211888a` → `gGxTextureSecondBankPageBaseView` | Same texture records' `blk2`: offset2,width2,stride6; actual code shifts twelve to form the second LCDC block base. |
| `data_0211888c` → `gGxTextureFirstBlockPageCountView` | Same texture records' `szBlk1`: offset4,width2,stride6. This is a page **count**, shifted twelve to form the first block's byte size. |

## Full parent extents and named/interior boundaries

**IRQ:** primary [interrupt.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/interrupt.h) defines `(func,enable,arg)` as three ARM words. ARM9 has eight records; primary [os_irqTable.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqTable.c) and the actual eight DMA/timer wrappers establish indices0..7. The already named owner is `[0x0211e93c,0x0211e99c)` =96 bytes. The enable and argument fields form two noncontiguous sets of eight four-byte ranges. They cross the already named timer-tail alias at `0x0211e96c`; the full named+anonymous model accounts for that boundary. This does not turn either view into a contiguous array of flags/arguments. Unreferenced timer-tail member labels remain deferred rather than inventing their intended source view.

**Power registers:** primary `PMData16` is u16 flag,u16 padding,pointer buffer, size8. `PMIC_REG_NUMS=5` is in the original [pm_common.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/spi/common/pm_common.h). Actual `PMi_CommonCallback` proves both member correspondence and domain5 independently. Existing `gPowerRegisterResults` covers `[0x02120a4c,0x02120a74)` =40 bytes. The new view selects only the pointer field at+4 in each record, not five adjacent pointers. All records end before the following RTC control unit.

**NNS player correction:** primary [player.h](https://github.com/ntrtwl/NitroSystem/blob/main/include/nnsys/snd/player.h) explicitly defines **NNS_SND_PLAYER_NUM32**. `NNSSndPlayer` contains two12-byte lists, two u32 fields at24/28, then volume/padding, giving **36 bytes**. Actual `NNSi_SndPlayerInit` loops32 times with stride36 and the setters use the same stride. An old unresolved note's16x72 model was wrong despite the coincident1152-byte total. No accepted owner name depends on it. The real array is `[0x02124224,0x021246a4)`; **four unknown bytes** remain before the next independent unit at `0x021246a8`. Both proposed field views address only fields inside the proven32*36 parent. This pass neither names the entire1156-byte automatic group as that array nor invents a role for the final four bytes. The whole-owner rename remains deferred pending a supported bounded-metadata route.

**Texture table:** primary [gx_load3d.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c) explicitly gives sixteen three-u16 records. All **96 bytes** of `[0x02118888,0x021188e8)` match its hardware-derived initializer exactly, including the alternate-block cases. Actual `GX_BeginLoadTex` independently uses three based views with stride6. Each candidate names the selected member view only. The larger348-byte automatic interval beginning at the third member includes92 bytes of this parent and256 further bytes whose ownership is not assigned here. Nothing after the proven table is designated padding or included in its ownership.

## Bounds, history and validation

The audit reads all **9,945 symbols in21 config files**, including named neighbors/interior aliases. Unlike a new allocation claim, a strided view has an explicit set of member ranges within a separately proved parent; those ranges are preserved individually rather than replacing the raw automatic interval with a fabricated contiguous array size. Source expressions and ABI remain untouched.

Canonical decisions, the current registry and **4,937 accepted research/queued rows** have no conflicting overlap. No canonical prior-drop decision is reversed. Eight earlier research deferrals now have accurate View names supported by complete primary member/count/stride proof; `sdk_extra_14_strengthened_deferrals.json` distinguishes this from whole-allocation proof. Current naming-tree rename validation reports **8 valid,0 refused**, with no source/object filename moves or portable path occupancy changes. Nineteen current registered consumer/model sources remain stable.

`sdk_extra_14_unresolved.tsv` retains46 data leads and two function stubs. Examples include known four-byte CARD state in a32-byte automatic interval, a12-byte heap list in36 bytes, shorter literals plus unidentified tails, incomplete RTC/capture units and the NNS parent array's unknown tail. No scalar-only name is used for those ambiguous whole intervals.

## Bounded alias feasibility

`sdk_extra_14_bounded_alias_feasibility.md` contains the read-only pinned-tool review. Project setup pins **dsd v0.12.1**;11 exact primary schema/delinker/apply files are cached and hashed. dsd supports bounded initialized data via `data(word)` / `data(byte[N])` and BSS via `bss(size=0xN)`. Existing project data/BSS entries are all automatically sized, and no same-address group exists within one module. Equal-address rows can be parsed, but uniqueness-dependent operations, relocation symbol-ID selection and automatic sizes prevent treating them as an automatically safe alias mechanism.

A future safe route can bound the existing canonical object and retain unknown bytes under anonymous storage/boundaries, with complete relocation/section checks. Two project helper gaps must be accounted for: `match._load_symbols` ignores typed data extents, and `asmsrc.symbol_expr` treats all data/BSS as unbounded even with an explicit size. A research-only Python fixture confirms both; no dsd or build is run. This task only reports the schema/invariants, current behavior and a reviewable future route. It does not implement it or use it to justify an ambiguous allocation name.

## Overlay behavior and resource ownership

# Script12: WorldMap and Auction naming evidence

Frozen stable namespace **c5d26769**. **60 reviewed rows:32 accepted names (27 functions and5 exact-NUL resource strings),28 deferred padded intervals**. TSV SHA-256 `79f447f99ac7851203def34fdb30c2d90b1646aaef0aac6f090babfe9c117f95`. No production edits, git mutations or builds. No previous canonical-drop resolution.

`script_extra_12_validation.json` freezes400 source dependencies and45 accepted-queue checks. `script_extra_12_disasm.txt` contains every proposed function from the original ROM; `script_extra_12_supporting_disasm.txt` contains lifecycle/loader/allocator/model proofs. `script_extra_12_rom_validation.json` records88 decoded relocation words within proposed functions and all reviewed data intervals, with acceptance decisions. `script_extra_12_resource_loads.json` records33 actual PC-relative LDRs and the subsequent actual loader/constructor call. `script_extra_12_callback_audit.json` distinguishes five installed task callbacks from one direct tail-call adapter. Source callers and exact line excerpts are in `script_extra_12_callers.json`.

## Original-ROM and module provenance

Extracted overlay metadata `extract/usa/arm9_overlays/overlays.yaml` gives both overlays base0x02132fc0; overlay3 code49376/BSS32 bytes and overlay4 code45312/BSS32 bytes. The reference `build/arm9_ov003.bin` and `build/arm9_ov004.bin` equal their respective original extracted binaries byte-for-byte. Same-address functions from the other overlay are never interchangeable. Each original load word equals its module-qualified relocation target; each ARM branch displacement within a proposed owner decodes to its recorded relocation target. No matching/build result is inferred from names.

## Callback registration and actual ABI

- **WorldMap_UpdateEffectTransformsAndTextPosition** (ov003, task post callback): WorldMap_Init:0x021383e8 loads r1,0x021383f0 calls Task_SetPostCallback with task in r0; shared setter writes task+0x48.
- **WorldMap_ChangeMusicTask** (ov003, task entry): WorldMap_StartMusicChange:0x0213ebe4 loads r1 and0x0213ec00 calls Task_Create(6,callback,0x400,0xa3); result stored context+0x1b8.
- **Auction_UpdateSpriteSystemTask** (ov004, task entry): Auction_InitSpriteSystemTask:0x02133574 loads r1 and0x02133588 calls Task_Create(6,callback,0,0xa7); task+8 receives sprite-system base.
- **Auction_DrawSpriteSystemTask** (ov004, task entry): Auction_InitSpriteSystemTask:0x02133598 loads r1 and0x021335a4 calls Task_Create(6,callback,0,0xae); task+8 receives sprite-system base.
- **Auction_InitSpriteSystemTask** (ov004, task entry): Auction_CreateSpriteSystem:0x02133624 loads r1 and0x02133634 calls Task_Create(6,callback,0x1000,0xa7); task+8 receives allocation.
- **Auction_DrawSpriteAnimations** (ov004, tail-call adapter target): Auction_DrawSpriteSystemTask:0x021334f0 loads task+8, adds0x3dec and tail-branches via ip at0x02133500. This literal is a direct tail-call target, not another task callback.

Auction_InitSpriteSystemTask passes(cache,task,primary allocator,fallback allocator,read allocator) to SpriteResource_InitCacheBlocking: r0/r1/r2/r3 plus fifth stack argument. The original literals021335d4/5d8/5d0 identify02132fc0/02132fe0/02133008 respectively. The three wrappers tail-return the Mem_AllocFromHeap pointer in r0 despite void C drafts. Primary uses heap6,absolute size,alignment4,option0; fallback uses heap5,absolute size,alignment4 and a sign-selected option; read uses heap5,absolute size,alignment4,option0. Names do not interpret that option. Calls at02133610 and0213361c prove the create routine consumes the returned allocation. Heap13/14 alloc callbacks tail-forward input size in r1; their variadic free adapters spill r0-r3 and pass a pointer to the saved first argument to Heap_FreeById. None of these drafts is rewritten or renamed in this pass.

Auction_DrawSpriteAnimations receives the animation manager itself, not the outer system. Its SpriteAnim_Draw call021334d8 forwards r0=node,r1=0,r2=0,r3=manager+0x5fb4 and stack(0,0,1). The task adapter supplies system+0x3dec. Sprite context pool is8 entries of0x9c with use/reference counter+8; the finder does not mark or zero. Creation performs initialization and active-list insertion; release decrements once and may early-return when positive. DestroySpriteSystem retains this single-release traversal rather than claiming forced destruction of retained contexts.

WorldMap_ReleaseEffectSlot loads the handle from slot+0x10 into r0 at021371f4 before calling Efx_RequestHandleRelease021371f8, then clears the active halfword. EFX release remains asynchronous. Auction_UnregisterInputHitRects passes main-state+0x8dac; func_ov004_0213d1d0 initializes/adds/registers that identical block, and Auction_Main queries it for touch input.

## Arithmetic and state quirks

WorldMap_BlendPalette has five arguments: pointers r0/r1/r2, unsigned weight r3, signed byte count at entry stack. The loop count is signed byteCount/2 with truncation toward zero. For each BGR555 channel it computes the low32-bit unsigned weighted sum using weight and256-weight, shifts logically8, then clamps to31. There is no rounding addition. Bit15 comes exclusively from the second palette. Callers blend64-byte palettes with weights0..256 and upload them; the name makes no assumptions about out-of-range weights.

WorldMap_GetScrollBounds unions signed rectangles1..20 only when opaque predicate func_020cad30 returns1, applies margins48/208 horizontally and48/128 vertically, clips against stored dimensions and writes four outputs shifted12. Empty selection leaves four zero outputs. No eligible-region category is named. The same offset fields are subtracted by map rendering/text positioning; step0x2000 is two pixels in this FX12 domain. Step clamps each axis and returns true only when both targets are reached.

WorldMap_UpdateEffectTransformsAndTextPosition covers all side effects rather than only matrices: synchronizes one handle selector, updates each active effect handle and rebuilds its0x30-byte matrix, then moves/clamps an optional text object. Coordinate modes0/1/2 remain unnamed: mode0 converts coordinate differences to F32, multiplies by F32 zoom and truncates back to integer; mode1 multiplies low32-bit signed differences by its coefficient then divides by4096 toward zero; mode2 uses stored coordinates. Final translation is x/100,-(y+offset)/100,-depth. Scale is(sign*storedScale,storedScale,4096) into FX12 matrix API. Text offset divisions by4096 also truncate toward zero; they are not arithmetic right shifts for negative values. No guessed camera/terrain/angle semantics.

Music fade/unload yields requested duration only when a player exists. Load/start loads requested MIDI only when the stored player is absent; otherwise it restarts the existing player. ChangeMusicTask fades for30, selects MIDI0x26/0x24 from an opaque byte, starts it, kills itself and clears its handle. Completion tests only that task handle. Sprite-system ready pointer is published at021335c4 after cache/manager/callback/task setup, not when allocation begins. Queue-empty tests the command-list pointer only, and does not promise sprite-animation completion.

## Accepted function proofs

### WorldMap_BlendPalette

`func_ov003_02134b0c` — For byteCount/2 BGR555 entries, blend each 5-bit channel with weights 256-weight and weight, unsigned >>8, clamp31; retain bit15 from second palette. Transition caller uploads three 64-byte palettes.

ABI: r0 first palette,r1 second,r2 destination,r3 unsigned weight; fifth argument stack is byte count; no rounding addition.

### WorldMap_GetScrollBounds

`func_ov003_02134c18` — Union rectangles1..20 selected by opaque predicate==1; apply viewport margins, clip to stored dimensions, return four bounds shifted12. Empty selection yields zero bounds.

ABI: Four output pointers r0-r3; predicate and rectangle categories unnamed.

### WorldMap_ClampScrollOffset

`func_ov003_02134d80` — Get four scroll bounds and clamp the two current offsets independently. Render callbacks subtract the same offsets from map positions.

ABI: No parameters; no returned-value claim.

### WorldMap_StepScrollOffset

`func_ov003_02134dfc` — Move each current scroll offset toward its target by0x2000, clamp without overshoot; return1 only if both reached. Callers yield until1.

ABI: r0 x target,r1 y target in FX12 position domain; r0 result BOOL; step2 pixels per invocation.

### WorldMap_FadeOutAndUnloadMusic

`func_ov003_02136d40` — If player exists, fade to volume0 over requested duration, yield that duration, unload archive and clear stored player.

ABI: r0 task,r1 duration; no yield when player absent.

### WorldMap_LoadAndStartMusic

`func_ov003_02136da8` — When no player, load requested MIDI and yield until archive ready; start stored player at0. Existing player is restarted without replacing MIDI.

ABI: r0 task,r1 MIDI ID; no claim always replaces currently loaded music.

### WorldMap_AllocateEffectSlot

`func_ov003_02137158` — Find inactive slot in32-entry stride0x58 effect pool; mark active, initialize rendering defaults, return slot or null. Init feeds slot matrix and color fields to Efx creation.

ABI: No arguments; r0 slot pointer; only written defaults named, untouched bytes preserved.

### WorldMap_ReleaseEffectSlot

`func_ov003_021371ec` — Forward slot+0x10 handle to Efx_RequestHandleRelease and clear slot active halfword.

ABI: r0 slot pointer; deferred EFX release semantics retained.

### WorldMap_UpdateEffectTransformsAndTextPosition

`func_ov003_021372b8` — WorldMap_Init registers task postcallback; update active effect matrices with selected coordinate transform and scale, update handle state; position text with scroll subtraction and horizontal clamps.

ABI: No parameters; coordinate mode numbers remain opaque; translation divides by100, scale FX12, text scroll signed division4096 truncates toward zero, including negative inputs.

### WorldMap_ReleaseListedEffects

`func_ov003_021377d0` — Walk stored effect-slot pointers up to stored count, release each and null list entries, then reset count. WorldMap_Exit and transitions invoke it.

ABI: No arguments; bounded list count is stored value, no new category label.

### WorldMap_ChangeMusicTask

`func_ov003_0213eb88` — Fade/unload current player over30, load/start MIDI0x26 or0x24 selected by stored opaque byte, kill self and clear task handle.

ABI: r0 task; selector meanings unnamed.

### WorldMap_StartMusicChange

`func_ov003_0213ebdc` — Store caller byte and create music-change task with heap6,stack0x400,priority0xa3; save handle.

ABI: r0 selector byte; opaque choice values preserved.

### WorldMap_IsMusicChangeComplete

`func_ov003_0213ec1c` — Return whether saved music-change task handle is zero; task clears it only after music replacement.

ABI: No arguments; r0 BOOL; task completion, not generic file completion.

### Auction_ProcessSpriteCommandQueue

`func_ov004_02133388` — Walk context command list; dispatch animation command or wait on current animation; stop on pending operation, otherwise clear used and remove command.

ABI: r0 sprite-system base,r1 sprite context; command kinds0/1 proved only by execution branches; raw animation flags untouched.

### Auction_ProcessSpriteCommandQueues

`func_ov004_02133440` — Walk sprite-system active-context list and call command-queue processor for every node.

ABI: r0 sprite-system base.

### Auction_UpdateSpriteSystemTask

`func_ov004_02133470` — Task data points to sprite system; process command queues, purge unused resource graphics, update resource loads and all sprite animations.

ABI: r0 task; data pointer task+8; animation manager base+0x3dec.

### Auction_DrawSpriteAnimations

`func_ov004_021334a0` — Traverse animation manager list and call SpriteAnim_Draw for each with stored draw parameter and literal defaults.

ABI: r0 animation manager, not outer sprite-system base; seven draw arguments include three stack words.

### Auction_DrawSpriteSystemTask

`func_ov004_021334f0` — Task adapter passes task+8 system pointer plus0x3dec to animation-list draw routine.

ABI: r0 task; no extra callback parameters assumed.

### Auction_InitSpriteSystemTask

`func_ov004_02133508` — Initialize resource cache with three concrete allocation callbacks and sprite manager; install heap alloc/free callbacks, create update/draw tasks and set task data; publish global ready pointer last.

ABI: r0 task with allocated base at+8; resource/cache callback ABIs checked in ROM; return value not claimed.

### Auction_CreateSpriteSystem

`func_ov004_021335fc` — Clear ready pointer, allocate0xa4e4 bytes, zero whole allocation and create initialization task with allocation stored task+8.

ABI: No arguments; async initialization. Allocator C draft void return is incomplete: ROM consumes r0 pointer.

### Auction_IsSpriteSystemReady

`func_ov004_0213364c` — Compare published sprite-system pointer with zero; Auction_Main waits before use.

ABI: No arguments; r0 BOOL; pointer published by initialization task.

### Auction_DestroySpriteSystem

`func_ov004_02133668` — If initialized, release all active contexts, free sprite manager and cache, kill update/draw tasks, free allocation and clear published pointer.

ABI: No arguments; reference-counted context releases retain existing behavior.

### Auction_FindFreeSpriteContext

`func_ov004_02133704` — Scan8 stride0x9c sprite contexts at base+0x9ff8; first zero reference/use counter at+8 returned without marking, else null. Create helper initializes then registers it.

ABI: r0 sprite-system base;r0 result context pointer. Search does not allocate or claim slot.

### Auction_CreateSpriteContext

`func_ov004_0213374c` — Find free sprite context, zero0x9c, increment reference count, set self pointer/render defaults and bank field, then prepend active list; return context/null.

ABI: r0 bank/resource selector forwarded SpriteAnim_Create,r1 byte copied sprite field0x5b; second role left unnamed beyond render parameter.

### Auction_ReleaseSpriteContext

`func_ov004_021337f0` — Decrement context refcount; if still positive return, otherwise unlink, clear/remove queued commands and release/remove all cached sprite animations.

ABI: r0 context; follows global sprite system for manager, deferred no invented ownership semantics.

### Auction_UnregisterInputHitRects

`func_ov004_0213d264` — Pass auction main-state pointer+0x8dac to HitRects_Unregister; initializer and input loop use same hitrect block.

ABI: No arguments; one pointer argument in r0 to shared API.

### Auction_IsSpriteCommandQueueEmpty

`func_ov004_02133978` — Return whether context command-list pointer is null; queue processor and queue append helpers use same pointer.

ABI: r0 sprite context;r0 BOOL; does not test animation completion.

## Resource globals: logical length versus configured interval

Only five accepted intervals are exactly their NUL-terminated logical string lengths. Twenty-eight other configured intervals contain1..3 trailing zero bytes whose ownership is unproved; their proposals are deferred. Alignment rounding and absence of interior references do not establish backing storage ownership. Bounds use every named and anonymous configured symbol in the same overlay. All33 reviewed logical strings have an actual ROM pointer load and loader/constructor consumer. Only five exact-NUL intervals are accepted. Texture keys enter UiTexture_GetOrLoad in r1, layouts enter UiLayout_Load in r0; node_gra_tex and line_tex enter func_020a4120 in r2, whose implementation finds/creates UiTexture by that name. auc_sys is stored as the resource name in a parameter block before func_020a477c formats its DSL resource path; it remains a generic ResourceName, not an invented texture/layout kind. Literal spelling such as Eria_Weather and win_misk is retained without invented meaning.

| Decision | Proposed/deferred name | ROM literal | Logical length including NUL | Configured interval | Unclassified tail |
|---|---|---|---|---|---|
| defer | gWorldMapNodeGraTextureName | `node_gra_tex` | 13 | 0x213ee5c..0x213ee6c (16) | 3 |
| defer | gWorldMapWinSys1TextureName | `win_sys_1` | 10 | 0x213ee6c..0x213ee78 (12) | 2 |
| defer | gWorldMapWinSys2TextureName | `win_sys_2` | 10 | 0x213ee78..0x213ee84 (12) | 2 |
| defer | gWorldMapWinSys3TextureName | `win_sys_3` | 10 | 0x213ee84..0x213ee90 (12) | 2 |
| defer | gWorldMapWinMiskTextureName | `win_misk` | 9 | 0x213ee90..0x213ee9c (12) | 3 |
| defer | gWorldMapWinEventTextureName | `win_event` | 10 | 0x213ee9c..0x213eea8 (12) | 2 |
| defer | gWorldMapComFigureTextureName | `com_figure` | 11 | 0x213eea8..0x213eeb4 (12) | 1 |
| defer | gWorldMapComSignalTextureName | `com_signal` | 11 | 0x213eeb4..0x213eec0 (12) | 1 |
| defer | gWorldMapWinTitleTextureName | `win_title` | 10 | 0x213eec0..0x213eecc (12) | 2 |
| defer | gWorldMapUnderTextureName | `Map_under` | 10 | 0x213eecc..0x213eed8 (12) | 2 |
| defer | gWorldMapWorldGraTextureName | `World_gra` | 10 | 0x213eed8..0x213eee4 (12) | 2 |
| defer | gWorldMapWorldWinTextureName | `World_win` | 10 | 0x213eee4..0x213eef0 (12) | 2 |
| accept | gWorldMapWeatherWinTextureName | `Weather_win` | 12 | 0x213eef0..0x213eefc (12) | 0 |
| defer | gWorldMapEriaWeatherTextureName | `Eria_Weather` | 13 | 0x213eefc..0x213ef0c (16) | 3 |
| defer | gWorldMapWorldGraLayoutName | `World_gra` | 10 | 0x213ef0c..0x213ef18 (12) | 2 |
| defer | gWorldMapHelpLayoutName | `help` | 5 | 0x213ef18..0x213ef20 (8) | 3 |
| defer | gWorldMapLineTextureName | `line_tex` | 9 | 0x213f008..0x213f014 (12) | 3 |
| defer | gAuctionWinSys1TextureName | `win_sys_1` | 10 | 0x213df74..0x213df80 (12) | 2 |
| defer | gAuctionWinSys3TextureName | `win_sys_3` | 10 | 0x213df80..0x213df8c (12) | 2 |
| defer | gAuctionWinSys2TextureName | `win_sys_2` | 10 | 0x213df8c..0x213df98 (12) | 2 |
| defer | gAuctionWinMiskTextureName | `win_misk` | 9 | 0x213df98..0x213dfa4 (12) | 3 |
| defer | gAuctionWinTitleTextureName | `win_title` | 10 | 0x213dfa4..0x213dfb0 (12) | 2 |
| defer | gAuctionComSignalTextureName | `com_signal` | 11 | 0x213dfb0..0x213dfbc (12) | 1 |
| defer | gAuctionComFigureTextureName | `com_figure` | 11 | 0x213dfbc..0x213dfc8 (12) | 1 |
| defer | gAuctionFoundationTextureName | `auc_foundation` | 15 | 0x213dfc8..0x213dfd8 (16) | 1 |
| accept | gAuctionMiniWorldBackTextureName | `mini_world_back` | 16 | 0x213dfd8..0x213dfe8 (16) | 0 |
| defer | gAuctionMiniWorldGraTextureName | `mini_world_gra` | 15 | 0x213dfe8..0x213dff8 (16) | 1 |
| accept | gAuctionFoundation4BitTextureName | `auc_foundation_4bit` | 20 | 0x213dff8..0x213e00c (20) | 0 |
| defer | gAuctionIconTextureName | `auc_icon` | 9 | 0x213e00c..0x213e018 (12) | 3 |
| accept | gAuctionLayoutName | `auc_auction` | 12 | 0x213e018..0x213e024 (12) | 0 |
| defer | gAuctionMiniMapLayoutName | `mini_map` | 9 | 0x213e024..0x213e030 (12) | 3 |
| accept | gAuctionSysResourceName | `auc_sys` | 8 | 0x213e030..0x213e038 (8) | 0 |
| defer | gAuctionHelpLayoutName | `help` | 5 | 0x213e038..0x213e040 (8) | 3 |

## Exclusions and verification

The Auction sprite-system global at0213e0c0 is **not proposed**: its interval is8 bytes to named gAuction at0213e0c8; only4-byte pointer access is proved, leaving4 unclassified. The area_tex interval is36 bytes with24 bytes beyond minimal aligned string storage unclassified. Opaque widget identities, save-flag categories, state selectors, table categories and native stubs remain anonymous. These are recorded in script_extra_12_unresolved.tsv, not silently dropped from the canonical ledger.

Read-only preflight `python3 tools/rename.py check build/research/names/naming-pass1/script_extra_12_out.tsv` returned **32 valid,0 refused** (28 explicit drop rows) before application. Registry,all45 accepted queue outputs and canonical decisions have no old/final overlaps. All27 candidate C owners are registered in overlay delinks. Projected source and object paths pass casefold collision checks. All400 frozen dependency hashes were checked against current files. No production build or source modification was performed.


## Independent review17 ownership correction

Reviewer8 independently confirmed all27 function bodies, module-qualified ROM/envelope/relocation checks and five exact-NUL resource intervals. The earlier inference that1..3 zero bytes belonged to each resource because they rounded the next symbol to4-byte alignment was insufficient: the enclosing .data section is alignment32, and neither those bytes nor absent interior references prove per-string storage provenance. All28 padded rows now have drop decisions with blank final names; precise logical lengths, configured extents, proposed names and remaining tails are preserved in script_extra_12_review17_revision.json and script_extra_12_unresolved.tsv. The five accepted globals are Weather_win, mini_world_back, auc_foundation_4bit, auc_auction and auc_sys.

Original pre-review artifacts are preserved under script_extra_12_review17_base_*. All400 immutable source snapshots retain their original SHA-256 values. Current files comprise398 unchanged dependencies and2 EFX dependencies exactly reconciled using manifest base/proposed hashes and descending-offset token reconstruction; all30 scoped owners match proposed hashes. See script_extra_12_post_efx_locals_01.json. Registry, queues, canonical decisions and projected portable source/object paths were rechecked. No source/config changes were made.

## Preserved unresolved SDK leads

```tsv
data	data_02124224		drop	Primary and actual model is32 player records of36 bytes, ending021246a4; four bytes before the next unit remain unknown. A bounded1152-byte owner is feasible only through a separately reviewed metadata route; no full-owner rename is proposed now.
data	data_02120a74		drop	RTC control base is split from its lock alias; observed callback/output/request fields extend beyond this four-byte configured fragment. Full record and trailing ownership remain unproved.
data	data_02124774		drop	Capture active/type words are a prefix of CaptureParam; this eight-byte fragment is not a whole capture record.
data	data_021213a0		drop	Module-info initialization guard and other cartridge callbacks share a32-byte unit; primary identities for every stored word are not established.
data	data_021247bc		drop	Capture tail fields share a1460-byte unit with worker/thread/message storage; arithmetic layout fits do not establish every original object placement.
data	data_02121140		drop	One-past CARD worker-stack high boundary also starts a32-byte bookkeeping interval before gCardRomState; that following interval is not part of the proved stack.
data	data_0212138c		drop	Primary CTRDGWork accounts for four bytes including lockID; this twenty-byte configured group also contains other private storage not completely mapped.
data	data_0212199c		drop	Known root-list model is12 bytes in an automatic36-byte interval. Remaining24 bytes are unproved; a separately reviewed explicit-size route can bound the list without naming the tail.
data	data_021189e8		drop	Combined1792-byte math lookup interval has multiple roles and only partial primary table correspondence; whole ownership remains unproved.
data	data_0211bcf4		drop	Primary literal occupies 5 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bcfc		drop	Primary literal occupies 5 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bd0c		drop	Primary literal occupies 5 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bd14		drop	Primary literal occupies 5 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_02120a78		drop	RTC lock is an interior member view of the control unit beginning four bytes earlier, not a separate forty-byte busy flag.
data	data_02120aa0		drop	Known CARD enable flag is4 bytes in an automatic32-byte interval. Future bss(size=0x4) plus safe gap handling can represent it; current pass does not rename the larger interval as that scalar.
data	data_02124db0		drop	Prepare-thread pointer is only the middle word of a twelve-byte archive-stream unit; remaining words need actual placement/consumer proof.
data	data_0211b99c		drop	Primary archive/path punctuation literal is shorter than the four-byte interval; padding ownership remains deferred.
data	data_0211bcec		drop	Primary literal occupies 6 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bd24		drop	Primary literal occupies 2 bytes of the complete 4-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bd28		drop	Primary literal occupies 1 bytes of the complete 4-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bd30		drop	Primary literal occupies 46 bytes of the complete 48-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bd60		drop	Primary literal occupies 39 bytes of the complete 40-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bda0		drop	Primary literal occupies 13 bytes of the complete 16-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bdb0		drop	Primary literal occupies 7 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bdb8		drop	Primary literal occupies 6 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bdc0		drop	Primary literal occupies 6 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bdc8		drop	Primary literal occupies 5 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bdd8		drop	Primary literal occupies 3 bytes of the complete 4-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bddc		drop	Primary literal occupies 2 bytes of the complete 4-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bde0		drop	Primary literal occupies 2 bytes of the complete 4-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bde4		drop	Primary literal occupies 2 bytes of the complete 4-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bde8		drop	Primary literal occupies 2 bytes of the complete 4-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bdec		drop	Primary literal occupies 2 bytes of the complete 4-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bdf0		drop	Primary literal occupies 3 bytes of the complete 4-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bdf4		drop	Primary literal occupies 3 bytes of the complete 4-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bdf8		drop	Primary literal occupies 3 bytes of the complete 4-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211e8d0		drop	Linker overlay-digest end view computes an empty range with start0211e8d4; no independent constructor/count record ownership is established.
data	data_0211e8d4		drop	Overlay-digest start equals the computed end in FS_StartOverlay; twelve configured bytes do not establish a complete twenty-byte digest record or table.
data	data_0211fd80		drop	Alias points into the already named256-entry command pool; only a far offset to the last next pointer is used, so a standalone owner name would be false.
data	data_021213c4		drop	Interior Nintendo-logo view inside the already named192-byte gCtrdgHeaderBuffer; not an independent188-byte header record.
data	data_0212156c		drop	Primary task-info record covers36 bytes, followed by the worker stack beginning02121590; this244-byte interval includes only a208-byte stack prefix, so no task-record-only ownership is claimed.
data	data_021219c0		drop	Sound driver-info flags and initialization state share sixteen bytes; no fully mapped whole-unit model is established from the linked initializer alone.
data	data_021219dc		drop	Post-sleep callback begins this9188-byte interval; callback-only naming would omit driver-info/scratch storage whose exact full placement is unresolved.
data	data_021246a8		drop	ReleaseState passes the start to list removal, but primary list is twelve bytes and the configured interval is76; later object roles are not fully proved.
data	data_0212477c		drop	Capture format view starts inside CaptureParam; the64-byte interval omits both its prefix and trailing fields.
data	data_02124dbc		drop	Free-command list is only the first twelve bytes of a1644-byte interval containing further pool/worker storage. Full object placement cannot be inferred solely from size arithmetic.
func	func_02003348		drop	Empty initialization body has many unrelated primary matches; no independent exact primary caller establishes original API identity.
func	func_02018b5c		drop	Uncalled INT_MAX-return stub has no complete matching named primary implementation and signature.
```

## Preserved unresolved overlay leads

```tsv
data	data_ov004_0213e0c0		drop	Sprite-system pointer uses first4 bytes; next configured gAuction at0x0213e0c8 yields8-byte interval, final4 bytes unclassified. Keep original name pending bounded-symbol or full-interval proof.
data	data_ov003_0213f07c		drop	ROM logical area_tex string is9 bytes including NUL; configured36-byte interval to gWorldMap at0x0213f0a0 leaves27 trailing zero bytes with unproved ownership. Alignment rounding does not prove those bytes belong to the literal.
func	func_ov003_02133630		drop	Visibility plus hitrect enable is proved, but exact widget role is not; raw field address is not an acceptable meaningful name.
func	func_ov003_0213366c		drop	Visibility setter for another stored widget; widget identity/category not proved.
func	func_ov003_02133740		drop	Visibility setter for another stored widget; widget identity/category not proved.
func	func_ov003_021337f4		drop	Adds0x4e0 then sets save flag; no proved flag category.
func	func_ov003_0213380c		drop	Adds0x4e0 then reads save flag; no proved flag category.
func	func_ov003_0213ec3c		drop	Writes inverse Boolean to an opaque mode byte; whole contract not established.
data	data_ov004_0213df1c		drop	chip_tex and neighboring chip2/pointsign/figure/bar/fuki keys have no direct source reference; indirect header/resource-table usage not audited this pass.
data	data_ov003_0213ee2c		drop	Position-lookup index translation table is observed; full24-byte configured interval and every entry contract not independently audited.
data	data_ov003_0213ee5c		drop	Logical resource string 'node_gra_tex' spans13 bytes including NUL, but configured interval spans16 bytes; trailing3 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213ee6c		drop	Logical resource string 'win_sys_1' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213ee78		drop	Logical resource string 'win_sys_2' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213ee84		drop	Logical resource string 'win_sys_3' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213ee90		drop	Logical resource string 'win_misk' spans9 bytes including NUL, but configured interval spans12 bytes; trailing3 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213ee9c		drop	Logical resource string 'win_event' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213eea8		drop	Logical resource string 'com_figure' spans11 bytes including NUL, but configured interval spans12 bytes; trailing1 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213eeb4		drop	Logical resource string 'com_signal' spans11 bytes including NUL, but configured interval spans12 bytes; trailing1 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213eec0		drop	Logical resource string 'win_title' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213eecc		drop	Logical resource string 'Map_under' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213eed8		drop	Logical resource string 'World_gra' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213eee4		drop	Logical resource string 'World_win' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213eefc		drop	Logical resource string 'Eria_Weather' spans13 bytes including NUL, but configured interval spans16 bytes; trailing3 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213ef0c		drop	Logical resource string 'World_gra' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213ef18		drop	Logical resource string 'help' spans5 bytes including NUL, but configured interval spans8 bytes; trailing3 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov003_0213f008		drop	Logical resource string 'line_tex' spans9 bytes including NUL, but configured interval spans12 bytes; trailing3 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213df74		drop	Logical resource string 'win_sys_1' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213df80		drop	Logical resource string 'win_sys_3' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213df8c		drop	Logical resource string 'win_sys_2' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213df98		drop	Logical resource string 'win_misk' spans9 bytes including NUL, but configured interval spans12 bytes; trailing3 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213dfa4		drop	Logical resource string 'win_title' spans10 bytes including NUL, but configured interval spans12 bytes; trailing2 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213dfb0		drop	Logical resource string 'com_signal' spans11 bytes including NUL, but configured interval spans12 bytes; trailing1 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213dfbc		drop	Logical resource string 'com_figure' spans11 bytes including NUL, but configured interval spans12 bytes; trailing1 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213dfc8		drop	Logical resource string 'auc_foundation' spans15 bytes including NUL, but configured interval spans16 bytes; trailing1 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213dfe8		drop	Logical resource string 'mini_world_gra' spans15 bytes including NUL, but configured interval spans16 bytes; trailing1 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213e00c		drop	Logical resource string 'auc_icon' spans9 bytes including NUL, but configured interval spans12 bytes; trailing3 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213e024		drop	Logical resource string 'mini_map' spans9 bytes including NUL, but configured interval spans12 bytes; trailing3 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
data	data_ov004_0213e038		drop	Logical resource string 'help' spans5 bytes including NUL, but configured interval spans8 bytes; trailing3 zero bytes have unproved ownership. Defer full-symbol rename; alignment/absence of interior refs is insufficient.
```

## Scoped effects bindings

See `efx_locals_01_map.tsv` and `efx_locals_01_evidence.md`.
The exact30-owner patch adds133 bindings through704 identifier token edits.
All30 owner checks print MATCH. Independent semantic/mechanical review,
the selftests and the complete original-ROM gate are required before landing.
