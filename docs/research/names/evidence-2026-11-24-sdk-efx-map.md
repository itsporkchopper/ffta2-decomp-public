# SDK groups, EFX status and map/cursor naming evidence

Sixteenth checkpoint: 77 verified symbol names and 223 scoped map bindings.
Two prior EFX drops are resolved by new evidence; all historical rows are preserved.
Types, layout, declaration order, expressions and control flow remain unchanged.

## Complete SDK groups and typed member aliases

# SDK13: 17 established complete globals and typed record aliases

`sdk_extra_13_out.tsv` contains **17 accepted data rows: 0 keep / 17 fix / 0 drop**. All final names are descriptive `gCamelCase` aliases. Frozen TSV SHA256: `1a332f92f33b2a860a9942560e8dce5660fcab4846c1990192a7c0e464ff12f2`. There are no new function/API labels, guessed empty stubs, padded scalar-only claims or source changes. Two earlier **research deferrals** are resolved with stronger complete-group proof; no canonical historical drop is superseded.

## Evidence and scope

The primary snapshots are in `sdk_extra_13_reference/`, with 30 original URLs, copied-from provenance and SHA256 values in `manifest.json`. They reuse previously verified NitroSDK/NitroSystem source and the original NitroSDK `libdgt.a`; one additional primary VRAM memory-map header was fetched. Every snapshot is rehashed. Models and actual semantic bindings are recorded in `sdk_extra_13_models.json`; complete byte/fixup audits for DGT groups are separate. Per-name primary declarations/uses, exact line snippets and actual source consumers appear in `sdk_extra_13_primary_definitions.json` / `sdk_extra_13_callers.json`.

Actual registered C/assembly takes precedence over drafts. The snapshot records **55 registered consumer or layout-dependency files** and hashes. They remain unchanged after root's separately applied map-local patch. This investigator performed no source/config/tool/doc edits, Git mutations or builds. Root owns matching, selftests and the ROM gate.

The complete bounds check scans **all 9,945 symbols in all 21 config symbol files**, including named neighbors, aliases and overlay/TCM entries. Every selected interval is entirely established by its model or complete primary artifact, equals its next configured boundary and has no unknown tail. Typed interior-record aliases identify complete fields of a separately proved containing model; they are not names inferred from an interior pointer alone. Per-symbol declarations at every start/end are retained in `sdk_extra_13_candidates.json`.

## GX and FS initialized objects

* `gGxTexturePaletteBankPageBases`, `0x02118878..0x02118888` (16 bytes), is primary [gx_load3d.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c) `sTexPlttStartAddrTable[8]`. All eight u16 values match the primary initializer and hardware-derived E/F/G bases: `0,6880,6890,6880,6894,0,6890,6880` hexadecimal. `GX_BeginLoadTexPltt` indexes with the bank mask shifted four and shifts the stored page base twelve before use. The name describes page bases, not unshifted byte addresses. The original [VRAM map](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/hw/ARM9/mmap_vram.h) establishes each size/base. The separate texture table's strided scalar aliases remain unresolved.
* `gFsRomArchiveName`, `0x0211b9a0..0x0211b9a4` (4 bytes), is the entire terminated `rom` literal from primary [fs_rom.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c). Actual `FSi_InitRom` supplies that pointer and length three to `FS_RegisterArchiveName`. The four bytes fill the whole configured interval; no adjacent padding is claimed.
* `gFsOverlayDigestKeyState`, `0x0211b9a4..0x0211b9ac` (8 bytes), covers both primary [fs_overlay.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c) globals `fsi_digest_key_ptr` and `fsi_digest_key_len`. Exact initializer words are the already named `gFsOverlayDefaultDigestKey` at `0x021193e0` and length64. Every byte of that complete primary default key matches. Actual `FSi_CompareDigest` copies that length from that pointer and passes the same key length to the established HMAC API. The descriptor name covers two words; it does not claim ownership of the separate pointed-to key.

## CARD common work, arguments and pull-out state

Primary [card_common.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c), private `card_common.h`, and actual initialization/transfer/locking bodies establish these allocations. ARM32 models transcribe the real definitions and retain variant boundaries. The selected variant has infinite thread queues (8 bytes), a 100-byte saved context and a 192-byte thread. Host pointer size or host u64 alignment is not substituted for the original ABI. Context doublewords are modeled as pairs of u32 words with the actual native layout, checked against the matched context/thread consumers.

`gCardIpcArgumentBuffer`, `0x02120ac0..0x02120b20` (96 bytes), is the whole `cardi_arg` buffer. Actual `CARDi_InitCommon` assigns its address to `common.cmd`, clears **96** bytes and flushes **96** bytes; request consumers use the shared six-word result/type/id/source/destination/length prefix. The primary allocation is `static CARDiCommandArg cardi_arg ATTRIBUTE_ALIGN(32)` and its model is96 bytes. **Version limit:** newer primary backup-spec fields include subsector additions absent from this ROM version. No assertion is made that every inner backup-spec field has that newer name or offset. The accepted name states the fully bounded opaque IPC argument-buffer role and explicit size; no types/fields are changed.

`gCardCommonAndThreadStack`, `0x02120b20..0x02121140` (1,568 bytes), deliberately covers **both** `cardi_common` and its worker stack. The primary common model has thread at+0x44, current-thread pointer at+0x104, flags at+0x114, instruction/data flush thresholds at+0x118/+0x11c, and the256-byte backup page at+0x120. Actual `CARDi_RequestStreamCommandCore` addresses that cache page and bounds transfers by0x100. The complete common object is **544 bytes**, ending `0x02120d40`. Actual `OS_CreateThread` receives high pointer `0x02121140` and size0x400, proving the stack is exactly `[0x02120d40,0x02121140)`, the primary1024-byte `cardi_thread_stack`. Thus no unclassified gap remains in the1,568-byte interval. The high pointer is a **one-past boundary alias**: the separate32-byte interval beginning `data_02121140` belongs to following bookkeeping and is not named as stack payload. Models retain every field offset and size used in this proof.

`gCardRomHeaderAddress`, `0x0211bac8..0x0211bacc` (4 bytes), is primary [card_rom.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c) `u32 cardi_rom_header_addr = HW_ROM_HEADER_BUF`. Its exact initializer is `0x027ffe00`, derived from the primary memory map. Both actual `CARDi_ReadRomIDCore` and `CARDi_TryReadCardDma` read the original ROM-control word at this address+0x60, matching `CARDi_GetRomFlag`. Address scalar is the primary contract; no pointed-to header storage is claimed.

`gCardPulledOutState`, `0x02121380..0x02121388` (8 bytes), is the whole pair of primary [card_pullOut.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_pullOut.c) `CARDi_IsPulledOutFlag` and `CARD_UserCallback`. Actual memory order is flag at0, callback at4. The initializer clears the callback; the query returns the flag; the matched FIFO callback checks/set-once behavior, calls the pointer and conditionally terminates. The name covers both words, not just the first Boolean.

## CTRDG scalar objects and existing cross-record source views

`gCtrdgAccessEnabled`, `0x02121388..0x0212138c` (4 bytes), is exactly primary [ctrdg.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c) `static BOOL CTRDGi_EnableFlag`. Actual `CTRDG_Enable` stores the supplied flag under interrupt protection and updates cartridge-region permissions when applicable. The entire configured interval is this four-byte object.

Two existing convenience views require explicit limits:

1. `CTRDGi_InitCommon` and `CTRDG_IsExisting` use an extern structure based at that flag with member `f6`. This reaches `CTRDGi_Work.lockID` at `0x0212138e`, in the **separate** primary `CTRDGWork` beginning `0x0212138c` (`subpInitialized` u16 at0, `lockID` u16 at2). The flag name claims only its real four-byte ownership; neither the cross-boundary view nor its declarations are rewritten. The following20-byte configured interval is not named as just that four-byte work record.
2. `gCtrdgTaskWorkPointer`, `0x02121568..0x0212156c` (4 bytes), is primary [ctrdg_task.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_task.c) `ctrdgi_task_work`. Actual initialization installs the passed work pointer and the worker tests it before stopping. In the worker's existing aggregate view, `.a` is this pointer but `.b` at+0x26 clears `ctrdgi_task_list.busy` in the **following**36-byte `CTRDGTaskInfo`, beginning `0x0212156c`, whose busy offset is34 (`0x0212158e`). Primary task-info fields and actual0x24-byte clears/copies establish that identity. The task record ends at `0x02121590`, the separately proved stack start. The pointer name does not claim those following task/stack bytes. This second cross-record view is recorded in the models audit as well.

These are complete known scalar objects at complete configured boundaries, with independently identified adjoining objects; they are not scalar-only names for larger unknown intervals. Original incomplete extern views remain intact.

## NNS foundation, sound and complete field-record aliases

| Final name / exact interval | Complete primary ownership and actual bindings |
|---|---|
| `gFndRootListInitialized`, `[0x02121998,0x0212199c)` (4) | Primary [heapcommon.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/heapcommon.c) `sRootListInitialized`. Actual `NNSi_FndInitHeapHead` checks it, initializes the root list once and sets it true. The separate oversized root-list interval stays deferred. |
| `gNnsSoundResourceLocks`, `[0x02123dc0,0x02123dcc)` (12) | Three complete u32 objects in primary [resource_mgr.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/resource_mgr.c). Actual order is capture mask0, alarm mask4, channel mask8. Distinct matching unlock/free consumers identify every member; init clears all three. The plural group name covers all12 bytes. |
| `gNnsSoundPreSleepCallback`, `[0x021219d0,0x021219dc)` (12) | Primary sound `main.c` `sPreSleepCallback`, the complete `PMSleepCallbackInfo`: callback0,argument4,next8. Actual init installs `NnsSound_BeginSleep`/NULL and calls `PM_PrependPreSleepCallback`; actual `PMi_PrependList` writes next at8. The following large post-sleep/driver-info unit is not claimed. |
| `gNnsStreamChannels`, `[0x021246f4,0x02124774)` (128) | Primary [stream.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/stream.c) `sStrmChannel[SND_CHANNEL_NUM]`. The actual channel constant is16 and each record is pointer buffer0 plus signed volume4. The complete16*8-byte model equals bounds; `NNS_SndStrmSetVolume` uses the exact channel index, stride8 and volume offset4 before channel-volume conversion/emission. |
| `gNnsArchiveStreamThreadMutex`, `[0x02125428,0x02125440)` (24) | The complete OSMutex field `sStrmThread.mutex`, not the whole thread. Primary and actual ForceStopStrm lock this direct record and the same field in an optional prepare thread. |
| `gNnsArchiveStreamThreadCommandList`, `[0x02125440,0x0212544c)` (12) | The complete NNSFndList field `sStrmThread.commandList`, not a pointer-only alias. Primary and actual ShutdownPlayer remove commands from this direct list and the prepare thread's corresponding list. |

For the last two, primary [sndarc_stream.h](https://github.com/ntrtwl/NitroSystem/blob/main/include/nnsys/snd/sndarc_stream.h) defines `NNSSndStrmThread`:192-byte thread,1024-byte stack,8-byte thread queue,24-byte mutex,12-byte command list. Mutex offset is **0x4c8**; command-list offset is **0x4e0**; whole parent size is0x4ec (1260). Actual direct and prepare-pointer-relative operations match both offsets. Both field addresses independently give parent base **0x02124f60**, with end `0x0212544c`, immediately before already named archive-stream players. Primary [sndarc_stream.c](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_stream.c) explicitly uses `&sStrmThread.mutex` / `&sStrmThread.commandList`, and the corresponding prepare-thread fields. These complete field records are proven by the actual container model, whole record sizes and both access paths. The larger configured interval containing the otherwise unlabelled parent start still has unresolved unrelated prefix placement and is left unnamed. No new parent symbol is created.

## Strengthened DGT whole-group resolutions

The historical SDK10 rejection of **pointer-only** or **first-template-only** ownership remains correct and unchanged. This pass proves every retained subobject and chooses truthful plural/group names. `sdk_extra_13_strengthened_deferrals.json` records both closures; neither overlaps a canonical historical decision.

`gDgtHash2HmacDescriptorTemplates`, `[0x02119420,0x02119474)` (84 bytes), matches **all bytes** of original `hash2.o` section15 in [libdgt.a](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/dgt/prebuilt/libdgt.a), which has no data relocations. It contains precisely three independent28-byte primary objects `@8427`, `@8443`, `@8459`, with no gap. Each is `(digestLength20,blockLength64,context0,scratch0,reset0,update0,final0)`. Original object relocation owners respectively name `DGT_Hash2CalcHmac`, `DGT_Hash2CalcHmacForRms` and `DGT_Hash2TestHmacForRms`. The actual live HMAC wrapper copies the first28 bytes and binds its stack/context/scratch/functions; the latter two templates are retained original objects, not newly claimed live ROM APIs. Complete-section and every-template provenance closes the prior84-byte ownership gap. Audit: `sdk_extra_13_dgt_audit.json`.

`gDgtHash2ProcessorAndTestVectors`, `[0x0211b9b0,0x0211b9e4)` (52 bytes), is deliberately **heterogeneous**:

| Offset / bytes | Exact original object | Complete role proof |
|---|---|---|
| 0 /4 | `DGTi_Hash2ProcessMessageBlockFunc` | Pointer to the already verified small SHA1 processor; actual SetSource/GetDigest call it with context/source/unsigned32 byte length on64-byte blocks. |
| 4 /16 | `DGTi_Hash2ResultArray[4]` | Four pointers to complete expected20-byte digests (primary pointed-to literal objects also include their terminating byte). |
| 20 /16 | `DGTi_Hash2SampleArray[4]` | Four complete sample-string pointers. |
| 36 /16 | `DGTi_Hash2RepeatCount[4]` | Four 32-bit repetition counts:1,1,1,000,000,10. |

The **entire** original `hash2.o` section6 is52 bytes. Fresh comparison verifies every nonrelocation byte, all **nine ABS32 fixups** and every complete pointed-to primary target. The processor's complete660-byte section also matches, including its20-byte pre-entry literal pool and640 bytes from the named entry; its unusual ELF size field is not used to read beyond the section. Original compiled `DGT_Hash2Test` explicitly indexes all three arrays, repeats each sample update, finalizes20 bytes and compares the corresponding expected digest, for four tests. All four SHA1 digests were independently recomputed from the actual sample bytes/repeat counts and agree. No live ROM `DGT_Hash2Test` API is claimed. The new group name covers the pointer **and** all three test-vector arrays; it does not present the52 bytes as one homogeneous variable or a lone processor pointer. Fresh audit: `sdk_extra_13_dgt_group_audit.json`. SDK10's original rejection artifacts and TSV remain intact.

## Exclusions, paths and precise remaining inventory

The final registry/canonical/accepted-queue checks inspect 4,843 accepted research rows and all current symbols. No accepted-name overlap or collision exists. Rename validation on the current naming tree reports **17 valid,0 refused**; all rows are data labels, so no source/object filenames move and portable casefold path occupancy cannot be introduced. No original canonical prior-drop decision is replaced; two specifically documented research deferrals are strengthened as above.

The investigation inventories 71 anonymous data labels referenced by registered low SDK owners. Seventeen are accepted here; the remaining 54 data labels plus two ambiguous function stubs have concrete deferrals in `sdk_extra_13_unresolved.tsv`. They include partial RTC/capture/player/texture views, strided PM/IRQ members, shorter literals with unexplained tails, one-past stack boundaries, existing named-object interior aliases and mixed sound worker storage. Size fits alone were not treated as proof of unobserved original object placement. The sparse linked SDK inventory does not establish an original name for the empty FX initialization lead or uncalled INT_MAX stub. No quota was filled with guesses.

## EFX state protocols, requests and DualScreen adapter

# Script11: EFX loading/status, auxiliary ownership and dual-screen render helpers

60 supported names:58 functions and two globals. Production was read-only:no source/config/registry/docs edits,Git mutations,compiler invocations or builds. Snapshots follow the parent's checkpoint15 stable notice:all81 SDK12/Script10 accepted names and render228 are applied,with no further source edits planned before gate15. Parent owns application,independent review and the original-ROM gate.

`script_extra_11_scan.md` records assumptions. `script_extra_11_validation.json` records all60 symbols/addresses,437 exact frozen source/caller/dependency hashes,58 source moves,43 other accepted queues,precise all-symbol global bounds,immutable ARM9/output digests and both explicit prior-drop records. `script_extra_11_callers.json` and `script_extra_11_sources/` preserve original references/bytes. `script_extra_11_disasm.txt` covers every selected function plus direct protocol dependencies; `script_extra_11_rom_validation.json` records actual branch targets,hidden arguments,task pointer,transform ABI and angle-table samples. No old/final overlap exists with current registry or other accepted queues; canonical overlap is exactly the two separately documented prior drops. Projected source/object paths have no casefold collision.

## Prior-drop resolutions and status protocol

`script_extra_11_prior_drop_resolutions.md/.json` quotes the exact older canonical rows for02027de8 and020496cc,including source path/line and full original text. Earlier evidence proved a lifecycle dispatcher and a0/2 wait but could not establish the handle entity. Actual EFX files,headers,group/instance ownership and all three typed load/creation/release chains now establish that entity. The separate -1 dual-screen backend is also traced,not treated as a failed/missing handle. Parent should append reviewed supersession records and retain the old drop history; Script10's separately resolved release dispatcher is not overwritten.

02027de8 `Efx_GetHandleStatus` first checks0xffffffff,delegating that sentinel to the actual dual-screen effect status. Otherwise it dispatches high-nibble1/2/3 to pool/common/map status methods; unknown classes return0. Original ARM preserves incoming full r0 handle while decoding into r1 and returns each leaf result. No numeric status enum is rewritten.

02025178 `EfxPool_GetHandleStatus` validates its16-slot complete generation/index key,then maps original loader/instance fields into status values. In particular slot phase5 returns2 before instance creation is permitted; phase7 returns5. 02021930 `EfxCommon_GetHandleStatus` searches32 common records and maps its actual instance flag/state into the shared codes. 020236b4 `EfxMap_GetHandleStatus` searches the8-entry map table; imported phase5 returns2 and terminal phase7 returns5,with the original instance mappings otherwise. These are generic status methods; raw codes1/3/4 and all flags remain unlabelled beyond their original branches.

The two predicates/waits are deliberately distinct:

| Functions | Accepted conditions | Wait behavior |
| --- | --- | --- |
| 020496fc Efx_IsHandleReadyOrAbsent;020496cc Efx_WaitForHandleReadyOrAbsent | Handle0,or returned status0/2 | Wait wrapper always yields callback(1) once before its first test. |
| 020496a4 Efx_IsHandleFinishedOrAbsent;02049674 Efx_WaitForHandleFinishedOrAbsent | Handle0,or returned status0/5 | Same unconditional first yield;no returned success/error code. |

The ready meaning is confirmed by the actual request->wait->instance-factory protocol:pool/map import reaches phase5/status2; instance factories require that loaded phase; concrete callers020fb060/02080f38 request a resource,call the ready wait,then build/start the instance. Completion is separately established by the typed instance update:when sequence work terminates it enters state3 and invokes class-specific release;that state or terminal entry phase7 is reported as5,while fully missing/removed handles report0. Completion does not imply every resource is already freed,and readiness does not imply an effect has completed. Invalid or absent handles preserve status0 behavior.

Original ARM at02049700 compares input r0 against zero and then calls02027de8 without modifying it,proving the hidden handle argument despite the no-argument draft call. The finished predicate has the corresponding behavior. Wait wrappers save handle/context,invoke the context+0x0c callback with1,restore handle and test. Exact instructions/branch targets are saved; no prototypes/types are changed.

## Alternate dual-screen sentinel

020242f0 `Efx_RequestMagicResource` normally calls the pool request factory with kind3,the actual effect/magic EFX path kind. Its exact signed range0x152..0x15e instead sets dual-screen status2,stores the resource ID and returns0xffffffff. That value is a valid alternate-backend sentinel here,not the zero missing-handle case. 0202443c preserves its existing sentinel branch into the dual-screen task/request adapter.

020f9bbc `DualScreen3D_GetEffectStatus` and020f9bcc SetEffectStatus read/write the same raw status word. 020f9bac `DualScreen3D_SetEffectResourceId` stores the halfword used by the actual magic-resource load at020f8dc8 and the fixed resource-table selection at020f8c7c. No summon/ability/selector category is guessed from the thirteen IDs.

020f9778 `DualScreen3D_StartEffectTask` sets the original flags/counters,status3,creates the actual020f8edc coroutine with its original stack/priority arguments,initializes render state and retains display-side setup. The original callback literal/relocation is verified. At the end of that coroutine,after its display/map/resource restoration waits,it explicitly stores status5. This proves the adapter's ready2/start3/finished5 progression independently of the EFX loader state mappings.

020f9b68 `DualScreen3D_SetEffectRequest` clears the actual24-byte request context then copies input words1/2/4/5 into context words2/3/4/5. Payload/callback field categories remain unassigned. It allocates no memory and changes no request layout.

## Pool requests, import and cancellation

020241e0 `EfxPool_CreateLoadRequest` removes a free16-slot pool record,appends it to the live list,advances its generated key,stores resource kind/id and original option bytes,then invokes its load start. Special resource-ID list handling,0xff option normalization and the existing hook remain unchanged. It returns the generated handle or zero; it does not create the runtime instance yet.

02025448 `EfxPool_BeginResourceLoad` leaves a queued phase when its shared loader is busy. Otherwise it queries actual EFX size,acquires/starts an owned asynchronous request,stores the original fields/state and marks the load lock. 020254d4 `EfxPool_ImportLoadedResource` creates a type1 group,parses the loaded buffer,returns the request and performs the original nested referenced-image preparation. Parser failure,allocation-mode restoration,resource-name filters and state changes are preserved.

02025924 `EfxPool_UpdateLoads` walks the live list through its original queued/read/import/cancel/upload phases. It preserves the precise size0xc60 case,shared map/pool loader checks and existing referenced-resource predicate. 02025874 `EfxPool_TryCompleteLoadCancellation` waits for the underlying load poll,then cancels/resets it,unlinks/recycles the entry,preserves its type/index bits,clears its instance pointer and clears the load lock. Existing failure/phase behavior is not repaired or generalized.

02025764 `EfxPool_TryReleaseEntry` is the state-dependent release protocol already used by Script10's request-release method. It may return false/change a pending phase,or release its resource group/cancel an actual request and permit recycling. All original branches remain numeric and exact. 02025338 `EfxPool_TryReleaseInstance` decrements the original nonzero countdown and returnsfalse;when permitted it finds the matching instance entry,releases its group and unlinks/recycles the slot. Its byte-progress loop and all lack of extra validation remain intact;countdown units are not named.

0202443c `EfxPool_CreateInstance` requires its normal pool entry's loaded phase5,creates/binds the type1 instance and copies the exact original request payload/options/callback fields/defaults. It preserves all resource-specific flag branches. The0xffffffff adapter path starts the separate dual-screen task and binds its request. The name's normal pool operation does not remove that documented alternate path.

## Map-common handle cache and lifetime

The actual map cache has eight0x1c-byte entries,generated type3 handles and the original shared load flag. 02023be0 `EfxMap_FindFreeHandleEntry` returns the first zero key. 02023b74 `EfxMap_FindSharedResourceGroup` scans other loaded/instantiated entries for the same resource key and returns their group,stopping at the first zero key. Original create-request ARM loads r1=0 at020232d8 and preserves it into the lookup call0202331c:the omitted second C argument is actually a null exclusion pointer. Release callers explicitly supply the current entry to exclude it.

020232b8 `EfxMap_CreateLoadRequest` acquires a free entry,assigns type3/generation/key,then reuses that shared resource group or starts loading. 020238c0 `EfxMap_BeginResourceLoad` serializes the actual map_common EFX path kind2 through the existing request/lock protocol. 02023938 `EfxMap_ImportLoadedResource` creates a type3 group,parses its loaded buffer,releases the file request,retains original descriptor metadata and marks phase5. The parser/source-buffer ownership is the same concrete EFX provenance established in Script10.

02023c1c `EfxMap_UpdateLoads` advances its original queued/read/import/cancel phases and compacts released entries. 020239fc `EfxMap_TryReleaseEntry` preserves every state-dependent cancellation/instance/group-sharing branch. 02023b38 `EfxMap_TryFinishLoadRelease` clears entry key/state and load lock only when the underlying EFX request slot is free. These names do not promise immediate cancellation,timeout handling or a repaired asynchronous protocol.

02023424 `EfxMap_CreateInstance` resolves the loaded entry,requires its phase>=5,creates a type3 runtime object with the existing payload/defaults/context setup and binds its parsed group. 020237fc `EfxMap_ReleaseInstance` finds an entry by instance pointer,releases the resource group only when no other loaded/instantiated entry shares it;otherwise it releases the instance alone,then compacts the handle table. 02023260 `EfxMap_Init` clears the eight handle records/counter/load flag and releases type3 instances. It does not rename unknown resource modes or imply that every cached resource group is freed.

02023f40 `EfxMapController_GetStatus` queries the actual current controller handle through the map status method. The controller's fields and complete extent are described below;its other sequence/control semantics remain unproposed.

## Common handles, scene bundles and generic lists

02021824 `EfxCommon_AcquireHandleEntry` returns an available common record;when all32 are used it releases the first record's instance,compacts the table and returns the exact final-slot alias at02127efc. It does not clear/reserve that record itself. 02021b74 `EfxCommon_FindHandleEntry` searches by key,stopping at the first empty record. 02021a78 `EfxCommon_UnregisterInstance` compacts the matching record by instance pointer without freeing the instance;the existing update caller handles that separately. Original machine compaction,including reused index expressions in C,remains intact.

020276b8 `Efx_ReleaseInstancesByType` destroys all nodes of a selected type's actual instance list,then clears its head;resource groups retain their separate ownership. 02026fa0 `Efx_UpdateInstancesByType` binds each instance and executes the original lifecycle/sequence update,initialization,delay and class-specific release branches. Unknown mask bits,resource selectors,counter units and states0..7 remain raw values,not new mode enums.

02021458 `DList_FreeAllNodes` saves each next pointer,unlinks the node and calls Mem_FreeAny. This is heap-node destruction,distinct from the existing pool-return helper. Its EFX callers use it on their actual owned auxiliary node lists.

02021490 `EfxCommon_InitForScene` resets common lists/records/counter and type2 instances,then follows the original Scene_GetCurrentId/Submode branches to choose common bundles. 020215f4 `EfxCommon_ClearInstancesAndAuxiliaryResources` clears that handle/list state,releases type2 instances and clears/frees auxiliary parsed resources. It leaves the separate resource-group protocol intact.

020d0ca8 `EfxCommon_LoadResourceBundle` loads/creates/parses an actual common EFX bundle into a type2 group and frees its temporary file buffer. The three direct wrappers are020d0ef0 LoadWorldMapResources(kind4,c_all_worldmap.efx),020d0f5c LoadAuctionResources(kind6,c_all_auction.efx),020d0f88 LoadTitleResources(kind7,c_all_title.efx),all prefixed EfxCommon_. These names come from real file paths,not guessed numeric scene categories. 02021af4 `EfxCommon_LoadDefaultResources` loads c_all.efx into a type2 group and invokes its two auxiliary file loaders.

## Auxiliary resource ownership

Actual paths are `effect/common/c_trap.bin` and `effect/common/c_kirari.bin`. These are separate binary resources,no EFX header/version claim is made for them. 02021f40 `EfxCommon_LoadAuxiliaryResources` reads each,parses its owned representation,stores the corresponding owner pointer and frees the temporary file buffer. 02021ffc `EfxCommon_ReleaseAuxiliaryResources` clears those parsed contents,frees each object and clears both pointers.

02022060 `EfxAux_ParseResource` allocates/clears the0x44-byte object,reads the actual byte counts and allocates/decodes nested key/channel/resource arrays using existing helpers. The original flag-dependent resource creation and raw0x1555 key-word adjustment remain unchanged. Neither that flag's intended category nor the key/timing/angle units are assigned names.

020223c0 `EfxAux_AllocPlaybackBuffers` resets its runtime counter and allocates/zeros the actual count-derived working arrays at+0x2c..+0x3c. 02022494 `EfxAux_FreePlaybackBuffers` resets the counter,frees/clears those pointers and retains the parsed resource/object. 02022520 `EfxAux_ClearResource` frees nested parsed key arrays/metadata buffers,then frees the playback buffers. It does not free its own0x44-byte object;the common owner does that afterward. It is not claimed to be idempotent or to release arbitrary external primitive handles. No unproved track/component format names are introduced.

## Dual-screen render data, transform ABI and sort depth

020f9acc `DualScreen3D_GetRenderState` returns the actual shared render-state address. 020f9948 `DualScreen3D_InitRenderState` initializes its matrix,white color/full alpha and original+0x48/+0x49 defaults. It is not a full memset and retains other fields,including the depth-sort offset. Unknown default-byte meanings remain unnamed.

020f9ae8 `DualScreen3D_SetColorAndAlpha` clamps each unsigned RGB input to31,packs BGR555 and clamps alpha to1..31. Actual renderer020f9804 passes that color/alpha into the queued quad packet;the packet packs alpha into polygon attributes and copies the supplied color into vertex color. Unsigned negative-word inputs,minimum1 and the renderer's skip-alpha<=1 branch are preserved.

020f999c `DualScreen3D_SetTransform` accepts three by-value s32 Vec3 records. Original ARM pushes r0-r3 before its normal frame,then uses new-sp offsets d0/d4/d8 for translation,dc/e0/e4 for rotation,e8/ec/f0 for scale. It applies translation,concatenates the three constructed X/Y/Z rotation matrices in the original call order and applies scale. No row/column convention or alternate multiplication order is inferred.

Angle units are independently proved:each rotation component is truncated to u16 and shifted right4 into the actual4096-pair sin/cos table. Quarter-turn pairs at0/1024/2048/3072 are(0,4096)/(4096,0)/(0,-4096)/(-4096,0),so full turn is65536 input units. Matrix/scale coefficients use12 fractional bits;the actual MTX_RotX44_ sets unity0x1000 and MTX_ScaleApply44 performs signed64-bit products shifted12,without an added rounding term. Translation values are passed unchanged to the existing fixed-point matrix operation. No float conversion or Script07 quaternion interpolation conversion is imported here.

020f9ad8 `DualScreen3D_SetSortDepthOffset` stores the raw word at render state+0x44. The real quad path passes it as parameter6 to ov000_01ffcab4,which obtains the position-test XYZ result and queues key=projectedZ-parameter6 through01ffaecc. Sorting01ffad40 passes the actual three-word entries to comparator01ffad20,which returns second.z-first.z. Thus this affects depth ordering,not texture address or geometry translation. Signed/unsigned wrapping remains exact.

## Two complete globals and final audit

| Address | Name | Full configured bound/model |
| --- | --- | --- |
|0211e4b0|gDualScreen3DEffectStatus|Exactly4 bytes before0211e4b4;all task/adapter getters and writers use that complete status word.|
|02127f14|gEfxMapController|Exactly20 bytes before02127f28;typed controller operations own resource key,current handle,last selector,opaque control word and work-buffer pointer across all five words.|

Bounds use all configured symbols,named and anonymous,all kinds. No unnamed tail or partial pointer view receives a new whole-global name. Controller control-word meanings,other mode setters,resource-specific option flags and auxiliary key units remain unresolved in `script_extra_11_unresolved.tsv`. Final read-only preflight/hash/queue/portable-path results are recorded by validation;no production behavior or storage changes are proposed.

Final verification:60 valid/0 refused;all437 frozen source hashes unchanged;43 other accepted queues and current registry disjoint;58 planned source moves and no portable source/object collisions. Canonical overlap is exactly02027de8/020496cc with separately preserved old rows and stronger proof. TSV SHA256:`ccf605c0d65dae2c514af21bc1ffd8a0d412da6ffab969215f746cbdb0dfe98a`.

## Post-snapshot map_locals_01 reconciliation

Parent applied223 scoped bindings across30 prior Script09 owners at baseline72a9f374,before SDK13/Script11 global application. All30 current scoped sources match their manifest proposed hashes. Exactly0 Script11 frozen dependencies changed;each changed file was checked against matching manifest base/proposed hashes and exact identifier-token reconstruction while preserving original frozen bytes. The other437 frozen sources remain byte-identical. No candidate owner overlaps. Original TSV/hash and both exact prior-drop records are unchanged. `script_extra_11_post_map_locals_01.json` records the complete delta,applied-source hashes and preserved prior-record digests. No production was edited.

## Preserved prior-drop resolution proof

# Script11 separately reviewed prior-drop resolutions

Both exact older decisions are preserved below. No canonical ledger is edited by this investigation; parent records reviewed supersession separately.

## func_02027de8 -> Efx_GetHandleStatus

From `docs/research/names/verified-2026-11-23.tsv:248`:

```tsv
func	func_02027de8		drop	Dispatch result is lifecycle state but handle entity remains unproven; trace resource constructors0202443c/02023424 and their file loaders.
```

- Script10 actual EFX headers0010/0009/0008 and all three loader/group/instance ownership chains establish handle entity.
- Original handle status dispatch preserves full incoming handle and has explicit0xffffffff DualScreen3D adapter.
- Pool/map status2 corresponds imported resource ready for instance construction; actual callers request resource,wait,then invoke instance factory.
- Completion is separate:original instance update marks terminal state3 or class entry7,reported as5; absence/invalid status0 also completes predicates.
- DualScreen adapter:magic resource bridge sets status2 before start; task launch sets3; actual task finishes display/resource restoration before storing5.

## func_020496cc -> Efx_WaitForHandleReadyOrAbsent

From `docs/research/names/verified-2026-11-23.tsv:378`:

```tsv
func	func_020496cc		drop	Waits for handle state0/2 but the handle entity remains unproven; classify02027de8 constructors before naming this wait.
```

- Script10 actual EFX headers0010/0009/0008 and all three loader/group/instance ownership chains establish handle entity.
- Original handle status dispatch preserves full incoming handle and has explicit0xffffffff DualScreen3D adapter.
- Pool/map status2 corresponds imported resource ready for instance construction; actual callers request resource,wait,then invoke instance factory.
- Completion is separate:original instance update marks terminal state3 or class entry7,reported as5; absence/invalid status0 also completes predicates.
- DualScreen adapter:magic resource bridge sets status2 before start; task launch sets3; actual task finishes display/resource restoration before storing5.

## Readiness, completion and the alternate backend are distinct

The ready predicate accepts handle0 immediately or raw status0/2. The separate finished predicate accepts handle0 or status0/5. Both wait wrappers perform an unconditional first yield before testing; neither returns a success/error code. Readiness does not mean effect completion, and completion does not promise every resource has been freed.

The original status dispatcher special-cases0xffffffff before high-nibble class dispatch. That sentinel is produced by the magic-resource wrapper for its exact13-ID range and routes through the real dual-screen backend status. Its2->3->5 updates are independently visible in resource selection,task launch and the end of the actual restoration coroutine. Numeric status/selector values outside these proved protocols remain unlabelled.

Original ARM proves hidden handle forwarding in the predicate despite its no-argument draft call, full handle forwarding in the dispatcher, and each wait callback's exact argument/first-yield behavior. Disassembly is saved in script_extra_11_disasm.txt. The earlier Script10 release-dispatch resolution is a separate already accepted history record; it is not overwritten here.

## SDK leads

```tsv
data	data_02124224		drop	First24-byte view is a prefix of the sound-player array; later aliases split fields and the last array interval has unresolved tail ownership.
data	data_02120a74		drop	RTC control base is split from its lock alias; observed callback/output/request fields extend beyond this four-byte configured fragment. Full record and trailing ownership remain unproved.
data	data_02124774		drop	Capture active/type words are a prefix of CaptureParam; this eight-byte fragment is not a whole capture record.
data	data_021213a0		drop	Module-info initialization guard and other cartridge callbacks share a32-byte unit; primary identities for every stored word are not established.
data	data_021247bc		drop	Capture tail fields share a1460-byte unit with worker/thread/message storage; arithmetic layout fits do not establish every original object placement.
data	data_02121140		drop	One-past CARD worker-stack high boundary also starts a32-byte bookkeeping interval before gCardRomState; that following interval is not part of the proved stack.
data	data_0212138c		drop	Primary CTRDGWork accounts for four bytes including lockID; this twenty-byte configured group also contains other private storage not completely mapped.
data	data_0212199c		drop	Whole primary root-list model is twelve bytes but configured interval is36; no list-only claim is accepted for the unknown tail.
data	data_021189e8		drop	Combined1792-byte math lookup interval has multiple roles and only partial primary table correspondence; whole ownership remains unproved.
data	data_0211bcf4		drop	Primary literal occupies 5 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bcfc		drop	Primary literal occupies 5 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bd0c		drop	Primary literal occupies 5 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_0211bd14		drop	Primary literal occupies 5 bytes of the complete 8-byte configured interval; no padded or partial literal-only ownership is claimed.
data	data_02120a78		drop	RTC lock is an interior member view of the control unit beginning four bytes earlier, not a separate forty-byte busy flag.
data	data_02120aa0		drop	Primary CARD enable flag is four bytes while this configured interval is32; no padded scalar-only name is accepted.
data	data_02124db0		drop	Prepare-thread pointer is only the middle word of a twelve-byte archive-stream unit; remaining words need actual placement/consumer proof.
data	data_02118888		drop	First-block page view is a strided u16 member of a six-byte texture table record; do not present it as a separate contiguous base array.
data	data_0211888a		drop	Second-block page view is a strided u16 member of the same six-byte texture record, not a whole independent table.
data	data_0211888c		drop	First-block-size view starts inside that texture record and configured348-byte range extends beyond the96-byte primary table.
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
data	data_0211e940		drop	IRQ callback enable field is a strided alias inside twelve-byte callback records, not an independent flag array.
data	data_0211e944		drop	IRQ callback argument field is a strided alias inside the same table, not an independent contiguous argument array.
data	data_0211fd80		drop	Alias points into the already named256-entry command pool; only a far offset to the last next pointer is used, so a standalone owner name would be false.
data	data_02120a50		drop	PM callback uses the pointer member with eight-byte record stride inside existing power-register result records; not a separate pointer array.
data	data_021213c4		drop	Interior Nintendo-logo view inside the already named192-byte gCtrdgHeaderBuffer; not an independent188-byte header record.
data	data_0212156c		drop	Primary task-info record covers36 bytes, followed by the worker stack beginning02121590; this244-byte interval includes only a208-byte stack prefix, so no task-record-only ownership is claimed.
data	data_021219c0		drop	Sound driver-info flags and initialization state share sixteen bytes; no fully mapped whole-unit model is established from the linked initializer alone.
data	data_021219dc		drop	Post-sleep callback begins this9188-byte interval; callback-only naming would omit driver-info/scratch storage whose exact full placement is unresolved.
data	data_0212423c		drop	Four-byte playable-count view is an interior player-record member, not a separate whole player-state record.
data	data_02124240		drop	Allocatable-channel view is interior to the player array;1128-byte configured interval does not independently establish full array-plus-tail ownership.
data	data_021246a8		drop	ReleaseState passes the start to list removal, but primary list is twelve bytes and the configured interval is76; later object roles are not fully proved.
data	data_0212477c		drop	Capture format view starts inside CaptureParam; the64-byte interval omits both its prefix and trailing fields.
data	data_02124dbc		drop	Free-command list is only the first twelve bytes of a1644-byte interval containing further pool/worker storage. Full object placement cannot be inferred solely from size arithmetic.
func	func_02003348		drop	Empty initialization body has many unrelated primary matches; no independent exact primary caller establishes original API identity.
func	func_02018b5c		drop	Uncalled INT_MAX-return stub has no complete matching named primary implementation and signature.
```

## Script leads

```tsv
symbol	evidence_gap_or_supported_followup	next_lead
func_02021bb0	Writes common instance state only when current state is0/1; full setter contract remains opaque.	Do not assign mode/action labels without complete state/selector callers.
func_02025a38	Parallel pool state setter has same incomplete mode contract and unchecked pointer assumptions.	Resolve all state-setting callers before naming an enable/pause mode.
func_02021bfc	Sets instance bit0x80 without fully proved effect.	Trace actual flag consumers before labels such as visible,paused,looping.
func_02025a98	Pool version toggles same opaque bit.	Retain raw flag until whole effect semantics are established.
func_020250a8	Maps numeric selector toOR flags2/4; intended caller-mode categories are not fully established.	Prove exact orientation/flag consumers before mirror/rotation category names.
func_02024cac	Loads fixed EFX id0x84 but gameplay purpose is unproved.	Inspect real resource contents/render behavior before naming the preset.
func_02024d9c	Loads a title-loop indexed resource and controls a fade/global lock; whole intended UI role remains uncertain.	Read actual scene/resource callers,without naming from numeric id.
func_02024e78	Enables preset fade/release via opaque controller word and hook.	Resolve complete controller protocol before semantic name.
func_02023f58	Map controller uses selector10 and opaque control inputs for release/restore.	Keep whole-mode semantics unresolved;status getter/global ownership are separately proved.
func_02023ec8	Map-controller sequence restart and selector10 exception are known mechanically but intended controller contract is incomplete.	Trace full resource/control callers before naming high-level pause/restore behavior.
func_02022060.flag	Auxiliary parser flag changes resource kinds and adds raw0x1555 to key words; units/category unproved.	Keep argument opaque and preserve exact arithmetic; generic parser naming does not classify it.
func_02021d04	Key-buffer reader shape is known but channel format/unit identity remains unproved.	Pair actual evaluator/resource data before float/angle/position-specific name.
func_02021dc4	Parallel reader has same byte layout; no separate purpose name established.	Do not invent alternate/layer/channel categories only from caller position.
func_020f8edc	Whole dual-screen coroutine has many map/render restoration hooks whose full contract was not selected for naming.	Keep actual task callback anonymous while accepting concrete task-start/status/render helper operations.
func_020f9b34	Two render option bytes map to opaque flags.	Read all renderer consumers before assigning culling/capture/mode meanings.
data_02128068	Pool core/extra flags and wider configured ownership need whole-object proof before global label.	Do not name only sixteen slot records while omitting trailing state.
data_02127d0c	Common handle table contains aliases/counter and a wider configured interval.	Require complete bounds/ownership or separately reviewed core solution;functions are independently supported.
data_02127f28	Map handle array and loader flags known but complete global interval not selected/proved.	Audit all named aliases and adjacent fields before global proposal.
```
