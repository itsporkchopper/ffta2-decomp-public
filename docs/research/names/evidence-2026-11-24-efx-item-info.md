# EFX resources and item-information naming evidence

Nineteenth checkpoint: 89 verified symbol names and 84 scoped bindings across 28 item-information functions. Changes preserve types, layout, declaration order, expressions, ABI quirks and control flow. No earlier canonical drop is resolved. The original 2256 decision rows remain byte-identical.

## EFX resource,sequence,command and audio evidence

# Sound03: EFX archive audio, sequence resources and runtime nodes

50 supported names: **47 registered main C functions and three complete globals**. All accepted rows are five-column `fix` decisions in `sound_extra_03_out.tsv`. Earlier sound_extra_01/02 artifacts are preserved unchanged. This pass is read-only: no production/config/registry/docs edits, Git mutations, compiler invocations, asm_ref generation or builds. Only build research scripts, notes and frozen copies were written. The coordinator/reviewer own semantic approval, application and the post-rename ROM gate.

The initial main-owner freeze was a3f809c0. Coordinator subsequently committed source40e9bd47/docs0d6e10ab for24 overlay-only scoped owners, then confirmed checkpoint18 passes the original ROM SHA-1 `7ec7646c527be6af87e3c7ab0ed454f952842001`. **All118 frozen main/header files remain exact at0d6e10ab**, with no main/registry/config/ledger delta. These names avoid every ov003/ov004 scoped owner. Script investigator confirmed no additional main reservations; SDK investigator owns a tooling plan rather than a new global batch.

## Exoskeleton verification

The original SCAN is `sound_extra_03_scan.md`. Four assumptions were resolved before acceptance:

1. **Refuted:** adjacency to known audio does not establish audio ownership. Broader27f10/27fb8 routines also change unclassified scheduler/map/UI state and remain unresolved. The nine accepted audio helpers follow actual archive retain/play/release calls and sound/effect paths.
2. **Confirmed:** actual EFX parser/owner/callback chains establish the selected sequence-resource/command-resource and runtime-node roles. Current source bodies, complete callers/callees, matching original ARM and real EFX0010/0009/0008 signatures were inspected. Unknown entry categories, flags and interval units remain unclassified.
3. **Refuted:** the cache table is not a complete0x120-byte configured symbol. Its four72-byte records cover0x120, but the interval is0x124, leaving4 unknown bytes. No cache global is named. The three accepted globals independently have exact complete widths4,64,4 with checked writers/whole copies and all named+anonymous main-symbol bounds.
4. **Confirmed:** all candidates are new, active registered C owners or whole globals, absent from canonical history, registry and every accepted/queued output. All frozen C dependencies are actively registered; the shared types header is also frozen. No stale assembly-selected C draft is used as a primary body.

Accepted-row confidence is high after these checks. Four assumptions resolved, two scope-changing refutations, no accepted unresolved assumption. The unresolved TSV retains unsupported leads instead of forcing additional names or inventing gameplay meaning.

## Coherent chain and actual format identity

Existing EfxPool_ImportLoadedResource obtains the selected EFX load buffer, creates its actual resource group and invokes Efx_ParseResource. The parser compares literal EFX0010/0009/0008 signatures and walks length/type chunks. Its general dispatcher02030b1c routes600/610/620 chunks to the copy-based sequence/command/entry importers; its packed-group branch calls the corresponding in-place binders. Those two paths converge on the same current resource-group sequence descriptor table.

Each sequence descriptor supplies command resources consumed by the already named EfxSequence_StartCommand. Command startup/update invokes actual event descriptors, including event kinds5/0x27 routed to0203869c, and creates linked runtime nodes. Sequence/node updates, serial-specific cleanup and current-group/instance destructors complete the ownership chain. This evidence establishes **EFX resources and connected runtime**, not a particle/status/reward/category guess. No SDK exact-name equivalence is claimed.

`_sources/` freezes all118 relevant bodies/models, `_callers.json` records every source reference (declarations included), `_source_hashes.tsv` records exact current hashes/registration, `_disasm.txt` contains original ARM for all47 candidates and `_abi_disasm.txt` adds15 critical constructor/parser/player models. The source snapshots include Efx_ParseResource, raw dispatcher02030b1c, EfxPool_ImportLoadedResource, current group/instance constructors and destructors, sequence/command constructors and SndPlayer load/unload models.

## EFX archive cache: exact objects and player semantics

The cache has four0x48-byte records: reference byte+0,name[0x43]+1 and player word+0x44. The constructor/clear helper zeroes exactly72 bytes, and both init/reset wrappers repeat that exactly four times. Scene setup calls the init wrapper; the broader canonical-dropped reset calls the second wrapper. Both clear records only; **neither unloads archives**. The names distinguish lifecycle entry points without claiming a different clear algorithm.

RetainArchive first matches an existing full archive path and increments the byte count, returning the stored player via output pointer. Otherwise it finds an empty-name record, copies the path, stores count1 and either invokes SndPlayer_LoadArchiveAuto or stores zero under the existing skip-load argument. Current importer supplies zero for that argument. Full-cache fallthrough, volatile reload and absent failure status stay exactly as written.

ReleaseArchive copies the **complete64-byte** path template, appends the supplied basename, searches the full cached path and decrements the byte reference. The original force argument determines whether a remaining nonzero count prevents unloading; otherwise it invokes SndPlayer_UnloadArchive, clears the record and output. Missing-entry/force behavior and byte underflow/truncation are not changed or generalized.

The stored player is a **game-player record pointer**, not the slot index or four-byte SDK sequence handle. Actual SndPlayer_LoadArchiveAuto returns S*, SndPlayer_LoadArchive returns a record within gSndPlayers, and ReleaseAllArchivesTask dereferences its loadFileEntry at+0xa0. The SDK sequence handle is separately embedded at+0x94, and slotIndex is+0xa4. Stale u32/integer prototypes in the anonymous callers remain untouched.

ReleaseAllArchivesTask sets the completion word0 when its task body begins, yields, waits for nonzero current file entries to finish, unloads/clears cache records, then sets1 only after all counts are zero. RequestArchiveReleaseAll creates the actual task callback at heap3/stack0x400/priority0xad. **The request wrapper does not eagerly clear the completion word.** Initial value1 and worker-owned reset timing remain part of the original behavior; the getter is a flag read, not a new per-request synchronization guarantee.

The configured cache interval02128a3c..02128b60 is292 bytes, while four records occupy288 and end02128b5c. The last4 bytes stay unclassified. They are not absorbed as padding, another cache element or a named flag. The bounded-owner lead is preserved for future tooling/review.

## Actual sound-event routes and hidden ABI

PlaySoundEvent is called by actual EFX event dispatch for kinds5/0x27. It uses descriptor name+0x12, one-based sequence byte+0x2a, cached player+0x2c and the original seven-bit byte expression at+0x30. It first tries a loaded archive player, applies `100 - storedValue` with zero fade duration, and starts entry sequenceByte-1. Fallbacks match **actual ROM strings** battle_common.sdat,menu_common.sdat,event_ and sumn_, then call established common/event/player functions. The sumn_ route remains a literal prefix; no unsupported gameplay-category name is assigned to its getter or state.

The descriptor's sequence entry is distinct from player slot/index and SDK track/channel/handle IDs. Missing players/load completion still suppress their original paths; no new wait, clamp, pan, pitch, pause or success result is invented.

Original ARM020386a0 saves incoming **r1** as descriptor in r4. At020386a4 it loads descriptor+0x2c into **r0**, compares against zero and calls SndPlayer_FinishArchiveLoad at020386b0 without replacing r0. Its C draft writes a no-argument call. That hidden player argument is directly proved, not repaired. Similarly command-resource factory02039440 stores the allocation result r0, checks it, then calls initializer0203a08c at0203949c with that same r0 despite the no-argument declaration. The subsequent reset explicitly receives saved command index in r1 at020394a8. All declarations, parameter types, extra/omitted arguments and control flow remain unchanged by naming.

## Sequence/command resource construction and two import paths

A current resource-group subcontext has count+0 and128 sequence descriptor pointers+4. A sequence descriptor is0x6c bytes: its first0x2c bytes contain selective header/selector metadata, followed by16 command-resource pointers. A command resource is0x54 bytes with header+0,an original16-byte auxiliary area at+4 and up to16 entry pointers at+0x14. Runtime sequence contexts0x78 and runtime command records16 bytes are **different objects** already named in earlier passes; none is conflated with resource descriptors.

InitTable clears the128 pointers/count without freeing them. ClearTable follows the original current-group ownership flag: one path frees eligible command resources and the packed block at+0x248; the other releases each individually allocated sequence descriptor. Both reinitialize the table. The flag and subtype meanings stay numeric/opaque, and no unconditional ownership guarantee is implied.

GetOrCreate uses explicit nonzero resource indices, while zero selects a first free sequence slot1..127. A command resource's zero argument instead selects its first free slot0..15. These original sentinel conventions are documented rather than normalized. Release clears/frees the selected descriptor and count; GetOrCreateCommand, ReleaseCommand and AllocateCommandEntry simply carry the established sequence/command/index roles through those actual tables. Original missing bounds/negative-index validation stays unchanged.

CopyHeader handles actual chunk600: copy0x2c bytes from serialized input into an allocated descriptor and finalize selector metadata. BindDescriptor installs the in-place descriptor at input+4, writes its ID and clears16 command pointers. CopyCommandHeader handles chunk610: copy4 header bytes plus the actual counted auxiliary bytes. BindCommandDescriptor installs that descriptor in place and clears its entry pointers with the original count0->16 rule. CopyCommandEntry handles620 by allocating a typed indexed entry, copying payload and invoking the original three-way helper. BindCommandEntry moves payload in place, installs its pointer and invokes the same helper. These are resource import/bind roles; the helper's leaf bodies do **not** establish relocation semantics, so no relocation/fixup name is proposed.

InitDescriptor selectively sets defaults and clears16 command pointers. It does not zero every byte of the0x6c record; the eleven selector bytes are not newly initialized. ClearCommands/ResetDescriptor release nested command resources, reinitialize and store the ID. UpdateLastSelector scans exactly eleven bytes at+0x0a and stores the last nonzero index in the original nibble, preserving the separate original flag clear when the old nibble was15. It does not promise a last command, loop mode or timing unit. Unknown flags and the broader idx[0x22] draft view remain untouched.

CommandResource Init/Reset preserve the header defaults, capacity16, nested-entry releases and index assignment. AllocateEntry replaces an explicit nonzero entry index or chooses a first empty slot, allocates exactly the supplied byte count and writes its index/type bytes. ReleaseEntry frees exactly a present indexed entry. The type byte drives actual existing entry dispatch; no opcode/gameplay category names are inferred from its numeric value.

## Runtime updates, serials and linked nodes

ClearSequencesAndRequestHandleRelease clears all current sequence contexts, requests release for the four stored pool-handle words at instance+0x28 and zeroes those slots. It ignores release status exactly as before. The name deliberately avoids claiming child creation/ownership or immediate destruction: only stored-handle release requests are proved by this body/callee chain.

UpdateSequenceContexts updates node and sequence work, applies the original serial-release transition flags, frees completed contexts and returns the original activity result. A context that existed and finishes during this call still makes that call's result nonzero; the name is not IsFinished/IsReady. EfxSequence_Update advances the original fixed-point accumulator, updates/free commands, schedules descriptor starts/callbacks and returns its original continuation result. No seconds/frame/duration unit is assigned to raw counters or unknown intervals.

ReleaseCommandBySerial frees the first matching runtime command serial at+4 and releases corresponding nodes; ReleaseCommandsExceptSerial frees every other command. Serial is proved by EfxCommand_Init's halfword store and the sequence serial-byte input, and is distinct from tag at+0x0d. Existing signed widths, wrapping, first-match behavior and NULL handling remain unchanged.

A runtime node is concretely allocated/zeroed as0x13c bytes and appended to the current instance's doubly linked list. Its resource/command creator stores the current instance, compound command key and descriptor pointers, binds a context byte, and starts its actual nested runtime pools. **EfxNode** means this allocated linked object; it does not claim an emitter, particle, terrain or status category.

InitContext clears the list/counter words and sets32 reference-tracking record IDs to-1, without implying old-node destruction or zeroing all tracking fields. Create allocates/zeroes/appends one node. Release unlinks it, performs original nested payload cleanup/reference release and frees it; ReleaseAll walks all nodes then clears list/counter. UpdateAll preserves next before update, binds gEfxCurrentNode and releases nodes whose leaf update returns0. Find compares exact compound key plus two discriminator bytes. HasSequenceTag reads node+0x10a, whose value is copied from the current runtime command tag in the actual creator, matching EfxSequence_IsTagActive's associated-node query. ReleaseBySerial/ExceptSerial compare the **low byte** of compound keys against the supplied original integer; no new mask or context filter is added.

## Complete globals and module-specific bounds

| Old symbol | Proposed name | Complete object and successor |
| --- | --- | --- |
| data_0211bf88 | gEfxAudioArchiveReleaseFinished |4-byte initialized word, initial1; next named gAllocMode at0211bf8c. Exactly the worker's0/1 writes and getter read. |
| data_02119900 | gEfxAudioArchivePathTemplate |64-byte initialized buffer: sound/effect/+NUL+50zero bytes; whole64-byte Buf copy proves complete ownership. Next symbol02119940. |
| data_02128b7c | gEfxCurrentNode |4-byte BSS pointer; four writers bind actual allocated/list nodes and one constructor consumer reads it. Next symbol02128b80; no ROM initial-value claim. |

All successors were computed using **every named and anonymous main symbol, all kinds**, from config/usa/arm9/symbols.txt. Overlay maps were not mixed into main bounds. Each original literal relocation word was checked against ROM. Wider current resource/sequence/command pointer labels remain anonymous where only4 of8 bytes are understood, and no mixed object is silently treated as an audio-only global.

## Validation and review inputs

- `_out.tsv`:50 five-column accepted rows, no header. `_unresolved.tsv`:deferred leads, including the4-byte cache tail. `_candidates.json` retains reasons.
- `_validation.json`:47 exact active C registrations/ROM ranges/source hashes,118 immutable main/header snapshots (all C sources complete-registered), all history/queue/registry digests, precise global bounds, casefold source/object namespace result and TSV digest. `_source_hashes.tsv` is the flattened snapshot manifest; `_sources/` holds exact bytes.
- `_disasm.txt`:all47 original ARM bodies; `_abi_disasm.txt`:15 key parser/constructor/player models. `_rom_validation.json` records exact hidden-ABI instruction words/branch targets, callback words, strings/signatures and global relocation references.
- `_finalize.py` and `_rom_verify.py` reproduce read-only checks under build/. Re-running refuses source drift from any frozen snapshot. `PYTHONDONTWRITEBYTECODE=1 python3 tools/rename.py check ...` reports **50 valid,0 refused**. There are no prior canonical decisions (including drops), current registry identities or accepted/queued output overlaps; no canonical supersession is requested.

The whole projected source/object namespace includes current files and all pending accepted queue mappings, with casefold source/object collisions both empty. Every main source hash is unchanged after checkpoint18. The three accepted globals own their complete bounded objects; unsupported tails, no-op hooks, broader state transitions, category flags and relocation semantics remain deferred. No claim is based on an address placeholder, setter shape or adjacency alone.

## Accepted inventory

| Old | Proposed name | Direct source/chain proof |
| --- | --- | --- |
| func_0202802c | EfxAudio_ClearArchiveRecord | Clear exactly0x48bytes in one archive-cache record; no unload is performed. |
| func_02028040 | EfxAudio_InitArchiveCache | Initialize four0x48byte archive cache records through exact clear helper; actual scene initializer calls it. |
| func_02028070 | EfxAudio_ResetArchiveCache | Clear same four archive-cache records during broader EFX reset without inventing archive unload. |
| func_020280a0 | EfxAudio_RetainArchive | Retain matching archive path or record a new one; optionally start automatic game-player archive load and store player pointer. |
| func_02028198 | EfxAudio_ReleaseArchive | Prefix archive basename, decrement matching reference, optionally force unload and clear record/output. |
| func_02028278 | EfxAudio_ReleaseAllArchivesTask | Yield while archive reads complete, unload/clear all cached players and set completion flag only once counts are zero. |
| func_0202833c | EfxAudio_RequestArchiveReleaseAll | Create actual archive-release coroutine; preserves completion-flag scheduling behavior. |
| func_0202835c | EfxAudio_IsArchiveReleaseFinished | Return bounded completion word written by release-all coroutine; request does not eagerly reset it. |
| func_0203869c | EfxAudio_PlaySoundEvent | Actual EFX event callback plays loaded archive sequence or named common/event/prefix-selected player with existing volume calculation. |
| func_0203887c | EfxSequenceResource_InitTable | Zero128 sequence descriptor pointers and count in currently bound resource-group subcontext. |
| func_020388bc | EfxSequenceResource_ClearTable | Release current sequence resources through original borrowed/packed ownership branches then reinitialize table. |
| func_020389a8 | EfxSequenceResource_GetOrCreate | Return existing explicit-index descriptor or allocate/init0x6c descriptor; index0 searches free1..127. |
| func_02038a58 | EfxSequenceResource_Release | Release descriptor command resources, free descriptor, clear128table slot and decrement count. |
| func_02038ab4 | EfxSequenceResource_GetOrCreateCommand | Resolve/create sequence descriptor then resolve/create its command descriptor. |
| func_02038ad8 | EfxSequenceResource_ReleaseCommand | Release selected command resource only when selected sequence descriptor exists. |
| func_02038b00 | EfxSequenceResource_AllocateCommandEntry | Resolve/create selected sequence and command resource then allocate its typed entry of supplied byte size. |
| func_02038b30 | EfxSequenceResource_CopyHeader | EFX chunk600 path copies0x2c header into allocated descriptor then updates last-selector metadata. |
| func_02038b68 | EfxSequenceResource_BindDescriptor | Packed EFX chunk600 path binds in-place descriptor, installs ID, clears16 child pointers and updates selector metadata. |
| func_02038be8 | EfxSequenceResource_CopyCommandHeader | EFX chunk610 path copies4-byte command header and counted payload into allocated command resource. |
| func_02038c34 | EfxSequenceResource_BindCommandDescriptor | Packed chunk610 path installs in-place command descriptor and clears its entry pointers using original0-to16 count normalization. |
| func_02038ca8 | EfxSequenceResource_CopyCommandEntry | Chunk620 path allocates entry from encoded sequence/command/entry IDs, copies payload and invokes original type dispatch. |
| func_02038d18 | EfxSequenceResource_BindCommandEntry | Packed chunk620 path compacts payload in place, installs pointer in command entry table and invokes original type dispatch. |
| func_020392fc | EfxSequenceResource_InitDescriptor | Initialize actual0x6c sequence descriptor defaults and16 command pointers with selective original writes. |
| func_020393a8 | EfxSequenceResource_ClearCommands | Release/free all16 command descriptors owned by supplied sequence descriptor and clear pointers. |
| func_020393f4 | EfxSequenceResource_ResetDescriptor | Release old command resources, reinitialize descriptor and store supplied resource index byte. |
| func_02039440 | EfxCommandResource_GetOrCreate | Return existing command descriptor or allocate/init0x54 descriptor in explicit/first free16slot. |
| func_020394d0 | EfxCommandResource_Release | Clear nested entries, free selected command descriptor and clear sequence resource slot; original range guard retained. |
| func_02039514 | EfxSequenceResource_UpdateLastSelector | Scan11 selector map bytes and record last nonzero index in existing nibble, preserving original flag/sentinel side effect. |
| func_0203a08c | EfxCommandResource_Init | Initialize command-resource header/default16entry capacity and clear entry pointers. |
| func_0203a0d0 | EfxCommandResource_ClearEntries | Delegate to command-resource reset with resource index zero, releasing old entries. |
| func_0203a0e0 | EfxCommandResource_Reset | Release present child entries, restore16capacity and write original index/header defaults. |
| func_0203a14c | EfxCommandResource_AllocateEntry | Replace explicit-index entry or allocate first empty entry, store entry index/type and pointer. |
| func_0203a1ec | EfxCommandResource_ReleaseEntry | Free selected present entry and clear exact pointer; no extra index validation. |
| func_02038f6c | Efx_ClearSequencesAndRequestHandleRelease | Clear current sequence contexts then request release of four stored pool-handle words and zero those slots; no child-category or immediate-teardown claim. |
| func_02038fbc | Efx_UpdateSequenceContexts | Update current16 sequence contexts and associated nodes, free completed contexts and preserve original activity return semantics. |
| func_02039838 | EfxSequence_Update | Advance supplied sequence state, update/free commands, dispatch descriptor schedules/callbacks and return original continuation result. |
| func_02039ef8 | EfxSequence_ReleaseCommandBySerial | Release first matching command serial and associated low-byte node keys with original NULL behavior. |
| func_02039fb0 | EfxSequence_ReleaseCommandsExceptSerial | Release all nonmatching command serials and associated low-byte node keys. |
| func_0202f654 | EfxNode_InitContext | Initialize current node-list context and32 key/ref tracking records; no prior-node freeing implied. |
| func_0202f8ec | EfxNode_ReleaseAll | Traverse/release every current node then zero list head/tail and original counter. |
| func_0202f93c | EfxNode_Create | Allocate/zero0x13c-byte runtime node and append to current instance node list. |
| func_0202f9ac | EfxNode_Release | Unlink node, release owned child payload/list and reference tracker then free runtime allocation. |
| func_0202fd64 | EfxNode_ReleaseBySerial | Release nodes whose compound key low byte equals supplied command serial; exact comparison retained. |
| func_0202fda8 | EfxNode_ReleaseExceptSerial | Release nodes whose compound key low byte differs from supplied command serial. |
| func_0202fdec | EfxNode_UpdateAll | Advance original context counter, bind/update each node and release those whose update returns zero. |
| func_0202ff28 | EfxNode_Find | Find current-list node by exact compound key and two discriminator bytes; retain their original widths/comparisons. |
| func_0202ff78 | EfxNode_HasSequenceTag | Search current node list for exact stored sequence tag at+0x10a. |
| data_0211bf88 | gEfxAudioArchiveReleaseFinished | Complete4byte initialized completion word, only release-all worker writes0/1 and getter returns it. |
| data_02119900 | gEfxAudioArchivePathTemplate | Complete64byte initialized path-template buffer copied whole before appending archive basename; actual sound/effect/ prefix. |
| data_02128b7c | gEfxCurrentNode | Complete4byte current runtime-node pointer bound from allocated/list nodes before actual update/render handlers. |

Output TSV SHA256: `4190bba6ff598c6455484592176a414bb48705d0a95fffefc1a273929f7c50ba`.

## Item-information and unit-stat display evidence

# game_extra_04: item information and unit-stat display

39 proposed acceptances: 35 functions and 4 complete-owner/member globals. All are still anonymous in the checkpoint examined. No production files, git state, builds, or external applications were modified. Output is `game_extra_04_out.tsv`; every row has five columns and verdict `keep` because these are fresh, independently supported proposals rather than repairs to prior names.

## Frozen scope and exclusion audit

- Root confirmed checkpoint `0d6e10aba303e8e59d2d7d25b5bf62fcb36c2c13` after the original-ROM gate. `game_extra_04_snapshots/` contains the exact registered C, direct callers/callees and shared-model evidence used here, plus every module's complete symbol and relocation files, main delinks, rename registry and canonical decision ledger. 569 frozen files have SHA-256 entries in `game_extra_04_validation.json`.
- All accepted registry pairs, all canonical decisions including historical drops, and every accepted `*_out.tsv` / `*verified.tsv` under the research artifacts were excluded before choosing candidates, then checked again after generating output. Existing accepted `ItemInfo_RequestRefresh` is used as evidence, not proposed again. There is no Sound03 EFX/sequence/audio-cache overlap.
- Every proposed function is registered in main `delinks.txt`, belongs to main namespace and has the actual configured code size. No overlay address was interpreted as main code. Overlay011 callers are explicitly named with their module in frozen paths and are evidence only.
- Original extracted main bytes equal `build/arm9.bin`, SHA-256 `35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330`. `game_extra_04_disasm.txt` was generated directly from those original bytes with ARMv5TE objdump. 213 function-contained main relocations were independently decoded: ARM calls match their actual PC-relative branch destinations and literal loads contain the configured target address. Details are in `game_extra_04_rom_validation.json`.
- Existing named and anonymous symbol bounds remain intact. The proposed globals and one explicit interior view do not absorb or delete member aliases. Full before/after region boundaries and every contained label are recorded in the validation file.

## Shared owner, task lifecycle and graphics

`data_02132634` is the full item-info owner, not only a unit pointer or a single display flag. Its configured interval is `[0x02132634,0x021326d4)`, 0xa0 bytes. The registered functions use the whole range through the final word at +0x9c, and all consumers belong to these item-info/unit-stat views:

| Offset | Established role | Concrete consumers |
| --- | --- | --- |
| +0/+1 | page index/page count | 02111504/02111568 wrap them; 0210eed0 builds six-entry pages; 0210fa20 renders the selected page |
| +2 | list entry count | 0210eed0 stores ability-list size; rendering bounds six-entry pages with it |
| +4 | selected item ID | ItemData_GetRecord in 02110504/02111ad4/02112384; item-name message offset in 02111a50 |
| +8 | unit-view/item-view selection | 02111274 writes 1; 02112054 writes 2 |
| +0xc | retained common graphics payload | 02111894 transfers it out of the request; 02111900 frees and clears it |
| +0x10/+0x18/+0x24 | owned ability-detail/list buffers | 0210eed0 allocates/populates; 021113b4 releases |
| +0x14 | unit record pointer | Unit_GetProperty and unit stat helpers consume it directly |
| +0x1c | ability category selector | 0210eed0 chooses unit ability-list flags; 0210fa20 chooses its category icon |
| +0x20 | view task active | view tasks set it before loading, clear it after exiting; transition task waits on it |
| +0x28 | specialized compatibility view active | 02112884 starts it, 021125e4 runs it, 021128b4 closes it; no gameplay class name assigned |
| +0x2c | task shutdown request | all three view loops terminate on it |
| +0x30/+0x34/+0x38 | text/detail/full redraw requests | 02111274 and 02112054 consume and clear them |
| +0x3c | load/setup ready | 0210e494 clears; 0210e4cc sets after upload completion; 021125e4 does likewise |
| +0x40..+0x94 | exact interior alias `data_02132674`, 21 pointers (84 bytes, exclusive end +0x94) | 0210e4cc stores one pointer derived from current BG2 and 20 from loaded stat tilemaps; 0210e940 frees all 21; 021104a8 uploads a selected entry |
| +0x94/+0x96 | cached unit-name/type text values | 0210f920/0210f9ec create/destroy their text handles |
| +0x98 | OAM slice cursor | 0210fa20 stores and uses it to clear/update the detail OAM slice |
| +0x9c | shared-graphics load ownership flag | 02111804/02111894/02111900 |

These accesses prove the full owner `gItemInfoState`. Padding and still-anonymous interior symbols are not assigned additional meanings.

- `02111274 -> ItemInfo_RunUnitViewTask`: selects unit view, prepares graphics with 0210e494/0210e4cc, then handles redraw work. Full refresh resets ability page counters, updates unit labels, reconstructs detail text and draws unit stats. It yields until shutdown and clears +0x20 on exit. `02111394 -> ItemInfo_StartUnitViewTask` creates this exact callback via Task_Create; the actual function literal is verified in ROM.
- `021113b4 -> ItemInfo_StopUnitView`: requests shutdown, releases graphics/labels, releases the three owned ability buffers from resource heap 4 and shuts down the item-icon helper. It is a shutdown request plus resource teardown, not a claim that the task was synchronously joined.
- `02112054 -> ItemInfo_RunItemViewTask`: selects item view, shares the graphics loader, and refreshes item name plus item stats/ability details. `021120f4 -> ItemInfo_StartItemViewTask` creates it; `02112114 -> ItemInfo_StopItemView` requests shutdown and releases its graphics/name/icon resources.
- `021121c0 -> ItemInfo_IsReady` reads +0x3c. `02112374 -> ItemInfo_IsTaskActive` reads +0x20. The concrete consumers in main 0210148c distinguish readiness (wait until true) from task exit (wait until false), so these are not interchangeable generic status getters.
- `02111804 -> ItemInfo_BeginSharedGraphicsLoad`: initializes a retained graphics request and a palette/resource request via MenuGraphics_BeginResourceLoad. It does nothing if shared payload +0xc already exists.
- `02111894 -> ItemInfo_PollSharedGraphicsLoad`: waits for both requests, transfers the completed graphics request payload into owner+0xc, clears the request's former ownership pointer and returns completion.
- `02111900 -> ItemInfo_ReleaseSharedGraphics`: releases both request objects, frees retained graphics data and clears pointer/load flag. `0211195c -> ItemInfo_GetSharedGraphicsData` returns precisely that retained payload, without pretending it is a texture address or decoded struct of some unproved shape.
- `0211198c -> ItemInfo_AreTextTransfersComplete`: calls 02057354 for the value at 0211e87c+4, the u16 at owner+0x96 and ten detail-panel handles. The owner+0x96 value is also written as a cached Unit_GetProperty(unit,0xc) text value by 0210f920 and cleared by 0210f9ec; its use here is preserved without assuming a uniform handle field or classifying it as a bug. ROM 021119bc performs LDRH r0,[r0,#0x96] and 021119c8 calls 02057354; 021119f4 calls the same target for each panel handle. That callee forwards its incoming r0 to Obj_FindById at 02053150, then checks GraphicsTransferQueue_ContainsTransfer before returning completion. This proves the existing graphics-transfer predicate, without claiming every retained text window is checked or that the cached value is always a handle.

## Selected unit/item and equipment comparisons

- `02111490 -> ItemInfo_SetUnit`: updates owner+0x14 and requests full refresh if changed. The field is consumed by Unit_GetProperty and the unit-stat aggregator, not inferred from address proximity.
- `0211213c -> ItemInfo_SetItem` and `02111624 -> ItemInfo_GetItem`: operate the item ID at +4 used by ItemData_GetRecord and item-name lookup. `021115c8 -> ItemInfo_SetComparisonItem` additionally enables the item comparison mode for the applicable current detail view. `021122fc -> ItemInfo_ShowItemComparison` requests item-ability detail view 2, installs the item and selects comparison mode 2 if previously disabled.
- `0211173c -> ItemInfo_PreviewEquipmentStats`: calls 020b9d28 with selected unit and the supplied equipment array. That helper invokes the equipment stat aggregator 020b99cc for eight properties. Independently, overlay011 `02133f08` copies five u16 equipped items from unit+0x44, substitutes the candidate item in the selected slot and passes this exact five-item array to 0211173c. Overlay011 `02139310` and `0213855c` provide further preview callers. The argument is an equipment-array pointer, not an item ID or flag.
- `02111788 -> ItemInfo_ClearStatComparison`: clears 0x14 bytes starting at `data_021326d4`; `021117b8 -> ItemInfo_SetComparisonStats` writes direct mode 3 and copies eight supplied u16 values. `02110504 -> ItemInfo_DrawUnitStats` proves interpretation by drawing current equipment-derived stats, selected item bonuses and preview deltas according to mode. No numeric property is given an unproved HP/MP/strength/stat label.
- `data_021326d4 -> gItemInfoStatComparison` is the exact whole 0x14-byte block ending at `data_021326e8`: mode u32 + eight u16 stats via interior alias `data_021326d8`. Both the full clear and all setters/renderer agree on this size. The original interior alias remains untouched.
- `02111a50 -> ItemInfo_UpdateItemName`: selected item zero clears; otherwise displays message ID item+0x2af8 and the item icon at slot 6. `02111a24 -> ItemInfo_ClearItemName` destroys the two retained name handles and removes slot 6 icon. This operation does not rename unrelated general Obj methods.
- `02111ad4 -> ItemInfo_DrawItemStats`: reads the selected ItemData record's stat bonus fields, handles two saved-variable-adjusted item bonuses, enumerates up to three learned-ability entries and draws names/progress/type icons. No specific meaning is assigned to the two saved variables or individual bonus offsets.

## Detail panels, equipment slot and ability pages

The detail selector is not the menu-transition mode. `021121f0` and `0210ecf4` establish a separate sliding detail panel. `0210eed0` constructs text, and `0210fa20` constructs the matching OAM contents:

- Selector 1 reads five equipped item IDs from the selected unit, then other ability/command descriptions. Selector 2/3 reads selected item abilities. Selector 4 builds and draws the unit ability list in six-entry pages. Individual subtype enum labels beyond these concrete consumers remain unassigned.
- `021121f0 -> ItemInfo_RequestDetailView`: zero requests leaving; a nonzero selector starts entering from hidden or schedules replacement after leaving the current view. It stores next selector and scroll endpoint/step, refreshes text and sets redraw flags. When a specialized view owns the screen, it stores the requested selector for later.
- `021121d0 -> ItemInfo_GetDetailView` reads that selector. `021121e0 -> ItemInfo_GetDetailTransitionState` reads its animation state, distinct from readiness and task active.
- `02112334 -> ItemInfo_IsDetailTransitioning` accepts states 1, 3 and 4. The updater proves these are entering, leaving and replacing: it advances the panel X offset, calls Bg_SetSubScroll, destroys text when leaving and installs the queued selector when replacing. State 2 is stable shown, state 0 hidden.
- `021114bc -> ItemInfo_ShowEquipment`: requests selector 1 and writes equipment-slot selection at `data_0211e87c+0xc`; the OAM renderer draws that slot cursor only for stable view 1. It clamps values >=5 to slot 4 using a signed comparison, preserving the negative sentinel used by callers; no source signature or behavior changes proposed.
- `021114e8 -> ItemInfo_ShowAbilityCategory`: requests selector 4 and sets the category. `02111634 -> ItemInfo_SetAbilityCategory` changes the category, resets page counters and schedules reconstruction. Main 0210eed0 and overlay011 02135fa0/02135e6c establish the category/list relationship without assigning guessed names to codes 0x60..0x64.
- `02111504 -> ItemInfo_NextAbilityPage`, `02111568 -> ItemInfo_PreviousAbilityPage`: operate only when ability detail view is shown and page count >1. They wrap index, schedule text redraw and play navigation sound. The paged renderer independently indexes item-info arrays with page*6+entry.

`data_02132bc4 -> gItemInfoDetailPanel` is the full owner cleared by 0210e378 with size 0x50, ending exactly at `data_02132c14`. It contains 0x14 bytes of selector/queued-selector/transition/scroll state, ten s32 text handles and ten u16 cached text values. The initializer clears all 0x50 and seeds the scroll position; text cleanup and update functions use the same complete owner.

`data_02132bd8 -> gItemInfoDetailTextHandles` is the exact interior view at owner+0x14, ten consecutive s32 handles. 0210e378 initializes ten entries to -1; 0210e3e0 destroys all ten, then clears the accompanying ten u16 cached values. All nine following named/anonymous per-handle aliases and the cached-value alias `data_02132c00` are preserved in the snapshot and proposed application.

## Hidden ABI and menu readiness

`021121b4 -> ItemInfo_IsMenuTransitionIdle` has an underdeclared matched C body (`void` wrapper calling 02101b84). The original ROM is exactly:

    021121b4  ldr ip, [pc]
    021121b8  bx ip
    021121bc  .word 02101b84

The target returns `gMenuGraphicsControl.f8 == 0`, the inverse of the menu-transition busy guard. This is a tail branch, not a void-only call. It preserves the target's result in r0 directly to the original caller. Overlay011 02140174 and 0213ff40 explicitly declare and test this return as a predicate. The exact three original words are asserted in the validation script. No ABI/signature implementation edits are included.

## Deliberate deferrals and limitations

`game_extra_04_unresolved.tsv` records unclassified nearby helpers rather than names based on enum numbers, draw offsets or palette addresses. In particular, the specialized equipment-compatibility view has clear rendering/lifecycle operations but its icon-entry/class semantics were not independently classified here; transition wrappers choosing modes 0/1/7/8/15/16/17/18 remain leads until their whole transition behavior is independently reviewed. No guessed unit job/race labels, status flags, saved-variable meanings or palette color roles were accepted.

Validation establishes valid/unique identifiers, absence of queued/history collisions, registered sources, original-ROM call/literal identity, exact complete owners/member views, namespace preservation and portable filename/object paths. Root remains responsible for independent semantic review, applying the identifiers, match checks and the full original-ROM SHA-1 gate.

## Independent evidence correction

The original frozen final artifacts are preserved under `game_extra_04_independent_correction_original/`. Names, kinds and verdicts are unchanged. Original ROM CMP r7,#0x15 at 0210e8d8 and 0210e9f4, indexed store/load at 0210e880/0210e9d8, and base literals 02132674 at 0210e934/0210ea24 prove 21 pointers, occupying `[02132674,021326c8)` = owner offsets `[0x40,0x94)`. The two loops are independently documented in `game_extra_04_independent_proofs.json`; 20 is the number of loaded tilemap requests, with the initial current-BG2-derived entry making 21 stored pointers. The stop-unit-view reason now correctly identifies the three freed pointers (+0x10/+0x18/+0x24) as ability-detail/list buffers allocated by 0210eed0, distinct from the inline comparison block. The transfer-predicate reason is narrowed to its exact mixed inputs, retaining the observed owner+0x96 cached-value use and original C declarations.

## Independent gameplay review and corrections

# Independent review: game_extra_04

PASS for all 39 accepted names (35 registered C functions, four globals/member views), against the root-confirmed baseline `0d6e10aba303e8e59d2d7d25b5bf62fcb36c2c13`. No production files, config, Git state or builds were changed by this reviewer. This review covers identifiers only; all original types, declarations, qualifiers, layouts, expressions and control flow remain intact.

The corrected TSV SHA-256 is `c5f03d8948e4933703dd74b9918527d840b153b7ca9a78cfc57dda1567b6e99f`. Its 39 kind/old/new/verdict tuples are identical to the original frozen TSV `0309f585b3534d7541777d1693933933233dc93e1406610d939fba05a29f3eed`. Root applied the guarded research-artifact correction; all five corrected hashes and all five original backups have been independently rechecked. Corrected evidence SHA-256: `4a25e5d86bd8f2bf9ef2fd4837f9cf4fbd364c468271746c3446563de156a65e`.

## Findings and resolutions

1. **Stat tilemap pointer count corrected.** The original reason/table said 20 pointers. Registered producer 0210e4cc and teardown 0210e940 each iterate 21 times. Original ARM has CMP r7,#0x15 at0210e8d8/0210e9f4, indexed pointer store/load at0210e880/0210e9d8, and base literal02132674 at0210e934/0210ea24. Twenty loaded tilemap requests plus one current-BG2-derived entry yield 21 stored pointers. Their 84 bytes occupy `[02132674,021326c8)`, owner offsets `[0x40,0x94)`. Owner+0x94/0x96 cache values, +0x98 cursor and +0x9c load ownership are distinct. `gItemInfoState` still accurately covers the full 0xa0-byte grouped owner.
2. **Completion-predicate wording narrowed.** Original 0211198c polls02057354 for the word at0211e880, the halfword at owner+0x96, and ten panel handles. Other observed consumers 0210f920/0210f9ec write owner+0x96 as a cached Unit_GetProperty(unit,0xc) text value. Original LDRH at 021119bc and BL at 021119c8 confirm that mixed use.02057354 preserves incoming r0 into Obj_FindById02053150 before checking GraphicsTransferQueue_ContainsTransfer. The accepted name describes the established transfer-completion predicate; corrected wording claims neither all retained windows nor a uniform handle field. This review does not classify the cached-value usage as a bug.
3. **Freed-buffer role corrected.** StopUnitView frees owner+0x10/+0x18/+0x24. Their producer 0210eed0 allocates ability-detail/list buffers; they are separate from the inline comparison block. The reason now says ability-detail buffers. The name remains supported as shutdown request plus teardown; it does not promise synchronous task exit.

All three were evidence/reason corrections. No accepted name, original C ABI or source implementation changed.

## Independent semantic checks

All35 registered bodies were read, together with direct-caller contexts and decisive callees/models. A per-symbol rationale for every one of the 39 rows is in `game_extra_04_independent_semantics.json` and embedded in the proofs file.

- Unit/item identity follows actual Unit_GetProperty consumers, ItemData_GetRecord40-byte record lookup, item-name message offsets and callers, rather than address proximity. Eight-stat aggregation020b9d28 calls 020b99cc for eight properties. The latter reads five equipped u16 items from unit+0x44 or the supplied substitute array. Three independent ov011 callers copy precisely 10 bytes, replace one slot and call0211173c. Original 0211173c passes output inr0, selected unit inr1 and that array inr2. Original u32/opaque C declarations stay unchanged.
- Unit/item task callbacks, readiness and active/shutdown words agree with Task_Create literals and the transition manager's separate wait conditions. Starts install callbacks02111274/02112054 at priority 3 with ID 0xbc; stops request shutdown and release resources. The specialized third view shares the active owner; no guessed class/race/compatibility subtype name is introduced.
- Equipment detail 1 uses five equipment IDs and a slot cursor.021114bc preserves its signed clamp and negative caller sentinel despite the matched u32 parameter declaration. Detail 4 builds category-selected six-entry ability pages; next/previous functions operate only in shown state and wrap their page byte. Detail selectors and animation states are independently consumed by 0210eed0/0210fa20/0210ecf4; unknown enum labels, flags, saved-variable meanings and individual stat identities remain unassigned.
- Item name/icon clear/update and item/unit OAM renderers have the claimed roles. Shared-graphics start/poll/release/getter operations agree on the exact retained pointer and ownership transfer. No pointer is given an unproved decoded resource type.

## Complete globals and preserved aliases

Every bound was recomputed using all 9945 configured symbols across 21 namespaces, including named neighbors, anonymous neighbors and existing interior aliases.

| Name | Proven interval | Model and retained aliases |
| --- | --- | --- |
| gItemInfoState | `[02132634,021326d4)`,0xa0 bytes | Grouped owner through final+0x9c word; existing02132674 pointer view remains separate.21-pointer model ends at owner+0x94. |
| gItemInfoStatComparison | `[021326d4,021326e8)`,0x14 bytes | Whole clear 0x14; mode word plus eight u16 stats at preserved interior021326d8; setters and renderer agree. |
| gItemInfoDetailPanel | `[02132bc4,02132c14)`,0x50 bytes | Whole initializer clear0x50;0x14 control bytes, ten s32 handles and ten cached u16 values; all 12 current base/member labels retained. |
| gItemInfoDetailTextHandles | `[02132bd8,02132c00)`,40 bytes | Interior panel+0x14 view; ten init/destruction iterations and ten existing per-handle labels; following cached-value alias02132c00 remains distinct. |

These are complete grouped-owner or explicit member-view names. Interior labels are preserved, not treated as independent allocation boundaries. No unknown tail is silently absorbed into a scalar or homogeneous array.

## Tail thunk and hidden return

Original main021121b4 is exactly `e59fc000 e12fff1c 02101b84`: LDR ip,[pc], BX ip, target literal. It preserves caller LR and transfers directly to 02101b84. The latter loads `gMenuGraphicsControl+8` (absolute02131cf8), returns r0=1 for zero andr0=0 otherwise, and BX LR returns to the original caller. MenuTransition_Start sets this busy word, and 0210148c clears it after completion.

Four original ov011 BL sites (02140004, 0214012c, 0214029c, 02140528) decode to **main**021121b4 and immediately execute CMP r0,#0. This independently proves the hidden idle result despite the matched wrapper's declared void signature. The naming pass must retain that declaration and original implementation. Both main/overlay ROM hashes and each call/compare word are recorded in the proofs.

## Mechanical evidence and exclusions

- 569 immutable snapshot files each match their recorded SHA-256 and current naming-tree bytes exactly. All35 selected source paths are registered in main delinks and match their configured ARM function envelopes. Each current signature, source hash and original ROM envelope hash is recorded.
- 213 selected-function relocations were freshly parsed and decoded from original ROM: every ARM branch destination and literal word matches its main-qualified target.194 incoming candidate references were also decoded:136 main,56 ov011, two ov008. Overlay origins came from extracted module metadata. No cross-overlay address conflation.
- Original main bytes equal the existing built main image, SHA-256 `35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330`; no build was run.
- 72 current queued/history decision inputs were scanned, including entire canonical history regardless of verdict and all accepted research outputs/verified tables. Current registry, existing C-token namespace, proposed identifiers, portable source/sidecar/directory paths and generated object paths have no overlap/collision. Existing same-owner C/assembly representations are handled as one object owner.
- Independent audit executed successfully under Python 3.9.6 and 3.14.4; generated proof bytes are identical. It does not import or run the author's generator/validator. Independent disassembly of all 35 envelopes and decisive dependencies is saved separately.

## Remaining limits and follow-up

The owner+0x96 mixed cache/completion usage remains intentionally unclassified beyond observed behavior. Unknown flags/modes and underdeclared C ABI remain intact. Root's matching checks and full original-ROM SHA-1 gate remain the integration proof; this read-only review did not compile or rebuild.

A future name for existing interior02132674 can truthfully describe a **21-entry stat tilemap pointer view**, backed by the producer/teardown/upload chain above. It must remain a view within gItemInfoState and account for the following 12 owner bytes rather than label the whole current 96-byte alias interval as a pointer array. No additional name is accepted in this 39-row batch, and no bounded-data helper implementation is part of this review.

## Independent runtime provenance

# Interpreter provenance follow-up

The Game04 historical report/verdict inserted version strings 3.9.6/3.14.4 from prior session context; the two original audit invocations did not capture interpreter provenance. Their exact historical executable/resolved paths are **unrecorded**. This addendum corrects the provenance claim without rewriting the frozen historical report, verdict or proofs.

Fresh observed runs on 2026-11-24:

| Command | Observed sys.executable | Resolved executable | Actual version |
| --- | --- | --- | --- |
| `/usr/bin/python3` | `/Library/Developer/CommandLineTools/usr/bin/python3` | `/Library/Developer/CommandLineTools/Library/Frameworks/Python3.framework/Versions/3.9/bin/python3.9` |3.9.6 |
| `python3` | `/Users/jocole/.pyenv/versions/3.14.4/bin/python3` | `/Users/jocole/.pyenv/versions/3.14.4/bin/python3.14` |3.14.4 |
| `/opt/homebrew/bin/python3.14` | `/opt/homebrew/opt/python@3.14/bin/python3.14` | `/opt/homebrew/Cellar/python@3.14/3.14.6/Frameworks/Python.framework/Versions/3.14/bin/python3.14` |3.14.6 |

These are distinct currently observed interpreter paths. No upgrade mechanism or historical path attribution is inferred.

All three fresh executions passed the unchanged Game04 audit assertions and generated proof bytes identical to frozen SHA-256 `f93436229d140e381c983140c37b10f29273ad6926e008cce1c8d8c338c5a010`. Dynamic provenance files record UTC timestamp, invocation, sys.executable, resolved path, complete sys.version, executable hash, audit-script hash and fresh proof hash.

The initial unfiltered fresh runs stopped at the queue exclusion assertion because the coordinator subsequently created `landing19_verified.tsv`, intentionally composing these same 39 accepted pairs with Sound03. No success was claimed for those attempts. Fresh successful runs replayed exactly the original 72 queued/canonical inputs, first verifying every original input hash. The wrapper changes no source or assertion: it restricts queue enumeration to that exact frozen set and redirects only the final proof write to a new runtime-specific artifact. All 569 current snapshots, 213 owner relocations and 194 incoming references were rechecked. Exclusion checks for unrelated rows are unchanged. The aggregate's 39 kind/old/new/verdict tuples were independently confirmed identical.

The bounded red probe differs from Game04 metadata: `bounded_data_support_01_red_probe.py` records `sys.version.split()[0]` dynamically. Its frozen red-state JSON files therefore contain actual observed versions 3.9.6 and 3.14.4, while their historical executable/resolved paths remain **unrecorded**. The bounded independent review's 3.14.6 observation and our current Homebrew 3.14.6 observation do not contradict a separate 3.14.4 run. The frozen bounded outputs and audit hashes remain unchanged; this follow-up does not rerun or alter the bounded fixtures.

No production files or frozen historical outputs were changed. The naming verdict remains PASS; the distinction concerns interpreter provenance only.

## Unresolved EFX leads

```tsv
data	data_02128a3c	gEfxAudioArchiveCache	drop	Four0x48byte cache records establish0x120bytes, but all-main-symbol bounds give0x124 ending02128b60;02128b5c..5f are unclassified. Preserve bounded-owner lead; do not absorb tail as padding or add a global label.
data	data_02128f34		drop	Current sequence-resource-table pointer is proved in first4bytes, but configured main interval is8bytes. Remaining4bytes unclassified; no whole-interval pointer name.
data	data_02128f3c		drop	Current runtime sequence pointer is proved in first4bytes of8byte main interval; preserve unknown trailing4bytes and shifted views.
data	data_02128f44		drop	Current runtime command pointer is proved in first4bytes of8byte main interval; do not silently claim full8byte object.
data	data_021289cc		drop	Mixed12byte record includes selector-control word, saved streamed-volume word and map-delay flag; audio-only whole-record ownership is false. Trace all fields before a broad module name.
data	data_02128b80		drop	Standalone4byte pointer leads to current instance node context; full writer/consumer and model audit deferred beyond frozen50. Do not conflate it with node object pointer02128b7c.
func	func_02026e88		drop	Canonical history already drops this broad multi-subsystem reset. Sound03 proves only its archive-record reset callee; does not supersede canonical drop or infer remaining side effects.
func	func_02027f10		drop	Saves/halves streamed audio volume for selected IDs but also changes scheduler/map/UI state and delayed task behavior. Whole-function audio-only purpose is unsupported; trace remaining callees first.
func	func_02027fb8		drop	Restores some audio state but also reverses unresolved scheduler/map/UI side effects; omitted fade argument is another ABI lead. Do not guess global pause/resume semantics.
func	func_0202fe54		drop	Node traversal invokes a secondary operation under resource kinds2,0xb/0x12 and0x40 predicates; render/category meaning of these numeric tests remains unsupported.
func	func_0202f6a8		drop	32entry node key/context reference tracker increment is understood, but exact compound-key and deferred-flag/compaction contract needs full paired2f728/2f804 audit before public retain/release names.
func	func_02039ce4		drop	Empty command cleanup hook; calling position alone does not establish a meaningful release-stage contract.
func	func_0203a24c		drop	Null-check-only command hook performs no release/free in actual body. Keep distinct from callers that free command records; do not name it destructor.
func	func_02036780		drop	Empty hook in sequence-resource selection; operation purpose is not proved by adjacency.
func	func_020387f0		drop	Three-way entry-type dispatch is proved, but its leaf helpers mostly return pointer advances; no relocation/fixup semantics are assigned without stronger implementation proof.
```

## Unresolved gameplay leads

```tsv
func	func_021104a8		drop	Uploads one of twenty stat tilemap strips selected by unit property 0x10; classify the displayed stat/gauge before giving the strip a gameplay-specific name.
func	func_02111458		drop	Sets the selected unit then requests menu transition 0; trace 020ab9d0 and overlay011 callers to name the whole screen transition rather than a numeric mode.
func	func_0211147c		drop	Requests menu transition 1 only; classify 020ab9e0 screen ownership before naming this wrapper.
func	func_02111664		drop	Dispatches between transitions based on current view mode; trace both branches of 021116a0 and caller screen lifecycles before choosing a navigation name.
func	func_021116a0		drop	Transitions between item/unit and compatibility screens while setting selected unit; destination screen semantics and bool direction need complete mode-table review.
func	func_021116f4		drop	Sets item and requests transition 17; independently classify source/destination lifecycle in 0210148c before naming it.
func	func_02111714		drop	Requests transition 18 and changes selected unit; full source/destination screen contract remains to be reviewed.
func	func_0211196c		drop	Returns resource palette entry or fixed sub-OBJ palette address; exact displayed color role unproved, so avoid naming it accent/foreground from address alone.
func	func_0211218c		drop	Transition-3 wrapper reaches 020aba5c; establish whole screen being closed/opened rather than guessing from neighboring ItemInfo methods.
func	func_021121a0		drop	Transition-4 wrapper reaches 020abad0; classify the destination and paired cleanup path before assigning screen role.
func	func_02112384		drop	Builds equipment-type compatibility icon palettes using unlock checks and UnitData property ranges; concrete entity classification for icon list remains unproved.
func	func_021125e4		drop	Loads and runs specialized compatibility view; classify its entry/icon table and selectors via 02112384 before choosing gameplay-specific screen name.
func	func_02112884		drop	Starts specialized compatibility task; naming depends on completing 02112384/021125e4 owner classification.
func	func_021128b4		drop	Closes specialized compatibility view; pair with 021125e4 after the underlying compatibility entity is established.
func	func_02112928		drop	Switches to compatibility view while setting selected item; complete source-view/transition-mode contract is still unreviewed.
data	data_0211e87c		drop	Contains saved detail selector, text handles and equipment-slot state, with multiple interior aliases; whole configured data-interval ownership has not been fully audited.
data	data_02132c14		drop	Contains assorted screen layout coordinates with several interior labels; full table schema and every aliased range remain unclassified.
```

## Scoped item-information bindings

See `item_locals_01_map.tsv` and `item_locals_01_evidence.md`: 84 bindings (12 parameters, 9 locals, 63 fields), 241 identifier-token edits. All 28 owner checks print MATCH. The source patch has separate independent AST/reference/type/order/layout/macro/provenance review. Final selftests, exact production/durable review and the original-ROM gate are required before landing.
