# B_main_low_02 verification

50 rows: 42 fix, 3 keep, 5 drop. Read-only investigation; only output TSV/evidence changed. Read C_main_high_01_evidence.md and independently traced the named operations below. Old identifiers are retained here for cross-session lookup; some B1 names were committed during this investigation.

## Corrections that change meaning

- func_0205370c is an open request, not pause. It sets update/draw bits through0204ea48/0204ea60 and phase1/state1 via0204ea90. func_0204fa24 and02050fd8 animate phase1 onscreen; phase3 closes. Named Obj_RequestOpenById, symmetric with already verified Obj_RequestCloseById.
- func_0205668c disables a menu choice, not enables it. It calls02056640(on=1), setting choice+0x79c[index] bit0. func_02050fd8 draws flagged choices gray0x4210 without selected highlighting;02051d68 rejects confirmation, reports state8 and plays invalid-input sound. Clearing this bit through020566b0 enables confirmation. Named Obj_DisableChoiceById.
- func_0205ec60 does not toggle visibility. Actor+0xda bit3 is mirrored to attached animation-object+0x144 bit0x20000. Actual draw functions02040054/020400a0 do not test that bit. func_0203e4e0 tests it only around changed-palette uploads, while updating the remembered palette index regardless;0203eef4 clears it for secondary animation channels. Named UnitActor_SetPaletteUpdatesEnabled. Do not use its old proposal to name0205ec1c or0203edc8 as visibility functions.
- func_020475bc returns cardinal direction from a delta, not a comparison result. Its output feeds Dir_GetDelta in02076bb8 and direction/table selection throughout battle targeting/movement. Named Dir_FromDelta.

## Unit records, equipment, actor animation and rendering

- C1 established unit direct property0x25=unit+0x44, five equipment IDs; item table16 records are40 bytes. func_0205ea6c scans these IDs and calls02048a78, which reads ItemData_GetRecord(020cb3bc) first u16 and accepts types1..25. Attack range/resolution callers02074740,020c52a0,020c7ea8 pass the returned ID as their equipment/weapon argument to targeting02045f50. Named Unit_GetNthWeapon, not numeric property25 accessor.
- func_0205d9f8 reads actor+0x30 and+0x34 divided by32. Movement02059e2c treats+0x30/+0x32/+0x34 as world x/height/z, stepping x/z between tile centers. func_0206e018 falls back to unit-slot coordinates0x2e/0x2f when no actor exists. Named UnitActor_GetTilePosition and Unit_GetTilePosition.
- func_02064d9c returns direction from attached animation-object+0x142; fallback is unit-slot property0x30. func_0205f014 checks directional animation existence with0203eeb8, applies the direction through02065e5c and uses that byte for current direction. func_0205dac0 converts movement deltas to the same direction convention. Named UnitActor_GetDirection; wrapper0206deac=Unit_GetDirection.
- func_02064358 obtains a manager-owned0x20-byte command node via02063ddc, sets active bit1 at+0x12 and appends it to actor+0xc4. Command opcode is+0x10, direction+0x11, flags+0x12, animation ID+0x14. Named UnitActor_EnqueueCommand;020643e8=UnitActor_AreAllQueuesEmpty.
- func_0206e6ac invokes02059be4, which appends opcode0 animation-change and optionally opcode2 preload/change commands using02059abc/02059af4. Interpreter02064524 consumes animation ID+0x14 and direction+0x11 through0205f014. Named UnitActor_QueueAnimationByUnit.
- func_0206e100 enqueues opcode1 through02059b60. In02064524, opcode1 clears looping flag0x400 through02059578 when needed, then waits for pause0x200 or completed0x80. Named UnitActor_QueueAnimationWaitByUnit.
- func_020642b0 forwards manager and live r1 unit key to UnitActor_FindByUnit; its matched C omits r1. It invokes020642a0/0206411c to append commands derived from unit flags and current animation state.020623ec chooses an animation through flag-priority02048e9c,02063f04 transfers other unit flags into actor animation mode. Named UnitActor_QueueStateAnimationByUnit; no specific ailment name inferred.
- func_0205e984 sets actor+0x60 when actor+0xf4 bit3 lock is clear. This equals embedded render-instance+0x44;020400a0 passes it to0203f708, which uses it as BGR555 vertex color. Callers020264fc/0205a7ac explicitly pack three5-bit channels; default0x7fff white. Named UnitActor_SetColor.
- func_02059264 toggles attached animation flag0x200 through0203f330. func_0203e4e0 does not advance frame timers/indices while that flag is set. Named UnitActor_SetAnimationPaused.
- func_0205ebfc returns attached animation-object+0x4c. That is channel0+0x1c (channels start at+0x30), assigned the palette upload destination in0203e4e0. func_020400a0 passes that palette address through0203f708 to overlay00001ffb8bc, which shifts it into the polygon palette-base command. Named UnitActor_GetPaletteAddress.
- func_0206dfac copies actor+0x3c/+0x3e/+0x40. These equal render-instance+0x20/+0x22/+0x24, copied into the render vertex translation in020400a0. Named UnitActor_GetRenderPositionByUnit, without assuming these are untransformed screen pixels.
- func_0205d774 searches the18 unit-pointer table through0205d6ec and0205d2f4.0205d368 enumerates occupied footprints including multi-tile units. It excludes records failing02061d90 (inverted unnamed unit flag1). Named Unit_FindAtTile without calling that flag alive/dead/active.

## Battle selection and scene modes

- func_0206d8f4 sets battle context+0xc930 bit0 and mirrors it through020adc48 to a selection-UI flag. func_02057614 checks context bit0 before invoking02061bdc.02061bdc uses Pad_GetPressed/Repeat and tile hit queries to change selected unit. Named Battle_SetUnitSelectionEnabled.
- func_0201f568 returns data_0212615c.02100f10 maps scene2 plus this value0..8 to distinct IDs0xb..0x13;02093c6c sets it on scene entry and020840a0 uses it for scene2 render routing. Scene_GetSubmode describes the verified secondary scene selector, without assigning its individual enum meanings.

## Map data and render layers

- func_0208fac0 reads map context+0x20/+0x22. Setter0208b7ec records view position and derives the view/culling rectangle;0208f614 subtracts view effects offset to form viewport bounds.02073f44 saves/restores these values around camera movements. Named Map_GetViewPosition.
- func_0208fdc4 selector0 sets context+0xd0 RGB5 tint. Map draw0208f614 passes context+0x20 to0208cafc/0208ce30;0208c688 reads color at local+0xb0 (context+0xd0), converts it using020d7034, and map renderer writes it to G3 color register0x04000480. Selectors1/2 address the two auxiliary map layers via020d4b58/020d4bb0/020d6188;020d5aa8 initializes these layers during map loader state13. Named Map_SetLayerColor.
- func_0208b00c requires states13..16. State12 in0208e6cc invokes0208bcf4, parsing the runtime map tables; state13 begins optional auxiliary layer loading. All tile-dimension, height, flag and occupied-cell queries02090140/02090250/02090298/02090384 use this predicate. Named Map_IsTileDataReady, which distinguishes usable tile tables from later full Map_IsLoaded state16.

## Objects, text, save aliases and overlays

- func_0205361c finds the object, runs type0..3 teardown, unlinks/frees it and invalidates the caller handle. data_021299e8 owns object list/count/current pointer plus other UI bookkeeping. Kept gObjManager; Obj_DestroyById follows established Obj API.
- func_020538e0 and02053924 update manager current pointer and object+0x270 bit4. Named Obj_SetCurrentById/Obj_ClearCurrentById without guessing input focus semantics from only the bit.
- func_0201e80c optionally requests close, yields until public state5, then destroys the handle: Obj_CloseAndDestroy.
- Text funcs0204ab94/0204abc8/0204ab30/02085414 operate the message-control encoding established in B1. They step over control argument bytes, which may be zero, rather than treating every zero byte as terminator. Names Text_GetSizeWithTerminator, Text_Copy, Text_GetLineLength, Text_GetLineWidth preserve the actual byte-count versus glyph-width distinction.
- func_02083348 returns the same main-save block as SaveData_GetMainBlock; named SaveData_GetMainBlockAlias, with no unsupported mutable/temporary/campaign distinction.
- func_02041dd0/02041e10 track data_0211c114, load/unload processor0 overlays, and reset ID to-1. Their FS_UnloadOverlay declaration omits r1, but ROM disassembly shows r1 contains the tracked overlay ID at the call. Named Overlay_LoadSlot/Overlay_UnloadCurrent and kept gLoadedOverlayId.

## Sound, transfer queue, allocation and script VM

- func_02041e88 initializes11 player/archive records, including sequence handle+0x94, archive buffer+0x98 and volume interpolation fields+0xa8..0xbc.02042080 reads archive data and initializes handles;02042268 initializes the loaded archive.02041fa4 iterates all11, interpolates volume and sends0..127 to sequence player via0201b4f0. Names gSndPlayers, SndPlayer_Start, SndPlayer_FadeVolume are supported by the full lifecycle.
- func_020835f8 invokes established transfer enqueue02083470 with ownership1. Immediate transfers free source after execution; queued transfers record ownership and failures free immediately. TransferQueue_PushAndFree is supported, with no promise to free when manager does not exist.
- func_020304c8 restores gAllocMode=1;02021490 and other loaders set temporary modes then restore this on every return path. Named Mem_ResetAllocMode, without attaching unproved arena semantics to mode1.
- func_0203a94c builds a va_list and calls0203a838. That helper saves argument-stack position, reads%d/%f values, pushes them in reverse order and appends0.0203a9c4 sets PC from bytecode function table and invokes0203aab4; the latter dispatches established ScriptOp arithmetic and ITCM stack decoding. Named ScriptVm_PushArguments. C1 confirmed ScriptVm as shared operation-level terminology.
- LineStepper_IsDone tests the counter initialized by LineStepper_Init and decremented by LineStepper_Step; all three source structs and progression agree.

## Dropped rows and leads

-0207b9a0: next accessor for same unclassified result-list owner as B1 head0207b998; trace producer0207a444 and consumer0207bbfc.
-02027de8/02027e44: get lifecycle state/release for three top-nibble handle classes is established, but actual entity/domain not yet proven. Constructors0202443c and02023424 create graphical runtime objects; their owner has keyed binary resources and update/draw callbacks. Trace original asset loaders and resource names before choosing Effect/Animation/Scene domain.
-02062228: compares metadata property8 bit0. Selection, targeting and outline-color callers make team/side plausible, but neither faction nor enemy meaning is proven. Trace writes in unit initialization instead of assigning guessed semantics.
-02036aac: exact compound-key lookup on resource nodes;02036784 dispatches ASCII-like type tags0x50/51/52/54/5b/5c/5d to different binary loaders and02027338 renders the owning runtime objects. Follow actual asset type definitions/path loader; adjacency is not sufficient to name the resource family.

## Validation

Every input row has one output row in identical order. Accepted identifiers are valid and unique, and were checked against config/usa/arm9,src,include. No collisions found. Root remains responsible for applying names and the full SHA1 gate.


# C2 verification evidence

Scope:48 pending proposals. Output C_main_high_02_pending_out.tsv contains13 keep,31 fix,4 drop. Two independently supported additions are in C_main_high_02_extra_out.tsv. No source, configuration, tools, git or build mutations.

## Verification model

Known initially: anonymous offsets and pool capacities alone do not establish domains. Assumptions checked: panel purpose, transfer-ring direction, OAM target, loading format, VM math identity, saved metadata usage. All accepted roles below were resolved by concrete consumers. World-map group classification remains unresolved and was dropped with next leads. Identifier checks cover current main and the integrator's naming worktree.

## UI elements and panels

- 020b0b90 sets image+0x1a, which020b0734 passes to UiTexture_GetRect while drawing. It selects an eight-byte UV rectangle, not a palette bank (that is image+0x1c, separately verified in C1).
- 020afb64 writes element+8 bit22 plus a contiguous group of children. The draw loop020b13b4 skips elements when this bit is clear. Hence UiElement_SetVisibleWithChildren.
- 020def9c creates six0x1d0 UI objects with handler020deb14, using layout IDs9/10/11. 020de914 configures element2 from Msg_GetString via020b020c, changes image palettes on elements0/1 and starts showing. 020de63c positions the text panel using measured text width. 020deb14 registers a hit rectangle when show completes and removes it while hiding. 020deecc reads Touch_GetFlags/Touch_GetPos and returns hit/release/repeat codes. These establish UiTextPanel without a guessed gameplay purpose.
- 020df1ac looks up active panels by logical ID at panel+0x7c. 020e0b90 starts hiding one;020e0cc0 polls its touch state;020e0ac0 replaces conflicting panel uses and starts a new display. Capacity six is omitted from the final names.

## Resource loading and menus

- data_0212f32c is twenty0x18-byte pending resource jobs, state+8. 020a3d54 polls file completion, decodes DST texture data through020a3250, waits for upload completion, and completes DSL resources loaded through020a477c. The latter formats a literal menu/dsl_bin path. Therefore020a3ef4 checks UiResource_AreLoadsComplete rather than texture loads alone.
- 02101bc0 formats data_0211e71c, directly read from the existing arm9 binary as menu/nc_rom/%s/nc.pak. It opens the indexed archive entry, allocates staging storage and begins reading. 02101c54 waits, closes, copies three32-bit header fields at+0/+4/+8, allocates the payload-length field and copies payload from+12. Names use MenuGraphics_BeginResourceLoad/FinishResourceLoad.
- 02101b20 checks and sets the data_02131cf0+8 busy guard, starts or directly enters task0210148c and passes transition mode. 0210148c waits for screen-fade states and dispatches one of19 menu display/close operations, then restores fading and clears the busy flag. No specific shop/party menu meaning was assigned.
- data_02132f3c comprises five0x14-byte resource-range heap descriptors (base/size and free/used node lists). 0211426c initializes them and reserves memory for their node pool;021143f0 aligns requests to4 bytes and maps allocation failure minus1 to null;021144c8 releases by heap ID. Consumers include NC sprite resource records in021026a4 and temporary UI state in0210a230. ResourceHeap is used instead of unsupported library identity.
- 02112360 marks data_02132634+0x38 dirty. Its selected-item field+4 changes through0211213c; another display parameter+0x14 changes through02111490. Tasks02112054,02111274 and021125e4 consume/clear the flag and rebuild item-info drawing. This establishes ItemInfo_RequestRefresh.

## Touch behavior

Touch_Update establishes gTouch+0x10 enabled, +0x11 contact state, +0x12 suppress-next-release, +0x13 suppress-until-release, +0x14 frame flags and +0x16 repeat timer. Flags are1 held,2 released,4 initial touch and8 initial/repeated touch. 020ca450 suppresses touch flags while Pad_GetHeld reports physical input. 020ca484 assigns flags, setting suppress-until-release when zero. 020ca4bc clears flags and suppresses the next release, so Touch_Cancel was corrected to Touch_SuppressRelease. 020ca4e4 disables all updating/access.

## OAM and graphics-transfer queue

- 02102a88 packs sprite attributes into data_02131d04,128 entries of8 bytes. 02102d44 flushes0x400 bytes and calls GXS_LoadOAM. This proves sub-engine identity; names SubOam_GetBuffer,SubOam_ClearRange,gSubOamBuffer. 02102a44 fills a range with0xc0 bytes (off-screen Y192) and resets the append cursor.
- 020833e0 creates two rings, capacity0x80, total allocation0x122c. Each ring: entries0..0x7ff (128x16), byte-total+0x800, capacity+0x804, read+0x805, write+0x806, count+0x807. 02083470 writes the tail entry from01ff9580, then01ff9534 advances tail/count. 01ff95cc consumes the head from01ff9574 during VBlank and01ff958c advances head/count. Thus read/write direction is verified.
- 01ff94dc dispatches the ring's command ID via function table data_0211a18c after flushing source data. Existing binary table entries20,22,24,26,27,30,34,35 resolve to GXS_LoadBG0Char,GXS_LoadBG2Char,GXS_LoadBG0Scr,GXS_LoadBG2Scr,GXS_LoadBG3Scr,GXS_LoadOBJPltt,GXS_LoadOAM,GXS_LoadOBJ. This proves GraphicsTransferQueue rather than a generic ring.

## Script VM

01ff864c pops typed eight-byte operand records from the context's64-entry stack; both logical-not01ff907c and assignment01ff90f4 consume it. 01ff8e70 decodes immediate integers/floats, local/global indexes and dereferences. 01ff8fbc dispatches a binary operator on decoded values and pushes the result. 01ff89f0 reaches0201524c via02017020: the underlying two-argument implementation handles exponent zero/one/two/half, computes logarithmic powers, exponent signs and overflow. This is exponentiation, supporting ScriptVm_ApplyPower. 01ff8aa0 uses C signed remainder or02014eb0 via02017014; the latter subtracts aligned floating significands, preserving dividend sign, establishing ScriptVm_ApplyModulo. Existing wrapper source declarations understate the double helper argument count; no signature edits were made.

## Verified SDK identities

Matched local four-argument DMA setters against [reference MI_dma.c](https://raw.githubusercontent.com/pret/pokediamond/master/arm9/lib/NitroSDK/src/MI_dma.c): identical register writes, delay reads and channel-zero workaround. Matched local reset routines and flag against [reference OS_reset.c](https://raw.githubusercontent.com/pret/pokediamond/master/arm9/lib/NitroSDK/src/OS_reset.c): acknowledgement spin, disabled IME, reload then boot; ROM-base/header range reload; three-argument card-page reader. All proposed SDK names and argument counts agree. These references were read directly; symbol-name recall alone was not used.

## System tables, recipes and battle menu

- C1 established system/rom/sysdata.pak and paired data/pending handles. 020cae98 frees the selected data pointer;020cae38 polls request handles, closes completed requests and clears them. Pending array data_0213145c is the+4 member of each8-byte slot. Names preserve this shared SystemData domain.
- Table26 via020cb648 has412 records of8 bytes, keyed by item ID; three leadingu16 fields are ingredient IDs. ov008_021349f8 sorts those three IDs. ov008_02137bdc compares them against three selected inventory materials and chooses the resulting item;ov008_02134b10 presents candidate ingredient categories. This establishes ItemRecipe_GetData without guessing a specific crafting feature name.
- 020bd444 sets the entry-indexed bit at battle menu+0x7c4. 020bd55c builds unit battle-command rows, marks unusable commands and skips those bits when choosing the initial selectable entry. Other callers020be128 and020be390 mark unavailable entries the same way. Hence BattleMenu_DisableEntry.
- Table32's eight rows contain primary IDs and a group of associated IDs; world-map/auction call paths are established but precise entity class remains unproved. Related group lookup020e89b4, saved bit020e8a70 and flag-range getter020cad30 are dropped with concrete next leads, rather than retaining numeric/address names.

## Additional saved-block proposals

- data_0212b0a0 -> gMainSaveBlock:020898e8 sends this block to0210d6f4, which copies0x3400 bytes, adds version2/checksum and transforms its payload. 0210d93c validates the encoded block;0210db3c restores the decoded0x3400 bytes to this same address. No campaign/roster identity claimed.
- 02083348 -> SaveData_GetMetadata: identical base pointer to the main block accessor, but its consumers consistently access the leading metadata region. 02085620/02085690 initialize the strings+0x2c/+0x18;02113dec increments hours/minutes/seconds+0x48/+0x4a/+0x4b;0210d798 copies the string and time into a save selection entry;ov003_02134a30 reads/writes map-related metadata+0x40..0x42. This is a consumer-backed semantic distinction, not a numeric alias. The independently added serialization header lives outside this metadata region.

## Completion checks

48 inputs match48 output rows in order,44 accepted identifiers unique; two new proposals also unique. All identifiers checked against current main and ../ffta2-decomp-naming symbol files, plus include/types.h. No collisions, keywords or invalid identifiers. C1 collision also fixed in its original output and evidence:020b5980 -> Unit_TestFlagSafe because it guards a missing array, unlike020635d0 Unit_TestFlag. Applying names and ROM validation remain the integrator's work.


# D_overlays_02 verification

29 proposal rows reviewed: 6 keep / 16 fix / 7 drop. D_overlays_02_out.tsv contains all rows in original order, five columns each. 19 independently proven neighboring symbols are in extras_verified.tsv (qualified copy: D_overlays_extras_verified.tsv). No symbols duplicate any original proposal by its symbol column. Names in both outputs are valid, unique, and absent from current config/usa/arm9/**/symbols.txt and include/types.h.

## Material corrections and primary evidence

- func_ov000_01ffd224 copies FROM argument TO data_027e1328 with MI_CpuCopy8. Mtx_GetCurrent was directionally wrong: Mtx_SetCurrent. func_ov000_01ffd29c applies the 3x3 coefficients plus data_027e1358 translation, so Mtx_TransformPoint names its real operation.
- func_ov000_01ffe028 chooses among six Euler-order matrix builders. Helpers 01ffd364/01ffd3bc/01ffd414 construct X/Y/Z matrices from sine/cosine and concatenate them. Other branches 01ffd76c/01ffdd40/01ffda68/01ffd46c explicitly calculate homogeneous rotation matrices. The generic proposed rotation-builder name is supported without guessing an exact SDK API.
- func_ov000_01fff130 is Curve_EvaluateVector. Primary consumers 01fff070 and 01ffeff4 read two point tables per channel, interpolate between points and combine optional variation. Three channels plus metadata produce a vector. No claim about animation subsystem ownership is needed.
- Menu-widget lifecycle is established by func_ov007_021383fc and 0213cc28, not overlay identity. At +0x80: bit 0 ready (aggregated from children), bit 1 pending close request, bit 2 closing, bit 3 closed (set by message 6), bit 4 destroy when closed, bit 5 disables input. Helper 0213dda4 requests recursive closure, 0213dedc dismisses, 0213deb0 destroys only after closed, and 0213de80 tests the closed state. Names use MenuWidget_* instead of numeric Ov7Win labels.
- ClanPub singleton: func_ov007_02135158 assigns data_ov007_02142960 on message 1 and clears it on destruction. It creates resource loader at +0x2d4 using descriptor data_ov007_02142284. Actual overlay bytes show descriptor +4 = 0x021428b8, verified string `pub_clan`; getter 02135614 resolves verified `pub_clan` key at 0x021428d8 through resource-entry getter 020e51f0/020e4ed4. Thus gClanPubWindow and ClanPub_GetResource are independently supported.
- Shop preview: 02138c64 resets preview state, gets current entry ID and starts 021389e8. That task clears global +0xc readiness, loads five assets, initializes drawing and sets +0xc to 1; 02138cc0 clears it while requesting stop with +8 = 1. Main transition handler 0210148c waits on 02138cb0 after starting preview. Shop_IsPreviewReady and Shop_OpenSelectedPreview replace offset/broad names. Shop UI resource loading uses verified `shop_icons` in 02138e04 and main 02108e84.
- Auction: 02134750 finds participant ID among six 0x118-byte bidder rows; 02136ad8 binds row IDs to participant list data_021318e4. func_ov005_02135c10 conditionally appends an eligible distinct participant to this list within capacity: AuctionSub_TryAddBidder.
- func_ov005_02133088 queues a sprite, not an unidentified entry. Its 10-byte record is consumed by 02136b98, which passes frame table entry, x/y and palette to OAM builder 02102a88. The latter explicitly writes packed sprite attributes. Name AuctionSub_QueueSprite.
- func_ov005_0213627c waits for window text state 8. A/touch does NOT end the loop; it obtains the text object and calls 0204ff50, which reduces glyph delays/counts. Correct name AuctionSub_WaitWindowText. 02136334 separately returns on A/B or accepted touch.
- PartyMenu_GetSlotObject returns one of the 16 panel pointers created by 0213ca74. PartyMenu_PollWindowInput consumes keys/touch and propagates selected/cancel values, completing at state 6. The distinct bt_status context 02143ca8 and comparator field-7 meaning remain unproved, so those proposals drop.

## Independently proven extras

- Curve_EvaluateTrack (01fff070), Curve_EvaluateChannel (01ffeff4), Curve_ApplyRandomVariation (01ffee74): primary curve-table consumer and mode-dependent randomness.
- NameEntry_WriteCharacter (02135b14), DeleteCharacter (02135bb4), CommitText (02135ce8): copies encoded character strings into two-byte slots, shifts deletion, trims blanks and concatenates text into save-state name fields. This is encoded game text, not a Unicode assertion. Resource/keyboard ownership was established in D01.
- SaveMenu_LoadSlot (021342b4), WriteSlot (02133e14), gSaveMenu (02134e6c): load copies save payload+8 to live game state; write serializes state then writes payload and directory. Singleton is allocated in 02133684.
- Wireless_GetSendPacket (02133324), gWirelessSendPacket (0213d1e0), Wireless_InitUi (021346fc), Wireless_DestroyUi (0213480c): outgoing packet buffer and verified Wireless-resource UI lifecycle, with exact source chains in D01 evidence.
- Mtx_RotateX/Y/Z (01ffd364/01ffd3bc/01ffd414), gCurrentTransformMatrix (027e1328): axis-specific matrix composition and matrix storage used by point transformer. Descriptive game helper names avoid unverified SDK identity.
- StaffRoll_CreateWindow (021334c4), StaffRoll_IsWindowDone (0213350c): creates known slide callback using background/slide resources; polls its completion and clears window pointer before sound teardown.

## Remaining uncertainties

Dropped rows carry concrete follow-up leads: action availability record in 0213d4f4; auction percent-marker texture +0x30 / record +0x954; save-block area flag +0x6c through 020e8a70; record field 7; unknown display option in 020e007c; shared ov007 mode context; distinct bt_status scene context. No offset-derived or overlay-number-derived names retained.
