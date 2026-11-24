# B3 verification evidence

50 rows,37 fix/13 drop. Only build output/evidence files written; no source/config/docs/tools/git/full-build activity. Read C1/C2 and D1/D2 evidence, then actual definitions and consumers. B1/B2 definitions already proved in this session are reused where the same field/domain recurs.

## Render-instance fields in unit actors

Actor+0x1c embeds a0x54-byte render instance. func_0203f468 initializes this exact layout;020400a0 extracts the fields and0203f708 implements the transform and polygon/color setup:

- actor+0x2c = instance+0x10 flags; bit0 gates drawing in020400a0.02059694=UnitActor_SetVisible; wrapper0206e718=UnitActor_SetVisibleByUnit.
- actor+0x3c/+0x3e/+0x40 = instance+0x20/+0x22/+0x24 render x/y/z.
- actor+0x4c/+0x50 = instance+0x30/+0x34 fixed-point scaleX/scaleY passed to G3_Scale.0205eaec=UnitActor_SetScale, guarded by actor+0xf4 bit4 and special type check.
- actor+0x54/+0x55 = instance+0x38/+0x39 pivot offsets.0203f708 translates to/from that pivot around rotation/scaling.0205e9ac=UnitActor_SetPivot, guarded by actor+0xf4 bit5.
- actor+0x58 = instance+0x3c rotation angle, used to index the sine/cosine table and rotate geometry in0203f708.0205e9c0=UnitActor_SetRotation; some unit categories forbid changing it.
- actor+0x5a alpha and+0x60 vertex color were established in B1/B2;0206d858 simply finds the actor then calls UnitActor_SetAlpha, hence UnitActor_SetAlphaByUnit.

World coordinates are separately actor+0x30/+0x32/+0x34 = x/height/z.0205da24 copies them;0206e078 wraps lookup and copying.02096f28 reads the result before constructing a movement endpoint and distance. Named UnitActor_GetWorldPositionByUnit.

## Position overrides and battle-slot coordinates

-0205d4f8 accepts manager,x,y (despite0205d570's underdeclared C call), searches each actor's unit footprint using0205d2f4 and returns the actor.0205d570 returns its unit pointer or null. Callers020932d4/020928bc/020da4b4 pass manager and grid coordinates. Named UnitActor_FindUnitAtTile.
-0205d83c accesses unit+0xc then reciprocal BattleSlot properties0x2e/0x2f. Named UnitActor_GetBattleSlotPosition, preserving distinction between stored slot grid coordinates and a moving actor's live position.
-actor+0x70 is an optional override render-instance pointer.0205d928 copies actor+0x1c instance to a standalone84-byte instance.0207d2a4 copies another unit's instance, stores it through0206df54/0205d870 and later0207d230 clears it. The override can represent a substituted rendering/attachment position; it is not proved to be a movement destination.
-0205d9b0 reads override+0x14/+0x18 (the embedded actor's world x/z) divided by32, else current actor tile position. Named UnitActor_GetEffectiveTilePosition; rejected the proposal's inferred Target distinction. B4's0206df28 similarly reads override render position and is named UnitActor_GetEffectiveRenderPositionByUnit.

## Text objects and window controls

-0204c124 builds text objects from encoded message strings, handling Text_GetControlCode, per-glyph widths, owned decoded strings and a text-object list. It assigns x/y at node+0xa/+0xc, alignment by measured text width, and vertex color at+0x124.
-0204c8d8 translates those text-object x/y fields in an array;02050fd8 applies it while opening/closing choice text. Named TextObject_TranslateArray.
-0204c884 resolves text-object ID and calls0204bdac, which releases its glyph resource allocation, optional owned string and list node. Named TextObject_DestroyById.
-020566b0 clears the choice disabled bit, opposite0205668c (B2).02050fd8 renders such choices white rather than gray, and02051d68 accepts confirmation. Named Obj_EnableChoiceById.
-0205395c reads object+0x270 bit4, synchronized with manager current pointer by020538e0/02053924. Named Obj_IsCurrentById.
-0204ea48 sets object bit1.0204fa24/02050fd8 return before state/input progression if clear: Obj_SetUpdateEnabled.
-0204ea60 sets bit2.0204e4ac returns before drawing window geometry if clear: Obj_SetDrawEnabled.
-0204aa4c creates the message control marker byte: Text_MakeControlCode.0204a9a0 returns its argument byte, used for embedded text/width controls by02085318: Text_GetControlArgument.

## Scene, map, file and graphics-transfer operations

-020304b8 sets gAllocMode for the category allocator;020304c8 resets it (B2). Named Mem_SetAllocMode.
-0201f558 writes the same secondary scene selector as Scene_GetSubmode (B2).02100f10 maps scene2+selector0..8 to unique scene IDs;02093c6c chooses it at entry: Scene_SetSubmode.
-0201f384 writes callback/stack size into gSceneTable.0201f1f4 uses those exact fields for Task_Create. Named Scene_RegisterTask.
-0208b124 indexes twelve-byte map-cell records by x+width*y with width/height bounds at+8/+9.02090250/02090298 use it for tile height and flag queries: Map_GetCell.
-0208fd7c writes map context+0xcc.0208c688 receives context+0x20, tests local+0xac, then either converts RGBA through020d7034 or directly packs RGB. Named Map_SetLayerColorMode; auxiliary-layer mode is forwarded to020d6170.
-0208fea4 writes map color's fourth channel+0xd3, mirrored through020d61f4 for auxiliary map layers.020d7034 multiplies each RGB5 component by that channel/31; it does not control polygon transparency. Named Map_SetLayerColorIntensity.
-0206dd80 returns battle+0xc936.0206ddd4 sets it2 and initializes camera interpolation at+c594.02057614 updates the interpolation and clears the state when02043738 reports completion;02043738 moves Map_GetViewPosition through0208fa4c. Named Battle_GetCameraMoveState, preserving the state-valued return instead of falsely promising BOOL1.
-0201fa04 scans gFileEntries for state0: FileEntry_HasFreeSlot.0201fce4 resolves an indexed packed member using adjacent six-byte records and sets archive offset/decoded length: FileEntry_OpenPacked.0201fea8 inserts entry indices into priority portions of gFileEntryQueue: FileEntry_Enqueue.
-020490e8 chooses a heap allocator then02049090 opens file via02049018, obtains its size, allocates, begins reading, yields via0204905c, closes the entry and returns the buffer. Named File_ReadAllocated; its third argument is the yielding task context, not file-category enum.
-02083470 builds{source,destination,size,commandId,freeSource} transfers. C2 independently established that01ff94dc dispatches actual graphics-copy functions (BG char/screen,OBJ,palette,OAM), so GraphicsTransferQueue_Submit uses the grounded domain.020836e8 searches both rings for matching source/destination: GraphicsTransferQueue_ContainsTransfer.
-data_0212e4a4 is two-word global state: manager pointer+0, immediate-mode flag+4. It is not a bare pointer symbol: gGraphicsTransferState. Buffer manager owns two0x808-byte rings; ring totals+0x800, capacity/read/write/count+0x804..807.

## Attached position curves, task callbacks, OAM and saved data

-02029ee4 forwards to02029ef0. The latter calls D2-verified Curve_EvaluateVector then applies attachment type: map tile, view center, unit render/world point, a bounding center of unit positions or cached transform. Cases1/2 resolve per-instance/global unit slots through02029d7c/02029dd8 and Unit_GetByBattleSlot. Named Curve_EvaluateAttachedPosition without guessing broader effect subsystem ownership.
-0201ddf8 sets task+0x48. Task_RunAll invokes it directly after stack-task resume0201de84. Task_SetPostCallback.
-02086658 packs a<<14|b<<30.02102a88/02102c24 OR it into two packed OAM attributes then upload via C2-verified GXS_LoadOAM. Existing local emulator extern/melonDS/src/GPU2D_Soft.cpp decodes attribute0>>14 and attribute1>>14 to sprite shape/size; confirms meaning independently. Oam_PackShapeAndSize is game utility naming, no unsupported NitroSDK API identity.
-0208333c returns the companion saved0x1600 block.0210da84 validates/decrypts it and0210db3c restores it alongside the0x3400 main block; its+4 contains eighteen battle-slot records through020bca94. Broader fields remain unclassified, so SaveData_GetSecondaryBlock avoids claiming the whole block is exclusively battle data. Note020bca88 battle-unit pointer array actually lives at data_021310b0, not inside this saved block.
-0206dc30 clears battle+c5e2, the active count in an instance list at+c5e0.020ecbb0 initializes it with literal resources battle/arrow_card/card.bin or battle/arrow_card/arrow%2.2d.bin (read directly from arm9 data0211e39c/0211e3b8).020ecdf4 appends transformed positions, age/opacity, variant and auxiliary fields;020ecd60 ages/removes them;020ecea8 draws them. Named Battle_ClearArrowCardInstances without reducing both asset kinds to a guessed generic projectile identity.

## Deferred meanings

13 drops have precise leads in TSV: special unit type0x84, derived category2/type byte+0x32, the companion type getter02065d80; handle-readiness wait020496cc; outer result-list head/next0207b980/0207b990; event-mode getters02089508/020894f8; positional attachment unit-slot selector02029dd8; file byte0201f698 (no actual consumer found); grouped graphics-runtime reset02026e88; battle-slot mark020670a8; actor hidden/fade state0205967c. Counts, offsets and call adjacency were not treated as gameplay domain proof.

## Checks

All50 rows in original order. Accepted names valid and unique. Checked current main config/src/include and naming worktree config/include for collisions: none. Applying/compiling/link gate remain root work.


# B4 verification evidence

18 rows,17 fix/1 drop. Only build output/evidence written. Full field/owner context shared with B1/B2/B3 verification.

## Battle calculation scripts: correction of false Panel proposals

-020700dc creates a Script VM via0203a750/0203a788, increments refcount at manager+0x46 and launches loader02070074.
-02070074 reads five pointers from data_0211c71c. Direct build/arm9.bin dereferences prove exact resource paths battle/calc/e_calc.sbn, h_calc.sbn, t_calc.sbn, t_mix_calc.sbn and v_calc.sbn. Each is read by verified File_ReadAllocated020490e8 into manager.e[i].buffer.
-02070478 binds one script buffer to its shared VM, pushes typed%d/%f arguments through0203a838 and invokes function ID through0203a9c4. That method selects a bytecode address and executes0203aab4. This is BattleCalc_CallFunction, not printf or drawing. Matched C omits useful return register propagation; actual callers use the VM function result.
-02070174 decrements same refcount; at zero releases the VM through0203a800, closes pending loads, frees five script buffers, releases its helper and clears the manager. BattleCalc_Release replaces the unrelated PanelRelease proposal.

## Unit actors and unit-selection transitions

-0206e4c4 resolves actor and calls0205b9cc. It queues opcode6 task launching0205b74c(fade out) or0205b848(fade in), plus opcode7 barrier. Both fade tasks interpolate actor alpha over frames and change visibility on completion (B1/B2 proved render alpha/visibility consumers). Named UnitActor_QueueFadeByUnit.
-0206df28 forwards to0205d96c: optional actor+0x70 override render instance+0x20/+0x22/+0x24, else actor+0x3c/+0x3e/+0x40. These are consumed for positional attachment by02029ef0. B3 traces how0207d2a4 creates override from a copied render instance and0207d230 clears it. UnitActor_GetEffectiveRenderPositionByUnit avoids falsely implying target/screen or untransformed world coordinates.
-02047790 yields until02047768 accepts state0/1 from020adbe4. Same unit-selection UI is linked by02061bdc,020adb74 and gBattleControl selection-enable mirror020adc48 (B2).020ad488 starts an animated transition from1 to4;020ac1bc starts another transition1 to2. Named UnitSelection_WaitUntilIdle without inventing individual state enum meanings.

## Result summary, sound and animation frames

-020709b0 calls02070784 with the zero-output fast path enabled.02070784 aggregates flags and signed fields across0x2c-byte result records, checks removed/applied status bit arrays and returns combined outcome flags; it returns0 when the sum of record+4 is0. Battle callers02072af0 and02077520 use these as hit/status outcome classification. Named BattleResult_GetOutcomeFlags; no unsupported meanings assigned to individual flag bits or record+4.
-02020e98 converts data_021277b4 from127*10000 scale to percent.02020b68 opens streamed data, configures channels and starts SND timers;02020d9c interpolates the field and sends it through channel-volume command02009c30, then flushes the SND command queue. AudioStream_GetVolumePercent describes the actual owner and units.
-0203f438 calls0203f350 with current animation direction byte+0x143, retrying direction0 if unsupported.0203f350 updates all active sprite-animation channels frame index+0x30/+0x31, resets frame counters+0x32/+0x34, reloads the encoded frame pointer and clears completion flags. SpriteAnim_SetFrame, not a generic lookup.

## Choice-window and encoded text utilities

-02052fbc normalizes object+0x832 to0/1.020525e8 draws the window frame, then returns early when this is0 before choice-selection/cursor/scroll indicators. Obj_SetChoiceIndicatorsVisible preserves that specific drawing purpose rather than a generic boolean field.
-02053a58 gets active choice index from text-window variants+0x31a or list-window+0x68e.02053aa8 returns u16 list item[selectedIndex];02053ae0 searches the same list values by count+0x68c. Named Obj_GetChoiceIndexById, Obj_GetSelectedItemById, Obj_FindItemIndexById.
-02054da8 invokes020544b4 then optionally020502c0 with a Msg_CopyRecord descriptor.020502c0 initializes decoded message text, per-window bytecode-like text callbacks and window flags. Actual callers020499a4/0201e698 pass Msg_CopyRecord output directly then open/wait/close the new object. Obj_CreateMessageWindow is supported, without pretending every Obj type is a message window.
-0204ac60 copies both encoded-message sources into destination, keeping control arguments together and appending one null: Text_Concat.
-0204b328 scans two-byte controls, returns pointer after opcode0 unless immediately null/opcode1 and terminates at opcode1. Text_GetNextSegment avoids unproven line/page semantics for the individual opcodes.

## Allocation and file reads

-0201ffa4 stores buffer/length/progress, marks state2, enqueues, then yields through0201e21c until FileEntry_IsDone: FileEntry_ReadBlocking.
-02030338 mirrors category/mode allocation but ordinary heaps force tail direction0; mode1 uses0211445c. That method calls02086540, which takes a span from freeRange.address+freeRange.size-size (tail), unlike020864ac taking from freeRange.address. Other resource modes preserve fixed pool policy. Mem_AllocTailByCategory describes intended allocation side without naming unknown pool regions.

## Dropped row

020290b4 compound-key lookup is exact but runtime-node ownership remains unproven. It finds nodes by runtimeID and definition+0x9c under current graphical runtime context. Trace node construction and definition format; do not choose Effect/Animation terminology based on proximity to position-curve code.

## Checks

18 outputs preserve input order; accepted names valid/unique across B3+B4 and absent from current main and naming-tree config/include. No collisions found. Root handles source application and SHA1 gate.


# C3 verified naming evidence

44 rows:3 keep,36 fix,5 drop. All44 original matched sources read independently; relevant callees, callers and data consumers below establish accepted meanings. No source/configuration/docs/tools changes, git or builds. Only build research outputs written.

## Verification model

Initial assumptions to test: pointer getters might name a whole block when callers use one array; scalar offsets may hide callbacks, colors or counters; superficially similar state fields may belong to different systems. Resolved by the concrete consumers below. Two proposal errors were caught:020d3a5c is not the queue count and020fad98 reads+0xc, not+0xfc. Unresolved domain classifications were dropped rather than converted to offset labels.

## Unit arrays and saved data

- 020bca94 returns the eighteen0x48-byte battle-slot array base. 020b5874 selects entry(id-1), and020b546c iterates all slots using BattleSlot_GetProperty(slot,0x4a) for the reciprocal unit pointer. Name BattleSlot_GetArray.
- 020bca88 returns data_021310b0, an eighteen-pointer live unit table. 020b8c0c inserts into its first empty slot;020b8c48 removes a pointer. 0205d6ec uses Unit_GetProperty(unit,1) to get battle coordinates and searches tile occupancy;02068bb0 compares Unit_GetBattleSlotProperty x/y. Name Battle_GetUnitTable, not an actor/render table.
- 020bd280 returns main-save-block+0x80. 020bb110/020bc078 iterate24 records at stride0x11c, calling per-unit ability/property routines. 020b98a0 selects this array for roster category0 and020ba044 encodes its index separately from the secondary12-unit and6-short-record arrays. Name UnitRoster_GetArray. This does not classify all subsequent saved fields after the roster or retroactively assign a whole-block role.
- 020a0c74 returns saved metadata+4. Its word controls text, image and selection behavior; no complete option-domain name was accepted. Next leads020a0c28 reset flags,02108524 reads a filtering preference, and setters in the corresponding configuration UI remain to be traced.

## Resource/UI fundamentals

- 020e501c is the three-argument default wrapper for020e4b98's resource-loader factory. 020e4b98 returns immediately when resources are present, otherwise creates a handler020e40bc loader. Fourth argument is callback data set tozero by this wrapper. Name ResourceLoad_Start.
- 020a2d04 releases a cached DST texture via020a35a0 then decrements cache occupancy. 020a35a0 detaches a pending request, releases texture/palette allocations and clears associated pointers/flags. Name UiTexture_Release.
- 020a37dc returns one palette slot address from cached texture+0x3c, stride8. 020b05dc adds palette-bank stride,020b0734 writes the address to0x040004ac;020a42d0 uses it the same way. Name UiTexture_GetPaletteAddress.
- 020a4850 constructs the default020a4818 request. 020a4818 initializes a load descriptor then020a477c formats the directly inspected literal menu/dsl_bin/%s/%s_dsl.bin at existing arm9 address0x0211d140. Name UiLayout_Load.
- 020b27c4 sets UI object+0x68 and marks root sorting or parent-child sorting dirty. 020b1a94 sorts root priorities;020b249c sorts child priorities, and render traversal follows those arrays. Name UiObj_SetDrawPriority.
- data_02131644 stores several UI object handles, not just the panel pool. Field+0x14 holds that pool, while+0/+8/+0x10/+0x1c hold distinct window objects in their lifecycle handlers. Name gUiWindows deliberately avoids a guessed feature/scene owner.

## UI list, images, numbers and text

- 020b3790 sets UI list+0xc8 callback. 020b3208 calls it once per visible cell with(data,elementContainer,renderState,index), then draws that cell. Name UiList_SetItemDrawCallback. 020b3684 creates this list structure and initial callback.
- 020b3968 reads child-window+0x34 visible rows. 020b38ec sets the same byte and makes list height equal rowHeight*visibleRows. 0210b8fc uses it to clamp the scrolling first row. Name UiList_GetVisibleRowCount.
- 020e0bfc finds a panel by ID then020de878 sets child element+8 bit27 to(flag==0). 020b13b4 halves brightness when this bit is set. This is distinct from visibility(bit22) and from unrelated unit-actor flags. Name UiTextPanel_SetNormalBrightnessById; no input-enabled claim was made.
- 020e0cf0 finds a panel then020deaac maps its show/active/hide lifecycle to the public state code. Name UiTextPanel_GetStateById.
- 020e0efc stores a coordinate pair in panel-manager+0x7c+group*4. 020de63c adds that pair to default panel layout coordinates, including a special override pair. Name UiTextPanel_SetGroupOffset.
- 020a4e88 is an indexed BGR555 color getter, not a generic u16 table. 020b0734 obtains these colors, combines their channels in020b0654 and writes them to geometry color register0x04000480. Other users set text/image colors from the same table. Name UiColor_Get.
- 020afc78 delegates to020b0c0c using the parent number group's digit count, image-base index and padding flag. 020b0c0c decimal-formats/clamps the value and sets each child's texture rectangle index for the digit or hides blank positions. Name UiNumber_SetValue.
- 020b02dc stores a text pointer and an auxiliary field, allocates decoded-character-count*64 bytes and redraws glyphs via0204d4f8. 0204aa60 parses text control codes to count rendered characters;0204d4f8 rasterizes glyphs. Name UiText_SetString. The stored third-argument field's semantic meaning is unproved; it is unused in0204d4f8, so it is not labeled length.
- 020b020c obtains its string through Msg_GetString and follows the same rendering path. Name UiText_SetMessage. Message0xffff clears the stored string fields.
- 020b039c wraps020aff20, which releases owned text rendering allocations, resets its handle to-1 and clears string/render-state fields. Name UiText_Clear. This clears content rather than destroying the UI element.
- 02091a9c sets the first dynamic-text argument, read by02091a8c. The substitution dispatcher020fa2ac uses it to produce unit names, item/ability/message strings depending on the text control code;02049b38 uses the same context for related message handling. Secondary argument access02091b10 supplies paired substitutions. Name Text_SetPrimaryArgument; no concrete gameplay object type assumed for its value.

## Event queue and unresolved progress field

The saved block from020d3a48 is mainSave+0x2674. Its firstu16 is read by020d3a5c and written by020d3a6c. The queue count is a distinct signed byte+7 read by020d3afc; entries begin+8, six s16 indexes. 020d3a80 appends;020d3aa4 shifts/removes first;020d3aec returns first;020d3b0c clears it. 02091074 executes the first index via020991d4, waits for the script object to finish, then removes it. 020991d4 selects bytecode from an offset table and the script executor020992b4. Thus020d3a80 -> EventScript_Enqueue. The firstu16 is used in unlock/progression comparisons but its exact role is unproved, so020d3a5c was dropped rather than kept as Queue_GetCount.

## Effect records, rendering and fog

- 020d0fe0 scans eighteen20-byte records at context+0x21c by actor pointer in the first word. 020d1e80 uses each match to interpolate actor palette buffers. 020d29d4 restores/upload-copies those palettes and frees the temporary buffers. Name BattleEffect_FindActorPaletteRecord.
- 020fad98 reads record+0xc. The proposal's +0xfc wording is incorrect. 020fae00 dereferences its packed record for4-bit gridx/y;020fa81c reads an object kind field and creates/removes its map representation. 020face4 removes the list node and returns the same packed data. Name BattleMapObject_GetTileData; no trap/chest/terrain gameplay category guessed.
- 020f94f8 tests geometry busy and VBlank timing, alternates POWCNT display routing, bank assignments and display capture source while advancing parity. 020a082c selects the corresponding projection for opposite screen halves. Name corrected to verb-first DualScreen3D_SwapOnVBlank. Existing IsEnabled and gDualScreen3D names are supported.
- 020a082c configures projection and view transforms by scene and dual-screen parity. Scene3D_SetupProjection kept.
- 020d602c dispatches020d52e0 gradient strips and020d4be0 textured quads using map viewport state. Caller0208f990 checks Map_IsLoaded and its relevant layer flag. The screenshot/gameplay content and front/back placement are unproved, so neutral Scene3D_DrawScreenLayers replaces overlay/background speculation.
- 020d6d4c interpolates color/alpha to fog register0x04000358, interpolates density to an eight-word table, and02004fa8 writes that table to0x04000360. It also updates map-layer and battle-actor fog bits. Name Fog_UpdateParameters covers the complete behavior instead of only color.
- data_02131178 is the eight-entry hit-rectangle-set registry proved in C1/C2:020ca90c uses it to block points overlapped by another enabled set. Name gHitRectRegistry.

## Global help window lifecycle

020e1494 creates a message/item-description window: Msg_CopyRecord or020e11dc description formatting supplies text, then02054da8 creates its object handle in data_0211e0ec+8. 020e1708 updates or replaces it through a yielding task;byte+1 tracks whether replacement is idle. Obj_GetStateById returns6 for a missing object. 0204fa24 proves state1 showing,state2 show-complete,state3 fully open/input handling,state4 hiding,state5 hide-complete. This supports HelpWindow_IsCreated,GetState,IsClosed,IsReady and RequestClose for020e113c/020e11c4/020e115c/020e1190/020e10c8. RequestClose uses02053754, which initiates hiding and retains the caller handle pointer for eventual clearing; it does not synchronously free the window.

## Sound and NC tilemaps

- 020a2918 binds handle+0x20 to literal menu_common and handle+0x24 to battle_common. 020a28c8 wraps each with literal sound/common/%s.sdat, directly inspected in existing arm9 bytes at0x0211d08c/+0x18/+0x24. 02042460 starts the selected sound sequence. Thus020a2ae8=Sound_PlayMenuEffect and020a2b0c=Sound_PlayBattleEffect, backed by archive names rather than button-sound inference.
- 021022bc completes NC archive loads with a four-word header and payload at+16. 0210241c uploads the payload through GXS_LoadBG0Scr/BG2Scr/BG3Scr;021025a8 optionally clears the screen-map VRAM and disposes it. Name MenuGraphics_FinishTilemapLoad.
- 02094160 resolves encoded selector ranges into unit records. Callees020b57b0/020b5860/Unit_GetByBattleSlot/020b596c all return the unit pointer in battle-slot property0x4a;selector0x7f uses current-unit pointer at Battle_GetContext()+0xc918. Name Unit_ResolveSelector.

## Remaining gaps and next investigation

Five dropped rows carry concrete follow-up leads in the TSV: saved preference flag domain020a0c74, saved progression field020d3a5c, unidentified subsystem-state getter020adbe4, compound unit predicate020c37a8, mode setter020a0798. Relevant state-machine/consumer names are recorded without guessed gameplay names. Additional unproposed neighborhood leads are listed separately in C_main_high_03_leads.tsv for later targeted verification; they are not rename-application rows.

## Completion checks

44 inputs have44 corresponding ordered output rows;39 accepted identifiers are valid and unique. Checked current main and naming-worktree symbol files, include/types.h and all other queued naming-pass1 output names: no collisions. No source renaming or build verification performed; those remain the integrator's steps. This completes only C3 verification, not the broader naming campaign.


# Additional SDK names: bounded pass 01

60 additional symbols: 57 keep, 3 fix, 0 drop. `python3 tools/rename.py check build/research/names/naming-pass1/sdk_extra_01_out.tsv` reports `60 valid, 0 refused`. Source symbols are distinct from all other completed output/extras TSV accepted rows. No source/config/docs edits, git operations, builds or subagents.

Every local function body was read. Matched C and preserved ROM assembly establish behavior and argument order; caller evidence appears below. SDK reference function definitions were read directly from the indicated source files. A descriptive scoped name replaces three generic SDK static names (`InitPXI`, `AllocCommand`, `IsCommandAvailable`).

## ABI details

- `func_02007034` has six arguments: thread, function, argument, stack, size, priority, matching OS_CreateThread. Its caller in func_02006eec passes the idle-thread callback and its stack/size/priority.
- `func_020072bc` matched C intentionally calls an unprototyped helper without source arguments. Existing `build/arm9.bin` was inspected with read-only arm-none-eabi-objdump: it loads `[r0,#0xb0]` into r0, tests it, then branches to func_02008948, proving the sleep-alarm pointer is passed to OS_CancelAlarm.
- `func_020075ac` ignores its entry argument. OS_InitThread passes it as the function argument of six-argument OS_CreateThread, establishing thread-entry callback use. Its body enables interrupts and repeatedly halts.
- Message receive/jam flags and ring-buffer positions match the SDK three-argument contracts. FS_LoadArchive has eight arguments in matching order. OS_SetAlarm contains a 64-bit tick argument; the C and caller agree on alarm, ticks, handler and user argument.

## Per-symbol evidence

### func_02006c34 → OSi_GetUnusedThreadId

No-argument monotonic thread-ID allocation is consumed by the verified six-argument thread creator.

- Local body: `src/main/func_02006c34.c`.
- SDK definition: [OSi_GetUnusedThreadId](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L82).
- Caller: `src/main/func_02007034.c:44`: `id = func_02006c34();`.

### func_02006cf8 → OSi_RemoveSpecifiedLinkFromQueue

Queue/thread helper finds the specified thread and updates both links and queue endpoints.

- Local body: `src/main/func_02006cf8.c`.
- SDK definition: [OSi_RemoveSpecifiedLinkFromQueue](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L149).
- Caller: `src/main/func_020071e4.c:30`: `func_02006cf8(t->q78, t);`.
- Caller: `src/main/func_02007240.c:37`: `func_02006cf8(t->q78, t);`.

### func_02006d4c → OSi_RemoveMutexLinkFromQueue

One mutex-queue argument pops its head, repairs previous pointer and clears tail when empty.

- Local body: `src/main/func_02006d4c.c`.
- SDK definition: [OSi_RemoveMutexLinkFromQueue](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L182).
- Caller: `src/main/func_02007a54.c:18`: `M *m = func_02006d4c(&t->head);`.

### func_02006d7c → OSi_InsertThreadToList

One thread argument is inserted into the global list sorted by priority.

- Local body: `src/main/func_02006d7c.c`.
- SDK definition: [OSi_InsertThreadToList](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L221).
- Caller: `src/main/func_02007034.c:49`: `func_02006d7c(t);`.
- Caller: `src/main/func_02007414.c:39`: `func_02006d7c(t);`.

### func_02006ddc → OSi_RemoveThreadFromList

One thread argument is unlinked from the global singly linked thread list.

- Local body: `src/main/func_02006ddc.c`.
- SDK definition: [OSi_RemoveThreadFromList](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L240).
- Caller: `src/main/func_020071e4.c:32`: `func_02006ddc(t);`.
- Caller: `src/main/func_02007240.c:39`: `func_02006ddc(t);`.

### func_02006eec → OS_InitThread

No-argument initialization establishes launcher/current thread, stack sentinels and the ready idle thread.

- Local body: `src/main/func_02006eec.c`.
- SDK definition: [OS_InitThread](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L295).
- Caller: `src/main/func_0201e0ac.c:42`: `func_02006eec();`.
- Caller: `src/main/func_02007bf4.c:32`: `func_02006eec();`.

### func_02007034 → OS_CreateThread

Thread/function/argument/stack/size/priority parameters initialize context, stack sentinels, links and destructor.

- Local body: `src/main/func_02007034.c`.
- SDK definition: [OS_CreateThread](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L380).
- Caller: `src/main/func_02006eec.c:77`: `func_02007034(data_0211e9d8, func_020075ac, 0, data_0211ec20, 0xc8, 0x1f);`.
- Caller: `src/main/func_0201f5bc.c:24`: `func_02007034(data_02127634, func_0201f850, 0, data_02126e30 + 0x804, 0x800, 0x12);`.
- Caller: `src/main/func_02010efc.c:19`: `func_02007034(a, (void *)func_02010f9c, a, data_02121990, 0x400, 0x14);`.

### func_02007130 → OS_ExitThread

No-argument exit disables interrupts then exits the current thread with null destructor argument.

- Local body: `src/main/func_02007130.c`.
- SDK definition: [OS_ExitThread](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L451).
- Caller: `src/main/func_02007034.c:58`: `t->f3c = (u32)func_02007130;`.
- Caller: `src/main/func_02010f9c.c:52`: `func_02007130();`.

### func_02007150 → OSi_ExitThread_ArgSpecified

Thread/argument helper switches to the destructor stack when configured, otherwise invokes thread exit directly.

- Local body: `src/main/func_02007150.c`.
- SDK definition: [OSi_ExitThread_ArgSpecified](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L463).
- Caller: `src/main/func_02007130.c:11`: `func_02007150(data_0211e9a4.cur, 0);`.

### func_020071ac → OSi_ExitThread

One destructor argument is delivered to the current thread destructor before final destruction.

- Local body: `src/main/func_020071ac.c`.
- SDK definition: [OSi_ExitThread](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L480).
- Caller: `src/main/func_02007150.c:19`: `func_0200762c(t, func_020071ac, data_0211e9a4.f1c);`.
- Caller: `src/main/func_02007150.c:25`: `func_020071ac(x);`.

### func_020071e4 → OSi_ExitThread_Destroy

Current-thread teardown unlocks mutexes, unlinks queues, marks terminated, wakes joiners and reschedules.

- Local body: `src/main/func_020071e4.c`.
- SDK definition: [OSi_ExitThread_Destroy](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L498).
- Caller: `src/main/func_020071ac.c:20`: `func_020071e4();`.
- Caller: `src/main/func_02007240.c:31`: `func_020071e4();`.

### func_02007240 → OS_DestroyThread

One thread argument tears down mutexes, sleep alarm and queues before marking terminated and rescheduling.

- Local body: `src/main/func_02007240.c`.
- SDK definition: [OS_DestroyThread](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L567).
- Caller: `src/main/func_0201dfac.c:29`: `func_02007240(data_02125e50 + off);`.

### func_020072bc → OSi_CancelThreadAlarmForSleep

ROM assembly loads thread+0xb0 as the argument of alarm cancellation when nonzero.

- Local body: `src/main/func_020072bc.c`.
- SDK definition: [OSi_CancelThreadAlarmForSleep](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L725).
- Caller: `src/main/func_02007240.c:35`: `func_020072bc(t);`.

### func_020073b4 → OS_SelectThread

No-argument selection returns the first global thread whose state is ready.

- Local body: `src/main/func_020073b4.c`.
- SDK definition: [OS_SelectThread](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L872).
- Caller: `src/main/OSi_RescheduleThread.c:43`: `next = func_020073b4();`.

### func_020073f8 → OS_SetThreadStackWarningOffset

Thread/offset helper stores warning offset and writes SDK warning sentinel at stackTop+offset.

- Local body: `src/main/func_020073f8.c`.
- SDK definition: [OS_SetThreadStackWarningOffset](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L1055).
- Caller: `src/main/func_0201e0ac.c:44`: `func_020073f8(data_0211e9c8[1], a);`.

### func_02007414 → OS_SetThreadPriority

Thread/priority helper rejects missing or idle threads, reorders changed priorities and reschedules.

- Local body: `src/main/func_02007414.c`.
- SDK definition: [OS_SetThreadPriority](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L1069).
- Caller: `src/main/func_0200f2c8.c:9`: `func_02007414((Obj *)(g + 0x44), *(u32 *)(g + 0x108));`.

### func_020074bc → OS_Sleep

Milliseconds argument becomes tick duration for a local alarm that suspends and later wakes the current thread.

- Local body: `src/main/func_020074bc.c`.
- SDK definition: [OS_Sleep](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L1115).
- Caller: `src/main/func_0201edbc.c:39`: `func_020074bc(300);`.

### func_02007564 → OSi_SleepAlarmCallback

Thread-pointer-pointer callback clears the waiting pointer and sleep-alarm field before waking the thread.

- Local body: `src/main/func_02007564.c`.
- SDK definition: [OSi_SleepAlarmCallback](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L1139).
- Caller: `src/main/func_020074bc.c:27`: `func_020088dc(alarm, ((u64)ms * 0x82ea) >> 6, func_02007564, &t);`.

### func_02007584 → OS_SetSwitchThreadCallback

One callback argument replaces the thread-switch callback under IRQ exclusion and returns the previous callback.

- Local body: `src/main/func_02007584.c`.
- SDK definition: [OS_SetSwitchThreadCallback](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L1150).
- Caller: `src/main/func_02006eec.c:76`: `func_02007584(0);`.

### func_020075ac → OSi_IdleThreadProc

Thread-entry callback enables interrupts and loops forever on OS_Halt; OS_InitThread supplies it as idle entry.

- Local body: `src/main/func_020075ac.c`.
- SDK definition: [OSi_IdleThreadProc](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L1163).
- Caller: `src/main/func_02006eec.c:77`: `func_02007034(data_0211e9d8, func_020075ac, 0, data_0211ec20, 0xc8, 0x1f);`.

### func_020075bc → OS_DisableScheduler

No-argument helper increments the scheduler-disable nesting count under IRQ exclusion and returns its prior value.

- Local body: `src/main/func_020075bc.c`.
- SDK definition: [OS_DisableScheduler](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L1180).
- Caller: `src/main/func_020071e4.c:27`: `func_020075bc();`.
- Caller: `src/main/func_02007240.c:33`: `func_020075bc();`.

### func_020075f0 → OS_EnableScheduler

No-argument helper decrements a nonzero scheduler-disable nesting count and returns its prior value.

- Local body: `src/main/func_020075f0.c`.
- SDK definition: [OS_EnableScheduler](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L1193).
- Caller: `src/main/func_020071e4.c:35`: `func_020075f0();`.
- Caller: `src/main/func_02007240.c:42`: `func_020075f0();`.

### func_02007624 → OS_SetThreadDestructor

Thread/destructor arguments store the destructor at the field consumed by OSi_ExitThread.

- Local body: `src/main/func_02007624.c`.
- SDK definition: [OS_SetThreadDestructor](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c#L1227).
- Caller: `src/main/func_02007034.c:63`: `func_02007624(t, 0);`.

### func_02007760 → OS_InitMessageQueue

Queue/buffer/count parameters clear sender and receiver wait queues and initialize ring-buffer state.

- Local body: `src/main/func_02007760.c`.
- SDK definition: [OS_InitMessageQueue](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_message.c#L4).
- Caller: `src/ov013/func_ov013_02135ddc.c:92`: `func_02007760(data_ov013_0213f5c8, data_ov013_0213f5e8, 10);`.

### func_0200781c → OS_ReceiveMessage

Queue/output/flags parameters optionally block, remove the first ring-buffer message and wake senders.

- Local body: `src/main/func_0200781c.c`.
- SDK definition: [OS_ReceiveMessage](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_message.c#L42).
- Caller: `src/ov013/func_ov013_02136048.c:11`: `if (func_0200781c(data_ov013_0213f5c8, (void **)&p, 0) == 0) return 0;`.
- Caller: `src/main/func_0201be3c.c:27`: `while (func_0200781c(data_0212477c, 0, 0) != 0) {`.

### func_020078c0 → OS_JamMessage

Queue/message/flags parameters optionally block and prepend a message by decrementing the ring-buffer first index.

- Local body: `src/main/func_020078c0.c`.
- SDK definition: [OS_JamMessage](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_message.c#L70).
- Caller: `src/ov013/func_ov013_02136048.c:14`: `func_020078c0(data_ov013_0213f5c8, p, 1);`.

### func_0200795c → OS_InitMutex

One mutex argument clears its thread wait queue, owner and recursion count.

- Local body: `src/main/func_0200795c.c`.
- SDK definition: [OS_InitMutex](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_mutex.c#L8).
- Caller: `src/main/func_0200e0cc.c:42`: `func_0200795c(&data_02120a34);`.
- Caller: `src/main/func_02009db8.c:10`: `func_0200795c(&gSndMutex);`.

### func_02007a54 → OSi_UnlockAllMutex

One thread argument drains its owned-mutex queue, clears ownership/count and wakes each mutex queue.

- Local body: `src/main/func_02007a54.c`.
- SDK definition: [OSi_UnlockAllMutex](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_mutex.c#L69).
- Caller: `src/main/func_020071e4.c:28`: `func_02007a54(t);`.
- Caller: `src/main/func_02007240.c:34`: `func_02007a54(t);`.

### func_02007a90 → OSi_EnqueueTail

Thread/mutex arguments append the mutex to that thread owned-mutex list, updating both endpoints.

- Local body: `src/main/func_02007a90.c`.
- SDK definition: [OSi_EnqueueTail](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_mutex.c#L124).
- Caller: `src/main/OS_LockMutex.c:26`: `func_02007a90(t, m);`.

### func_02007ab4 → OSi_DequeueItem

Thread/mutex arguments remove the mutex from that thread owned-mutex list, updating both endpoints.

- Local body: `src/main/func_02007ab4.c`.
- SDK definition: [OSi_DequeueItem](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_mutex.c#L157).
- Caller: `src/main/OS_UnlockMutex.c:20`: `func_02007ab4(t, m);`.

### func_02008760 → OS_InitAlarm

No-argument initializer reserves timer 1, clears the alarm queue once and disables its IRQ.

- Local body: `src/main/func_02008760.c`.
- SDK definition: [OS_InitAlarm](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alarm.c#L43).
- Caller: `src/main/func_0201d8b4.c:33`: `func_02008760();`.

### func_020087a0 → OS_CreateAlarm

One alarm argument clears its handler and tag fields, matching SDK os_alarm.c.

- Local body: `src/main/func_020087a0.c`.
- SDK definition: [OS_CreateAlarm](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alarm.c#L85).
- Caller: `src/main/func_020074bc.c:23`: `func_020087a0(alarm);`.

### func_020087b0 → OSi_InsertAlarm

Alarm/fire-tick arguments compute the next periodic deadline and insert in sorted order, rearming timer for a new head.

- Local body: `src/main/func_020087b0.c`.
- SDK definition: [OSi_InsertAlarm](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alarm.c#L94).
- Caller: `src/main/func_020089e0.c:49`: `func_020087b0(a, 0);`.
- Caller: `src/main/func_020088dc.c:27`: `func_020087b0(a, t + OS_GetTick());`.

### func_020088dc → OS_SetAlarm

Alarm/tick-delay/handler/argument parameters install a one-shot alarm at OS_GetTick plus delay.

- Local body: `src/main/func_020088dc.c`.
- SDK definition: [OS_SetAlarm](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alarm.c#L144).
- Caller: `src/main/func_020074bc.c:27`: `func_020088dc(alarm, ((u64)ms * 0x82ea) >> 6, func_02007564, &t);`.

### func_02008948 → OS_CancelAlarm

One alarm argument is removed from the queue, with head timer rearming and handler/period clearing.

- Local body: `src/main/func_02008948.c`.
- SDK definition: [OS_CancelAlarm](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alarm.c#L198).
- Caller: `src/main/func_020072bc.c:12`: `func_02008948();`.

### func_02009e18 → SND_CommandInit

No-argument initializer links all 256 command packets, initializes tags/shared work and submits the shared-work command.

- Local body: `src/main/func_02009e18.c`.
- SDK definition: [SND_CommandInit](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_command.c#L61).
- Caller: `src/main/func_02009db8.c:11`: `func_02009e18();`.

### func_0200a360 → SND_CountFreeCommand

No-argument helper counts nodes on the free command list under IRQ exclusion.

- Local body: `src/main/func_0200a360.c`.
- SDK definition: [SND_CountFreeCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_command.c#L365).
- Caller: `src/main/func_0200a3d8.c:5`: `s32 a = func_0200a360();`.

### func_0200a39c → SND_CountReservedCommand

No-argument helper counts nodes on the reserved command list under IRQ exclusion.

- Local body: `src/main/func_0200a39c.c`.
- SDK definition: [SND_CountReservedCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_command.c#L381).
- Caller: `src/main/func_0200a3d8.c:6`: `return 0x100 - a - func_0200a39c();`.

### func_0200a3d8 → SND_CountWaitingCommand

No-argument helper returns the 256-packet capacity minus free and reserved packet counts.

- Local body: `src/main/func_0200a3d8.c`.
- SDK definition: [SND_CountWaitingCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_command.c#L397).
- Caller: `src/main/SND_AllocCommand.c:15`: `if (func_0200a3d8() > 0) {`.

### func_0200a418 → SndCommand_InitPxi

No-argument sound helper registers the tag-7 callback and waits for ARM7 readiness when command support is available.

- Local body: `src/main/func_0200a418.c`.
- SDK definition: [InitPXI](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_command.c#L605).
- Caller: `src/main/func_02009e18.c:19`: `func_0200a418();`.

### func_0200a4a0 → SndCommand_AllocFreePacket

No-argument helper removes the free-list head under IRQ exclusion and clears its tail when exhausted.

- Local body: `src/main/func_0200a4a0.c`.
- SDK definition: [AllocCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_command.c#L626).
- Caller: `src/main/SND_AllocCommand.c:11`: `u32 r = func_0200a4a0();`.
- Caller: `src/main/SND_AllocCommand.c:18`: `u32 r = func_0200a4a0();`.
- Caller: `src/main/SND_AllocCommand.c:28`: `} while (func_0200a4a0() == 0);`.

### func_0200a4e8 → SndCommand_IsAvailable

No-argument support probe returns true outside emulation or tests the SDK emulator command-support register.

- Local body: `src/main/func_0200a4e8.c`.
- SDK definition: [IsCommandAvailable](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_command.c#L646).
- Caller: `src/main/SND_AllocCommand.c:9`: `if (func_0200a4e8() == 0) return 0;`.
- Caller: `src/main/func_0200a418.c:9`: `if (func_0200a4e8() == 0) return;`.

### func_0200beec → FS_InitArchive

Clears the entire archive record and initializes its synchronous/status wait queues.

- Local body: `src/main/func_0200beec.c`.
- SDK definition: [FS_InitArchive](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c#L236).
- Caller: `src/main/func_0200c6d8.c:40`: `func_0200beec(data_02120974);`.

### func_0200bf18 → FS_FindArchive

Name/length parameters pack a case-folded archive name and search the registered archive list under IRQ exclusion.

- Local body: `src/main/func_0200bf18.c`.
- SDK definition: [FS_FindArchive](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c#L270).
- Caller: `src/main/func_0200bf58.c:31`: `if (func_0200bf18(a, b) == 0) {`.
- Caller: `src/main/func_0200c170.c:60`: `p = func_0200bf18(path, i);`.

### func_0200bf58 → FS_RegisterArchiveName

Archive/name/length arguments reject duplicates, append archive registration and initialize the first current directory.

- Local body: `src/main/func_0200bf58.c`.
- SDK definition: [FS_RegisterArchiveName](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c#L260).
- Caller: `src/main/func_0200c6d8.c:41`: `func_0200bf58(data_02120974, data_0211b9a0, 3);`.

### func_0200c00c → FS_LoadArchive

Archive/base/FAT/FAT-size/FNT/FNT-size/read/write arguments set archive tables and callbacks and mark it loaded.

- Local body: `src/main/func_0200c00c.c`.
- SDK definition: [FS_LoadArchive](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c#L327).
- Caller: `src/main/func_0200c6d8.c:49`: `func_0200c00c(data_02120974, 0, 0, 0, 0, 0, func_0200c6c8, func_0200c654);`.
- Caller: `src/main/func_0200c6d8.c:55`: `func_0200c00c(data_02120974, 0, v2, p->f20c, v1, p->f204,`.

### func_0200c07c → FS_SetArchiveProc

Archive/callback/flags arguments set the command hook, clearing callback or flags when either is absent.

- Local body: `src/main/func_0200c07c.c`.
- SDK definition: [FS_SetArchiveProc](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c#L516).
- Caller: `src/main/func_0200c6d8.c:48`: `func_0200c07c(data_02120974, func_0200c6d0, -1);`.
- Caller: `src/main/func_0200c6d8.c:52`: `func_0200c07c(data_02120974, func_0200c65c, 0x602);`.

### func_0200c09c → FS_NotifyArchiveAsyncEnd

Archive/result arguments complete the active command and continue async work or wake synchronous waiters.

- Local body: `src/main/func_0200c09c.c`.
- SDK definition: [FS_NotifyArchiveAsyncEnd](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c#L528).
- Caller: `src/main/func_0200c5e8.c:14`: `func_0200c09c(a, v);`.

### func_0200c120 → FS_Init

One default-DMA argument initializes the filesystem once through the ROM archive initializer.

- Local body: `src/main/func_0200c120.c`.
- SDK definition: [FS_Init](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_file.c#L28).
- Caller: `src/main/func_0201d8b4.c:43`: `func_0200c120(2);`.

### func_0200c170 → FSi_FindPath

File/path/file-ID-output/directory-output arguments resolve archive prefixes/current directory and dispatch FINDPATH.

- Local body: `src/main/func_0200c170.c`.
- SDK definition: [FSi_FindPath](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_file.c#L76).
- Caller: `src/main/FS_ConvertPathToFileID.c:12`: `return func_0200c170(&x, b, a, 0) != 0;`.

### func_0200c370 → FS_OpenFileDirect

File/archive/top/bottom/file-index arguments issue OPENFILEDIRECT then mark the handle as a file.

- Local body: `src/main/func_0200c370.c`.
- SDK definition: [FS_OpenFileDirect](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_file.c#L227).
- Caller: `src/main/func_0200c8a0.c:45`: `if (!func_0200c370(&b, c, (u32)r6 + off, (u32)r6 + r7, -1)) {`.

### func_0200c4ac → FS_WaitAsync

One file argument waits for command completion or takes synchronous ownership, then returns command success.

- Local body: `src/main/func_0200c4ac.c`.
- SDK definition: [FS_WaitAsync](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_file.c#L319).
- Caller: `src/main/FSi_ReadFileCore.c:37`: `if (func_0200c4ac(o) != 0) {`.

### func_02000c78 → MTX_Identity22_

One destination argument receives fixed-point diagonal 0x1000 and zero off-diagonal entries; exact SDK assembly.

- Local body: `src/main/func_02000c78.s`.
- SDK definition: [MTX_Identity22_](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx22.c#L12).
- Caller: `src/main/func_0204a758.c:18`: `func_02000c78(data_02129984);`.

### func_02000c9c → MTX_Concat22

Left/right/output matrix arguments multiply 2x2 fixed-point matrices with temporary output when aliasing the right input.

- Local body: `src/main/func_02000c9c.c`.
- SDK definition: [MTX_Concat22](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx22.c#L111).
- Caller: `src/main/func_020e81bc.c:96`: `func_02000c9c(&v, m, &v);`.

### func_02000d4c → MTX_Identity33_

One destination argument receives three fixed-point unit diagonal entries and six zero entries; exact SDK assembly.

- Local body: `src/main/func_02000d4c.s`.
- SDK definition: [MTX_Identity33_](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx33.c#L12).
- Caller: `src/main/func_0208c688.c:9`: `func_02000d4c();`.

### func_02000d70 → MTX_Copy33To44_

Source/destination arguments expand three matrix rows with zero fourth components and append homogeneous unit row; exact SDK assembly.

- Local body: `src/main/func_02000d70.s`.
- SDK definition: [MTX_Copy33To44_](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx33.c#L40).
- Caller: `src/ov000/func_ov000_01ffb53c.c:116`: `func_02000d70(a1, (u8 *)r4 + 0x14);`.
- Caller: `src/ov000/func_ov000_01ffc3f8.c:110`: `func_02000d70(a1, (u8 *)r4 + 0x14);`.

### func_02000e98 → MTX_RotAxis33

Destination/axis/sine/cosine arguments construct the SDK fixed-point arbitrary-axis rotation matrix.

- Local body: `src/main/func_02000e98.c`.
- SDK definition: [MTX_RotAxis33](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx33.c#L172).
- Caller: `src/main/func_02034164.c:138`: `func_02000e98(m, axis, data_02114774[ang], cs);`.

### func_02000ff0 → MTX_Inverse33

Source/destination arguments compute fixed-point cofactors, reject zero determinant and return the inverse with alias protection.

- Local body: `src/main/func_02000ff0.c`.
- SDK definition: [MTX_Inverse33](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx33.c#L212).
- Caller: `src/main/func_02031dbc.c:339`: `func_02000ff0(&l.me4, &l.mc0);`.

### func_020012e0 → MTX_Concat33

Left/right/output matrix arguments compute fixed-point 3x3 multiplication with right-input alias protection.

- Local body: `src/main/func_020012e0.c`.
- SDK definition: [MTX_Concat33](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx33.c#L276).
- Caller: `src/main/func_02031dbc.c:294`: `func_020012e0(&l.m144, &l.m9c, &l.m144);`.

### func_02002da0 → VEC_CrossProduct

Vector/vector/output arguments compute all three rounded fixed-point cross-product components before storing them.

- Local body: `src/main/func_02002da0.c`.
- SDK definition: [VEC_CrossProduct](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_vec.c#L73).
- Caller: `src/main/MTX_LookAt.c:20`: `func_02002da0(up, &v, &m);`.
- Caller: `src/main/MTX_LookAt.c:22`: `func_02002da0(&v, &m, &w);`.


# Resource data naming evidence

Read-only investigation; 60 curated anonymous data symbols. No source/configuration edits.

Exoskeleton SCAN: HANDOFF and current symbol models establish complete matching sources and anonymous data labels. Initial assumptions: labels may denote NUL-terminated paths; file/archive argument roles need verification. Confidence was medium. VERIFY: every row below was decoded from `tools.match.module_image` at the address returned by `load_symbols`, then checked in its actual caller and file/archive helper. All 60 assumptions confirmed; no type inferred from a neighboring label.

Common proof: `FileEntry_Open` calls `FileEntry_Alloc`; allocator passes its path to `func_0201fa3c`, which calls `strlen` and resource-directory lookup. `func_0201fce4` takes an index table, archive path and member ID, deriving that member's offset/size. `func_0201ffa4` starts read and waits for completion. `func_0208acf4` opens a file then starts asynchronous read; `func_0208aca4` opens/allocates/reads synchronously; `func_0208adfc` opens indexed archive member and starts asynchronous read. `func_020a3f8c` reads a whole named file; `func_020a3ce8` wraps that read; `func_020a4004` opens/reads indexed members; `func_020a3d14` wraps member loading. These bodies were read directly.

Language proof: `func_0201d63c` returns `data_02125a1c[2]`; `func_0201d65c` maps that same byte to directory strings. Names retain file acronyms (CG/SST/Na/Dsl/Atl/NC/MIDI/SE) without expanding uncertain meanings.

## data_0211c078 → gUnitCgRomIndexPath

- Address: `0x0211c078` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[32]. Bytes decode to `char/rom/rom_idx/UnitCg.rom_idx`.
- Consumer: `src/main/func_0203c8b0.c:15`; FileEntry_Open -> size/allocation -> blocking read into data_02128f94.b.
- All non-declaration references in this caller: line 15 `h = FileEntry_Open(data_0211c078);`.

## data_0211c098 → gUnitSstRomIndexPath

- Address: `0x0211c098` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[33]. Bytes decode to `char/rom/rom_idx/UnitSst.rom_idx`.
- Consumer: `src/main/func_0203c8b0.c:21`; FileEntry_Open -> size/allocation -> blocking read into data_02128f94.c.
- All non-declaration references in this caller: line 21 `h = FileEntry_Open(data_0211c098);`.

## data_0211c0bc → gNaUnitAnimTablePath

- Address: `0x0211c0bc` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[25]. Bytes decode to `char/NaUnitAnimTable.bin`.
- Consumer: `src/main/func_0203c9ac.c:13`; FileEntry_Open -> FileEntry_GetSize -> FileEntry_StartRead into callback-allocated buffer.
- All non-declaration references in this caller: line 13 `out[0] = FileEntry_Open(data_0211c0bc);`.

## data_0211c9b4 → gFontUseMojiTablePath

- Address: `0x0211c9b4` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[28]. Bytes decode to `menu/font/UseMoji_table.bin`.
- Consumer: `src/main/func_020842f0.c:12`; FileEntry_Open -> blocking read into font state +0xc.
- All non-declaration references in this caller: line 12 `u32 h = FileEntry_Open(data_0211c9b4);`.

## data_0211c9d0 → gFontUseMojiImagePath

- Address: `0x0211c9d0` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[28]. Bytes decode to `menu/font/UseMoji_image.bin`.
- Consumer: `src/main/func_0208433c.c:12`; FileEntry_Open -> blocking read into font state +0x1c; reads its first halfword.
- All non-declaration references in this caller: line 12 `u32 h = FileEntry_Open(data_0211c9d0);`.

## data_0211c9ec → gFontWidthTablePath

- Address: `0x0211c9ec` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[29]. Bytes decode to `menu/font/FontWidthTable.bin`.
- Consumer: `src/main/func_02084408.c:38`; FileEntry_Open -> blocking read into font state +4.
- All non-declaration references in this caller: line 38 `h = FileEntry_Open(data_0211c9ec);`.

## data_0211ca0c → gFontPalettePath

- Address: `0x0211ca0c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[26]. Bytes decode to `menu/font/fontpalette.bin`.
- Consumer: `src/main/func_02084408.c:44`; FileEntry_Open -> blocking read; first byte counts palettes; copies count*32 palette bytes into two buffers.
- All non-declaration references in this caller: line 44 `h = FileEntry_Open(data_0211ca0c);`.

## data_0211ca28 → gMsgRomIndexPathFmt

- Address: `0x0211ca28` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[33]. Bytes decode to `system/rom/JD_message_rom_%d.idx`.
- Consumer: `src/main/func_02084898.c:20`; OS_SPrintf substitutes current language index; FileEntry_Open -> blocking read into font/message state +0x28.
- All non-declaration references in this caller: line 20 `OS_SPrintf(buf, data_0211ca28, func_0201d63c());`.

## data_0211ca6c → gMsgGroupPakPathFmt

- Address: `0x0211ca6c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[29]. Bytes decode to `system/rom/JD_message_%d.pak`.
- Consumer: `src/main/func_02084bc0.c:23`; OS_SPrintf substitutes language index; func_0201fce4 opens group entry from loaded message index, followed by blocking read.
- All non-declaration references in this caller: line 23 `OS_SPrintf(buf, data_0211ca6c, func_0201d63c());`.

## data_0211cc14 → gMapCtrlAsyncPath

- Address: `0x0211cc14` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20]. Bytes decode to `map/rom/MapCtrl.bin`.
- Consumer: `src/main/func_0208e6cc.c:70`; case 0 passes path to func_0208acf4, which opens file and starts asynchronous read.
- All non-declaration references in this caller: line 70 `if ((void *)data_0212eec0 == 0) data_0212eec0 = (T *)func_0208acf4(data_0212eea8.p->f1c8, 6, (s32)data_0211cc14, 0);`.

## data_0211cc28 → gMapDataIndexAsyncPath

- Address: `0x0211cc28` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20]. Bytes decode to `map/rom/MapData.idx`.
- Consumer: `src/main/func_0208e6cc.c:91`; case 3 passes index path to func_0208acf4 -> FileEntry_Open/FileEntry_StartRead.
- All non-declaration references in this caller: line 91 `if (data_0212eebc == 0) data_0212eebc = func_0208acf4(data_0212eea8.p->f1c8, r4, (s32)data_0211cc28, (void *)r4);`.

## data_0211cc3c → gMapTextureIndexAsyncPath

- Address: `0x0211cc3c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20]. Bytes decode to `map/rom/TexData.idx`.
- Consumer: `src/main/func_0208e6cc.c:93`; case 3 passes index path to func_0208acf4 -> FileEntry_Open/FileEntry_StartRead.
- All non-declaration references in this caller: line 93 `if (data_0212eeb8 == 0) data_0212eeb8 = func_0208acf4(data_0212eea8.p->f1c8, 0, (s32)data_0211cc3c, 0);`.

## data_0211cc50 → gMapPaletteIndexAsyncPath

- Address: `0x0211cc50` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[21]. Bytes decode to `map/rom/PlttData.idx`.
- Consumer: `src/main/func_0208e6cc.c:95`; case 3 passes index path to func_0208acf4 -> FileEntry_Open/FileEntry_StartRead.
- All non-declaration references in this caller: line 95 `if (data_0212eeb4 == 0) data_0212eeb4 = func_0208acf4(data_0212eea8.p->f1c8, 0, (s32)data_0211cc50, 0);`.

## data_0211cc7c → gMapDataArchivePath

- Address: `0x0211cc7c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20]. Bytes decode to `map/rom/MapData.dat`.
- Consumer: `src/main/func_0208e6cc.c:118`; case 5 passes archive path plus loaded MapData index and selected map ID to func_0208adfc -> func_0201fce4/FileEntry_StartRead.
- All non-declaration references in this caller: line 118 `data_0212eea8.p->f1bc = func_0208adfc(((G *)r5)->f1c8, 6, data_0212eebc, data_0211cc7c, r6, 0);`.

## data_0211ccb8 → gMapTextureDataArchivePath

- Address: `0x0211ccb8` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20]. Bytes decode to `map/rom/TexData.dat`.
- Consumer: `src/main/func_0208e6cc.c:139`; case 6 flag-clear branch passes texture archive path plus loaded TexData index to func_0208adfc -> func_0201fce4/FileEntry_StartRead.
- All non-declaration references in this caller: line 139 `data_0212eea8.p->f1c0 = func_0208adfc(((G *)r6)->f1c8, 6, data_0212eeb8, data_0211ccb8, r5, &vc);`.

## data_0211cce0 → gMapPaletteDataArchivePath

- Address: `0x0211cce0` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[21]. Bytes decode to `map/rom/PlttData.dat`.
- Consumer: `src/main/func_0208e6cc.c:161`; case 7 passes palette archive path plus loaded PlttData index to func_0208adfc -> func_0201fce4/FileEntry_StartRead.
- All non-declaration references in this caller: line 161 `data_0212eea8.p->f1c4 = func_0208adfc(((G *)r6)->f1c8, 5, data_0212eeb4, data_0211cce0, r5, &v8);`.

## data_0211ccf8 → gMapCtrlSyncPath

- Address: `0x0211ccf8` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20]. Bytes decode to `map/rom/MapCtrl.bin`.
- Consumer: `src/main/func_0208ef60.c:8`; passes path to func_0208aca4 -> FileEntry_Open/size/allocation/blocking read; stores same MapCtrl pointer used by async loader.
- All non-declaration references in this caller: line 8 `data_0212eec0 = func_0208aca4(data_0211ccf8);`.

## data_0211cd0c → gMapDataIndexSyncPath

- Address: `0x0211cd0c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20]. Bytes decode to `map/rom/MapData.idx`.
- Consumer: `src/main/func_0208ef60.c:9`; func_0208aca4 loads whole file synchronously into same MapData index used by archive-entry loader.
- All non-declaration references in this caller: line 9 `data_0212eebc = func_0208aca4(data_0211cd0c);`.

## data_0211cd20 → gMapTextureIndexSyncPath

- Address: `0x0211cd20` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20]. Bytes decode to `map/rom/TexData.idx`.
- Consumer: `src/main/func_0208ef60.c:10`; func_0208aca4 loads whole file synchronously into same TexData index used by archive-entry loader.
- All non-declaration references in this caller: line 10 `data_0212eeb8 = func_0208aca4(data_0211cd20);`.

## data_0211cd34 → gMapPaletteIndexSyncPath

- Address: `0x0211cd34` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[21]. Bytes decode to `map/rom/PlttData.idx`.
- Consumer: `src/main/func_0208ef60.c:11`; func_0208aca4 loads whole file synchronously into same PlttData index used by archive-entry loader.
- All non-declaration references in this caller: line 11 `data_0212eeb4 = func_0208aca4(data_0211cd34);`.

## data_0211cd4c → gEventAllRomIndexPath

- Address: `0x0211cd4c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[25]. Bytes decode to `event/rom/ev_all_rom.idx`.
- Consumer: `src/main/func_02093570.c:11`; func_020a3f8c opens/reads index into data_0212ef24[0], used by func_02093964 to open ev_all.pak entries.
- All non-declaration references in this caller: line 11 `data_0212ef24.f[0] = func_020a3f8c(data_0211cd4c, 9, 1);`.

## data_0211cd68 → gEventMessageIndexInitPathFmt

- Address: `0x0211cd68` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[27]. Bytes decode to `event/rom/ev_msg%d_rom.idx`.
- Consumer: `src/main/func_02093570.c:12`; formats language index then func_020a3f8c opens/reads index into data_0212ef24[1] during five-index initialization.
- All non-declaration references in this caller: line 12 `OS_SPrintf(buf, data_0211cd68, func_0201d63c());`.

## data_0211cd84 → gBtScrAllRomIndexPath

- Address: `0x0211cd84` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[28]. Bytes decode to `event/rom/btscr_all_rom.idx`.
- Consumer: `src/main/func_02093570.c:14`; func_020a3f8c opens/reads index into data_0212ef24[2], used by func_02093964 for btscr_all.pak entries.
- All non-declaration references in this caller: line 14 `data_0212ef24.f[2] = func_020a3f8c(data_0211cd84, 9, 1);`.

## data_0211cda0 → gEventMidiRomIndexPath

- Address: `0x0211cda0` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[31]. Bytes decode to `sound/event/event_midi_rom.idx`.
- Consumer: `src/main/func_02093570.c:15`; func_020a3f8c opens/reads event_midi index into data_0212ef24[3].
- All non-declaration references in this caller: line 15 `data_0212ef24.f[3] = func_020a3f8c(data_0211cda0, 9, 1);`.

## data_0211cdc0 → gEventSeRomIndexPath

- Address: `0x0211cdc0` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[29]. Bytes decode to `sound/event/event_se_rom.idx`.
- Consumer: `src/main/func_02093570.c:16`; func_020a3f8c opens/reads event_se index into data_0212ef24[4].
- All non-declaration references in this caller: line 16 `data_0212ef24.f[4] = func_020a3f8c(data_0211cdc0, 9, 1);`.

## data_0211cde0 → gEventMessageIndexReloadPathFmt

- Address: `0x0211cde0` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[27]. Bytes decode to `event/rom/ev_msg%d_rom.idx`.
- Consumer: `src/main/func_02093694.c:16`; frees existing data_0212ef24[1], formats current language index then synchronously reloads that message index.
- All non-declaration references in this caller: line 16 `OS_SPrintf(buf, data_0211cde0, func_0201d63c());`.

## data_0211cdfc → gEventMessagePakPathFmt

- Address: `0x0211cdfc` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[23]. Bytes decode to `event/rom/ev_msg%d.pak`.
- Consumer: `src/main/func_02093738.c:36`; formats language index, opens selected entry with data_0212ef24[1] through func_0201fce4, then reads message data.
- All non-declaration references in this caller: line 36 `OS_SPrintf(buf, data_0211cdfc, func_0201d63c());`.

## data_0211ce14 → gEventAllPakPath

- Address: `0x0211ce14` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[21]. Bytes decode to `event/rom/ev_all.pak`.
- Consumer: `src/main/func_02093964.c:20`; func_0201fce4 opens selected ev_all archive entry using data_0212ef24[0]; blocking read follows.
- All non-declaration references in this caller: line 20 `h = func_0201fce4(data_0212ef24.f[0], data_0211ce14, a, 1);`.

## data_0211ce2c → gBtScrAllPakPath

- Address: `0x0211ce2c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[24]. Bytes decode to `event/rom/btscr_all.pak`.
- Consumer: `src/main/func_02093964.c:31`; func_0201fce4 opens optional btscr_all archive entry using data_0212ef24[2]; blocking read follows.
- All non-declaration references in this caller: line 31 `h = func_0201fce4(data_0212ef24.f[2], data_0211ce2c, b, 1);`.

## data_0211ce44 → gBgmStreamPathFmt

- Address: `0x0211ce44` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[17]. Bytes decode to `strm/bgm%02d.bin`.
- Consumer: `src/main/func_02098db0.c:12`; formats stream number; func_02020b68 opens resulting path with FS_OpenFile and configures sound channels/timer.
- All non-declaration references in this caller: line 12 `OS_SPrintf(buf, data_0211ce44, a);`.

## data_0211ce58 → gEventMidiPakPath

- Address: `0x0211ce58` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[27]. Bytes decode to `sound/event/event_midi.pak`.
- Consumer: `src/main/func_02098ea4.c:12`; func_0204222c uses current event MIDI index plus path to open archive entry through func_0201fce4.
- All non-declaration references in this caller: line 12 `func_0204222c(func_02093c4c(), data_0211ce58, a, b);`.

## data_0211ced8 → gEventSePakPath

- Address: `0x0211ced8` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[25]. Bytes decode to `sound/event/event_se.pak`.
- Consumer: `src/main/func_0209d158.c:15`; func_0204222c uses current event SE index plus path to open selected archive entry through func_0201fce4.
- All non-declaration references in this caller: line 15 `r = func_0204222c(func_02093c5c(), data_0211ced8, p, 1);`.

## data_0211d08c → gSoundCommonSdatPathFmt

- Address: `0x0211d08c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[21]. Bytes decode to `sound/common/%s.sdat`.
- Consumer: `src/main/func_020a28c8.c:8`; formats supplied sound bank name; func_020424ec/func_020421f4 -> FileEntry_Open.
- All non-declaration references in this caller: line 8 `OS_SPrintf(buf, data_0211d08c, a);`.

## data_0211d0d8 → gUiTextureSizeLocalizedPathFmt

- Address: `0x0211d0d8` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[27]. Bytes decode to `menu/dst_bin/%s/%s_dst.bin`.
- Consumer: `src/main/func_020a3754.c:16`; localized branch formats language directory and texture name, then FileEntry_Open/GetSize/Close.
- All non-declaration references in this caller: line 16 `OS_SPrintf(buf, data_0211d0d8, func_0201d65c(), k);`.

## data_0211d0f4 → gUiTextureSizeSharedPathFmt

- Address: `0x0211d0f4` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[24]. Bytes decode to `menu/dst_bin/%s_dst.bin`.
- Consumer: `src/main/func_020a3754.c:18`; shared branch formats texture name, then FileEntry_Open/GetSize/Close.
- All non-declaration references in this caller: line 18 `OS_SPrintf(buf, data_0211d0f4, k);`.

## data_0211d10c → gUiTextureLoadLocalizedPathFmt

- Address: `0x0211d10c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[27]. Bytes decode to `menu/dst_bin/%s/%s_dst.bin`.
- Consumer: `src/main/UiTexture_GetOrLoad.c:25`; localized branch formats language directory/name then func_020a3ce8 -> func_020a3f8c -> FileEntry_OpenAndRead.
- All non-declaration references in this caller: line 25 `OS_SPrintf(buf, data_0211d10c, func_0201d65c(), name);`.

## data_0211d128 → gUiTextureLoadSharedPathFmt

- Address: `0x0211d128` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[24]. Bytes decode to `menu/dst_bin/%s_dst.bin`.
- Consumer: `src/main/UiTexture_GetOrLoad.c:27`; shared branch formats texture name then func_020a3ce8 -> func_020a3f8c -> FileEntry_OpenAndRead.
- All non-declaration references in this caller: line 27 `OS_SPrintf(buf, data_0211d128, name);`.

## data_0211d140 → gMenuDslLocalizedPathFmt

- Address: `0x0211d140` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[27]. Bytes decode to `menu/dsl_bin/%s/%s_dsl.bin`.
- Consumer: `src/main/func_020a477c.c:11`; formats language directory and resource name; func_020a3ce8 -> func_020a3f8c -> FileEntry_OpenAndRead.
- All non-declaration references in this caller: line 11 `OS_SPrintf(buf, data_0211d140, func_0201d65c(), o->f4);`.

## data_0211d15c → gFaceRomIndexPath

- Address: `0x0211d15c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[27]. Bytes decode to `menu/face_rom/face_rom.idx`.
- Consumer: `src/main/func_020a4868.c:7`; func_020a3f8c opens/reads face index into data_0212f27c+0xc, consumed by face archive loader.
- All non-declaration references in this caller: line 7 `data_0212f27c.f = func_020a3f8c(data_0211d15c, 0, 1);`.

## data_0211d178 → gFaceTextureLoadNameFmt

- Address: `0x0211d178` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[9]. Bytes decode to `face%03d`.
- Consumer: `src/main/func_020a48ec.c:15`; formats face number into texture name passed to func_020a2c7c; corresponding face.pak entry is loaded by func_020a3d14.
- All non-declaration references in this caller: line 15 `OS_SPrintf(buf, data_0211d178, p);`.

## data_0211d184 → gFacePakPath

- Address: `0x0211d184` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[23]. Bytes decode to `menu/face_rom/face.pak`.
- Consumer: `src/main/func_020a48ec.c:16`; func_020a3d14 -> func_020a4004 -> func_0201fce4 opens face archive entry using loaded face index.
- All non-declaration references in this caller: line 16 `o = func_020a3d14(data_0212f27c.f, data_0211d184, p, 5);`.

## data_0211d19c → gFaceTextureFindNameFmt

- Address: `0x0211d19c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[9]. Bytes decode to `face%03d`.
- Consumer: `src/main/func_020a4990.c:10`; formats resolved face number into name passed to UiTexture_FindByName.
- All non-declaration references in this caller: line 10 `OS_SPrintf(buf, data_0211d19c, r);`.

## data_0211d1a8 → gMenuColorPath

- Address: `0x0211d1a8` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[28]. Bytes decode to `menu/dst_bin/menu_color.bin`.
- Consumer: `src/main/func_020a4d78.c:10`; func_020a3f8c opens/reads menu color resource; size is used to derive halfword count.
- All non-declaration references in this caller: line 10 `data_0212f27c.f8 = func_020a3f8c(data_0211d1a8, 0, 1);`.

## data_0211d1c4 → gItemIconBhd00Path

- Address: `0x0211d1c4` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[29]. Bytes decode to `menu/icon_rom/itemicon00.bhd`.
- Consumer: `src/main/func_020a4d78.c:11`; func_020a3f8c opens/reads itemicon00.bhd into data_0212f27c+0x14.
- All non-declaration references in this caller: line 11 `data_0212f27c.f14 = func_020a3f8c(data_0211d1c4, 0, 1);`.

## data_0211d1e4 → gItemIconBhd01Path

- Address: `0x0211d1e4` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[29]. Bytes decode to `menu/icon_rom/itemicon01.bhd`.
- Consumer: `src/main/func_020a4d78.c:12`; func_020a3f8c opens/reads itemicon01.bhd into data_0212f27c+0x18.
- All non-declaration references in this caller: line 12 `data_0212f27c.f18 = func_020a3f8c(data_0211d1e4, 0, 1);`.

## data_0211d204 → gItemIconBhd02Path

- Address: `0x0211d204` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[29]. Bytes decode to `menu/icon_rom/itemicon02.bhd`.
- Consumer: `src/main/func_020a4d78.c:13`; func_020a3f8c opens/reads itemicon02.bhd into data_0212f27c+0x1c.
- All non-declaration references in this caller: line 13 `data_0212f27c.f1c = func_020a3f8c(data_0211d204, 0, 1);`.

## data_0211d224 → gItemIconPakAllocPathFmt

- Address: `0x0211d224` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[31]. Bytes decode to `menu/icon_rom/itemicon%02d.pak`.
- Consumer: `src/main/func_020a4ed4.c:18`; formats icon archive index; func_020a3f8c allocates/reads archive and stores returned file entry plus its data buffer.
- All non-declaration references in this caller: line 18 `OS_SPrintf(buf, data_0211d224, idx);`.

## data_0211d244 → gItemIconPakReadPathFmt

- Address: `0x0211d244` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[31]. Bytes decode to `menu/icon_rom/itemicon%02d.pak`.
- Consumer: `src/main/func_020a4f64.c:17`; formats icon archive index; FileEntry_Open/FileEntry_StartRead loads archive into caller-provided buffer.
- All non-declaration references in this caller: line 17 `OS_SPrintf(buf, data_0211d244, idx);`.

## data_0211d264 → gItemIconPakReadOnePathFmt

- Address: `0x0211d264` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[31]. Bytes decode to `menu/icon_rom/itemicon%02d.pak`.
- Consumer: `src/main/func_020a506c.c:21`; formats icon archive index; FileEntry_Open then func_0201ff84 reads selected 0x80-byte icon region.
- All non-declaration references in this caller: line 21 `OS_SPrintf(buf, data_0211d264, idx);`.

## data_0211d284 → gItemIconPalettePath

- Address: `0x0211d284` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[27]. Bytes decode to `menu/icon_rom/itemicon.plt`.
- Consumer: `src/main/func_020a512c.c:12`; func_020a3f8c opens/reads itemicon.plt and records file entry/data buffer.
- All non-declaration references in this caller: line 12 `o = func_020a3f8c(data_0211d284, a, 1);`.

## data_0211d30c → gAtlPakPath

- Address: `0x0211d30c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[21]. Bytes decode to `menu/atl_rom/atl.pak`.
- Consumer: `src/main/func_020a5524.c:58`; func_0201fce4 opens indexed atl.pak entry using preloaded atl_rom index then FileEntry_StartRead.
- All non-declaration references in this caller: line 58 `*hp = func_0201fce4(*(void **)(data_02130174 + 8), data_0211d30c, r4, 1);`.

## data_0211d324 → gMenuSubResPosLoadPathFmt

- Address: `0x0211d324` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[29]. Bytes decode to `menu/nc_rom/%s/SubResPos.bin`.
- Consumer: `src/main/func_020a91d8.c:16`; formats current language directory; FileEntry_Open/GetSize/allocation/StartRead stores whole SubResPos resource.
- All non-declaration references in this caller: line 16 `OS_SPrintf(buf, data_0211d324, func_0201d65c());`.

## data_0211d344 → gAtlRomIndexPath

- Address: `0x0211d344` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[25]. Bytes decode to `menu/atl_rom/atl_rom.idx`.
- Consumer: `src/main/func_020a97ac.c:12`; FileEntry_Open/GetSize/allocation/blocking read stores index used by atl.pak loader.
- All non-declaration references in this caller: line 12 `h = FileEntry_Open(data_0211d344);`.

## data_0211d4ec → gSystemDataPakPath

- Address: `0x0211d4ec` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[23]. Bytes decode to `system/rom/sysdata.pak`.
- Consumer: `src/main/SystemData_LoadTable.c:30`; func_020a4004 -> func_0201fce4 opens numbered system table from sysdata.pak with loaded index.
- All non-declaration references in this caller: line 30 `R *r = func_020a4004(g, data_0211d4ec, n, t, 1, 1);`.

## data_0211d504 → gSystemDataRomIndexPath

- Address: `0x0211d504` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[27]. Bytes decode to `system/rom/sysdata_rom.idx`.
- Consumer: `src/main/func_020caefc.c:8`; func_020a3f8c synchronously loads sysdata_rom.idx before initial SystemData_LoadTable calls.
- All non-declaration references in this caller: line 8 `data_02131444 = func_020a3f8c(data_0211d504, 7, 0);`.

## data_0211d520 → gEntryDataRomIndexPath

- Address: `0x0211d520` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[29]. Bytes decode to `system/rom/entrydata_rom.idx`.
- Consumer: `src/main/func_020cb968.c:20`; func_020a3f8c synchronously loads entrydata_rom.idx used to select two entrydata.pak members.
- All non-declaration references in this caller: line 20 `h = func_020a3f8c(data_0211d520, 7, 0);`.

## data_0211d540 → gEntryDataPakPath

- Address: `0x0211d540` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[25]. Bytes decode to `system/rom/entrydata.pak`.
- Consumer: `src/main/func_020cb968.c:22`; func_020a4004 -> func_0201fce4 reads two indexed members using loaded entrydata index.
- All non-declaration references in this caller: line 22 `nm = data_0211d540;`.

## data_0211e6fc → gMenuNcRomIndexPathFmt

- Address: `0x0211e6fc` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[26]. Bytes decode to `menu/nc_rom/%s/nc_rom.idx`.
- Consumer: `src/main/func_02101108.c:28`; formats language directory, opens index and starts read; waits until complete before closing.
- All non-declaration references in this caller: line 28 `OS_SPrintf(buf, data_0211e6fc, func_0201d65c());`.

## data_0211e71c → gMenuNcPakPathFmt

- Address: `0x0211e71c` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[22]. Bytes decode to `menu/nc_rom/%s/nc.pak`.
- Consumer: `src/main/func_02101bc0.c:17`; formats language directory, opens selected archive entry using loaded NC index through func_0201fce4 and starts read.
- All non-declaration references in this caller: line 17 `OS_SPrintf(buf, data_0211e71c, func_0201d65c());`.

## data_0211e734 → gMenuSubResPosCopyPathFmt

- Address: `0x0211e734` in `main`; config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format string; char[29]. Bytes decode to `menu/nc_rom/%s/SubResPos.bin`.
- Consumer: `src/main/func_02102e30.c:24`; formats language directory, opens/reads SubResPos, waits, decodes four lengths and copies selected section.
- All non-declaration references in this caller: line 24 `OS_SPrintf(name, data_0211e734, func_0201d65c());`.


## Validation and remaining leads

- All 60 output rows have five TSV columns, unique old/new identifiers, config `data` records, printable NUL-terminated bytes, and no overlap with existing tools/renames.txt, naming-worktree renames or other completed outputs.
- Every NUL terminator precedes the next configured symbol; decoded lengths therefore do not consume an adjacent label.
- An all-source `.c`/`.s` reference inventory found each proposed label only in its documented consumer. References are declarations and string arguments; none writes string contents.
- Scope stayed read-only outside the three requested investigation artifacts. No compilation or full ROM build was run; the parent applies proposals and runs the full SHA-1 gate.
- Completion check: all 60 decoded-type/call-role assumptions verified; no unresolved assumptions included in proposals. The following unproposed leads require further naming evidence.

| Unproposed symbol | Lead | Missing evidence / next action |
| --- | --- | --- |
| data_0211cca4 | Same `map/rom/TexData.dat` literal as proposed data_0211ccb8, in case 6 flag-set branch of func_0208e6cc | Determine the named meaning of context flag b8 before assigning a distinct mode-specific name. Both are archive loads; heap-number suffixes were avoided. |
| data_0211cc68 | `map/rom/Map%04d.bin`, formatted in case 5 of func_0208e6cc | Output buffer b90 is not used by the actual archive read in this matched source. Investigate purpose before naming as an active file path. |
| data_0211cc90 | `map/rom/Map%04d.tex`, formatted in case 6 of func_0208e6cc | Output buffer b50 is not used by the actual TexData archive read. |
| data_0211cccc | `map/rom/Map%04d.pal`, formatted in case 7 of func_0208e6cc | Output buffer b10 is not used by the actual palette archive read. |
| data_0211be1c / data_0211be2c | Duplicate pc.idx paths | Actual callers and index member consumers remain unexamined; do not infer PC expansion. |
| data_ov003_0213ef20 through data_ov003_0213f064 | World-map resource path candidates | Byte scan only in this task; follow real consumers before creating names. |
