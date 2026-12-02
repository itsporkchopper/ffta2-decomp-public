# Sound, heap and card naming evidence

Eighth checkpoint: 180 verified symbol names and 153 scoped bindings.
All edits preserve types, layout, declarations, expressions and control flow.
Actual ROM assembly resolves ABI details absent from stale C drafts.

## Sound, file queues and range pools

# Sound extra02 naming evidence

Read-only discovery against the naming worktree after sound60 and sound scoped263 were applied privately. Only build/research artifacts were written. No production source/configuration edits, git operations, compilation or full builds.60 supported rows:39 functions,21 globals. No exact SDK function-name claims are made; every proposed function is a descriptive game-level name.

Exoskeleton SCAN: prior sound evidence establishes SDAT/player ownership and stereo IMA pipeline. Initial assumptions: remaining stream labels denote independent records/scalars, adjacent utility functions are general resource helpers rather than audio merely because of stale unused S typedefs. VERIFY: checked current actual symbols and extents, complete source bodies, paired allocation/lifetime paths, task clients and actual ROM resource/header/path bytes. Confirmed independent stream records. Refuted audio ownership for adjacent general memory/math/packed-resource utilities; those receive domain-appropriate module names. Unsupported decoder pan/side and multi-role stream skip state remain unproposed. Confidence high for accepted rows; no guessed roles accepted.

## Stream state and exact extents

Read current AudioStream_DecodeImaSamples,DecodeStereoImaChunk,ResetImaStates,ReadDecodeChunk,RefillBuffer,ReadHeader,PlayFile,ThreadMain,OnBufferAlarm,ProcessPause,FadeVolumePercent,UpdateVolumeFade. The original decoder reads two statewords: signed predictor scaled256 and step-table index0..88. Scoped P8 view in RefillBuffer stores the same two words asu32; naming these globals changes no signedness/layout.

Four independent8-byte config symbols:02127768 loop snapshot for decoder1;02127770 loop snapshot for decoder0;02127778 decoder1;02127780 decoder0. Bounds are exactly the next symbol addresses, ending02127788. Decoder0 means first call/output parameter of AudioStream_DecodeStereoImaChunk, decoder1 second; it is not an SDK channel index or left/right assertion. First call outputs temporary+0x2c80 and consumes first128-byte compressed block of each stereo pair; second outputs+0x2480 and consumes following block. Loop snapshots are captured at the block containing loop start and restored at loop end, including both statewords.

All proposed stream scalar symbols are complete4-byte objects bounded by the next config symbol:02127788/8c,94,9c,a0,a8,ac,b0,b8,bc,d4,d8,dc,e0,e8,ec.02127798 remains deliberately unresolved; it is not subsumed by any renamed object.021277c0 is the complete16-byte file header ending exactly at the separate pointer symbol021277d0. Its0x10-byte FS_ReadFile establishes ownership. It is not the marker header whose allocated buffer is already named gAudioStreamHeader.

Actual NitroFNT/FAT resource inventory is sound_extra_01_resources.tsv. Sixteen real strm/bgm*.bin files have custom RIFF/IMA-space headers. Example strm/bgm18.bin starts at ROM0x542fc00 and first16 bytes are524946462c922200494d4120d87f0000. The header word+4 equals total file byte size2265644 in this sample; word+8 is checked against0x20414d49 by ReadHeader, and word+0xc divides timer base in PlayFile. No standard-WAV-format claim is made. Remaining payload size is total minus16-byte file header,12-byte marker header and8*markerCount bytes. CompressedChunkSize0x400 is a byte read limit; each stereo chunk produces1024samples per output. DecodedSamplePosition advances by1024 and rewinds to the saved containing-block sample position.

LoopStartSample/LoopEndSample come from marker IDs selected by header firsttwo halfwords and are used directly against decoded sample position. LoopFileOffset is FSFile.filePosition-fileStartOffset, captured with loop decoder snapshots and passed to absolute-file FS_SeekFile offset on rewind. It also serves as zero/unset sentinel. LoopRemainingBytes preserves the compressed-byte budget at that block. CarrySampleCount/CarrySampleOffset describe the unconsumed decoded temporary-buffer region prepended during next refill. The separate skip value02127798 is retained because its deferred loop transition role needs a more specific invariant.

Volume fields retain units0..127 scaled10000. FadeStepCount is total positive duration, FadeStartVolume captures current volume, FadeStepsRemaining decrements once per UpdateVolumeFade call, and AppliedVolume suppresses unchanged stereo volume commands. This does not claim fixed wall-clock/frame duration. AlarmBufferIndex toggles modulo2; worker RefillBufferIndex stores the most recently serviced alarm state after refilling its old half. Pause waits for worker index0. Existing active/pause/drain byte names remain unchanged.

## Common bank requests and event scheduler

Read Sound_LoadCommonBanks,Sound_FinishCommonBankLoads,Sound_RequestCommonBanks candidate020a2a08, query020a2aac, packed handlers0209cfb4/0209f094 and EventScript_UpdateTask. Query returns true for any selected nonnull bank pointer, with no completion guarantee.0209f094 maps its byte flag to exact masks1(menu_common) or2(battle_common), stores mask in task+8, and yields0x28; scheduler case40 polls Sound_FinishCommonBankLoads. Drain handler requests silence/countdown3 and yields0x26; scheduler case38 waits IsDrainComplete then Stop. This is distinct from acknowledged pause0/1/2.0201f3a8 creates the Sound_UpdateTask candidate0201f1d8 at priority0x403; it directly invokes SndPlayer_UpdateSystem.

## File tasks, requests and ownership

Read02048fec,02049018,0204905c,02049090,File_ReadAllocated,02049108,02049120,02049168,020491e4. A FileEntry handle is an integer managed by FileEntry API; a read task is a separate Task object, whose data pointer at+8 addresses its queued request. A read callback receives the request and the running task. Signatures omitted in existing C drafts remain omitted; no types/signatures are changed by this naming pass.

FileLoadQueue header is exactly12 bytes:head pointer+0,array pointer+4,countu16+8,completionu16+a. Caller0206f4f4 supplies stack-owned header12 plus0x140-byte array of eight0x28-byte requests. Enqueue iterates by0x28 and appends request as a linked node. Request fields:path+0x10,read buffer+0x14,size+0x18,task pointer+0x1c,completion callback+0x20,userdata+0x24; first16 bytes are list linkage/key area whose unneeded subfield identities are not invented. Callback task clears+0x1c only after callback returns. Wait traverses these pointers while yielding and never owns/frees header or array. Requests retain path IDs after completion, so no reuse/reset behavior beyond source is asserted.

File_OpenForRead waits for free slot and rejects size0 after closing handle. File_ReadWithAllocator allocates exactly returned size via caller callback, starts read, yields until done, closes and returns allocation. File_ReadAllocated is existing wrapper selecting heap policy. Resource-path consumers include na_bin_dropitem, shadow/splash data, and low scripts already verified by prior resource naming.

## Heap6 and generic range/packed-resource helpers

Read Mem_AllocFromHeap,0201f1bc,0201af68 and020426f0/02042700/02042724/02042798.0201af68 walks free blocks, aligns payload start to32 and returns largest usable extent. Thus GetLargestAllocatableSize is not total-free space. Heap6 wrapper checks that value before allocation; fallback policy is heap6 then Mem_AllocHeap5Tail. AllocHeap6 takes absolute size and passes exact heapID6 to existing backend. No SDK exact-name inference is required.

PackedResource_FindNode reads8-byte records{u16 key,u16 recordIndex,u16 child,u16 child};0xffff is missing child. It follows the comparator's actual child direction, without assigning conventional left/right to misleading draft l/r members. PackedResource_GetEntry computes base+recordIndex*16. Only current consumer SpriteResource_DecodeArchiveEntry is used to establish resource role: selected16-byte record starts decoded-sizeu16,paddingu16,LZ payload. No generalized archive schema beyond these actual operations is claimed.

RangePool_Create allocates0x10+count*0x18 bytes through caller callback. Header0..f stores range start/end,count,active list head. Each0x18-byte record stores next/prev at0/4,unclassified words8/c,start+0x10,size+0x14. Size0 indicates free metadata. AllocFromEnd searches descending gaps and returns an integer offset/address or-1; it does not allocate CPU payload memory. Free unlinks and zeros full metadata record. FindFreeEntry's existing unusual loop guard(count!=0 rather than a normal count bound) is preserved without claiming a bounded scan or fixing it.

SpriteAnim_InitManager creates two distinct0..0x1000 ranges at manager+0x5fac(texture) and+0x5fb0(palette). Read SpriteAnimLayer_Update and SpriteAnim_ReleaseLayer: they call paired wrappers when flags0x100000 select range allocation, pass actual size/address inr1 and retain normal allocator callbacks as alternative path. Some wrapper C declarations omitr1; actual callers and ROM instructions preserve it. Read-only disassembly at sound_extra_02_wrappers_disasm.txt shows every wrapper changesr0 to pool pointer without touchingr1 before calling02049300/0204942c. Names describe texture/palette ranges, without claiming direct VRAM bank ownership or universal units outside these consumers.

## Battle resource callback chain

Read0206f4f4,0206fa3c and callbacks0206f2c4/360/388/3f4/474, plus02057b94/02057bc8/02057c68,02057a5c/02057a78/02057ad8,02057988/02057994/020579a0. Actual callback registration maps each function to the following ROM path literals, decoded again from current ARM9 bytes:

- `gBattleAtProcessPath`: `battle/atprocess.sbn`.
- `gBattleNaUnitAnimTablePath`: `char/NaUnitAnimTable.bin`.
- `gBattleNaSplashPath`: `char/NaSplash.bin`.
- `gBattleNaShadowPath`: `char/NaShadow.bin`.
- `gBattleNaXLShadowPath`: `char/NaXLShadow.bin`.

OnAtProcessLoaded copies loaded program to heap6, allocates/binds ScriptVm and prepares entry,then frees transient input. OnAnimationTableLoaded decodes resource table into context cache and frees input. Splash allocates texture/palette,queues transfers and waits completion,then creates SpriteFrame runtime at actor-manager+0x269c. Shadow and XLShadow share texture-only setup but store distinct runtimes+0x26a4/+0x26a8 and await the same context dependency. FileLoadQueue callback names identify actual loaded resource rather than guessing in-game visual meaning beyond filename.

Battle_CreateContext allocates0xc950 bytes, initializes sprite cache at+0,manager+0x3dec,actor manager+0x9db8,queues resource callbacks,and waits outstanding loads before publishing context pointer at gBattleControl+0. This confirms extent/ownership from allocation and final pointer store; it does not rename the already-owned gBattleControl record or unrelated interior aliases.0206fa3c calls this before running its battle ScriptVm loop.

## Adjacent arithmetic utilities

Rect_Union reads actual paired bounds: consumer020ee69c constructs xmin=x-4,xmax=x+4,ymin=y-4,ymax=y+4;020ee6c8 unions such rectangles then tests containment. Math_LerpVec3Fx8 computes threeinteger components a+((weight*(b-a))>>8);Fx8 refers only to weight denominator256,with caller0205f450 providing time-scaled weight. Math_TransformVec4F32 multiplies fourfloat components by supplied column-major4x4 matrix;0204304c applies cubic-basis and control-point matrices. No SDK matrix-name equivalence asserted. Rand_NextModulo is a game wrapper at0204263c around15-bit LCG output modulo bound; source02013f88 proves random state update and return range. The centered helper's distribution name remains unresolved.

## Per-row source references

### data_02127780 → gAudioStreamImaDecoder0

Whole8-byte predictorFx8/stepIndex record used by first stereo decoder call outputtingworkspace+0x2c80; reset and loop snapshot preserve bothwords.0 denotes call order, not hardware channel or pan.

References: `src/main/AudioStream_RefillBuffer.c:106`, `src/main/AudioStream_RefillBuffer.c:107`, `src/main/AudioStream_RefillBuffer.c:147`, `src/main/AudioStream_RefillBuffer.c:148`, `src/main/AudioStream_ResetImaStates.c:8`, `src/main/AudioStream_ResetImaStates.c:9`, `src/main/AudioStream_ReadDecodeChunk.c:28`.

### data_02127778 → gAudioStreamImaDecoder1

Whole8-byte predictorFx8/stepIndex record used by second stereo decoder call outputtingworkspace+0x2480;1 denotes call order and does not assert left/right.

References: `src/main/AudioStream_RefillBuffer.c:108`, `src/main/AudioStream_RefillBuffer.c:109`, `src/main/AudioStream_RefillBuffer.c:149`, `src/main/AudioStream_RefillBuffer.c:150`, `src/main/AudioStream_ResetImaStates.c:10`, `src/main/AudioStream_ResetImaStates.c:11`, `src/main/AudioStream_ReadDecodeChunk.c:28`.

### data_02127770 → gAudioStreamLoopImaDecoder0

Whole8-byte loop snapshot copied from decoder02127780 at loop-block entry and restored when loop end is reached in AudioStream_RefillBuffer.

References: `src/main/AudioStream_RefillBuffer.c:106`, `src/main/AudioStream_RefillBuffer.c:107`, `src/main/AudioStream_RefillBuffer.c:147`, `src/main/AudioStream_RefillBuffer.c:148`.

### data_02127768 → gAudioStreamLoopImaDecoder1

Whole8-byte loop snapshot copied from decoder02127778 at loop-block entry and restored at loop end; independent config label, not interior word alias.

References: `src/main/AudioStream_RefillBuffer.c:108`, `src/main/AudioStream_RefillBuffer.c:109`, `src/main/AudioStream_RefillBuffer.c:149`, `src/main/AudioStream_RefillBuffer.c:150`.

### data_02127788 → gAudioStreamLoopBlockStartSample

Standalone sample-position word captured with decoder/file snapshots at the block containing loop start and restored into decoded sample cursor at loop end.

References: `src/main/AudioStream_RefillBuffer.c:94`, `src/main/AudioStream_RefillBuffer.c:112`, `src/main/AudioStream_RefillBuffer.c:139`.

### data_0212778c → gAudioStreamDecodedSamplePosition

Standalone sample cursor reset0 on playback/restart; increments1024 after each decoded stereo block and restores saved loop-block start at loop end.

References: `src/main/AudioStream_PlayFile.c:74`, `src/main/AudioStream_RefillBuffer.c:93`, `src/main/AudioStream_RefillBuffer.c:104`, `src/main/AudioStream_RefillBuffer.c:126`, `src/main/AudioStream_RefillBuffer.c:137`, `src/main/AudioStream_RefillBuffer.c:139`, `src/main/AudioStream_RefillBuffer.c:158`, `src/main/AudioStream_RefillBuffer.c:198`, `src/main/AudioStream_RefillBuffer.c:199`.

### data_02127794 → gAudioStreamCarrySampleCount

Standalone count of samples remaining in decoded temporary buffers; refill prepends this carry before decoding more and updates it from1024 minus consumed samples.

References: `src/main/AudioStream_PlayFile.c:72`, `src/main/AudioStream_RefillBuffer.c:115`, `src/main/AudioStream_RefillBuffer.c:116`, `src/main/AudioStream_RefillBuffer.c:119`, `src/main/AudioStream_RefillBuffer.c:169`, `src/main/AudioStream_RefillBuffer.c:171`, `src/main/AudioStream_RefillBuffer.c:190`, `src/main/AudioStream_RefillBuffer.c:203`.

### data_0212779c → gAudioStreamCarrySampleOffset

Standalone sample index into decoded temporary buffers for pending carry; refill reads both buffers from this offset and stores consumed sample index modulo1024.

References: `src/main/AudioStream_PlayFile.c:70`, `src/main/AudioStream_RefillBuffer.c:117`, `src/main/AudioStream_RefillBuffer.c:118`, `src/main/AudioStream_RefillBuffer.c:174`, `src/main/AudioStream_RefillBuffer.c:189`, `src/main/AudioStream_RefillBuffer.c:202`.

### data_021277a0 → gAudioStreamFadeStepCount

Standalone total volume-fade update count set from positive duration; UpdateVolumeFade uses it as interpolation denominator.

References: `src/main/AudioStream_FadeVolumePercent.c:21`, `src/main/AudioStream_UpdateVolumeFade.c:28`.

### data_021277a8 → gAudioStreamFadeStartVolume

Standalone current-volume snapshot at fade start, in SDK volume units scaled10000; interpolation starts from this value.

References: `src/main/AudioStream_FadeVolumePercent.c:22`, `src/main/AudioStream_UpdateVolumeFade.c:27`.

### data_021277ac → gAudioStreamFadeStepsRemaining

Standalone volume-fade countdown set by FadeVolumePercent and decremented by UpdateVolumeFade until target volume is copied.

References: `src/main/AudioStream_PlayFile.c:68`, `src/main/AudioStream_Init.c:31`, `src/main/AudioStream_FadeVolumePercent.c:19`, `src/main/AudioStream_UpdateVolumeFade.c:22`, `src/main/AudioStream_UpdateVolumeFade.c:25`.

### data_021277b0 → gAudioStreamAppliedVolume

Standalone cached volume word; UpdateVolumeFade sends stereo volume command only when it differs from current volume, then caches current value.

References: `src/main/AudioStream_PlayFile.c:69`, `src/main/AudioStream_Init.c:30`, `src/main/AudioStream_UpdateVolumeFade.c:33`, `src/main/AudioStream_UpdateVolumeFade.c:36`.

### data_021277b8 → gAudioStreamLoopRemainingBytes

Standalone snapshot of remaining compressed payload bytes at loop-block entry, restored with decoder states/file seek at loop end.

References: `src/main/AudioStream_RefillBuffer.c:110`, `src/main/AudioStream_RefillBuffer.c:151`.

### data_021277bc → gAudioStreamRemainingBytes

Standalone remaining compressed payload bytes derived from file/header sizes, decremented by actual FS_ReadFile bytes, restored on restart or loop rewind.

References: `src/main/AudioStream_RefillBuffer.c:85`, `src/main/AudioStream_RefillBuffer.c:91`, `src/main/AudioStream_RefillBuffer.c:151`, `src/main/AudioStream_ReadHeader.c:49`, `src/main/AudioStream_ReadDecodeChunk.c:19`, `src/main/AudioStream_ReadDecodeChunk.c:29`.

### data_021277c0 → gAudioStreamFileHeader

Whole16-byte RIFF/IMA file header read by AudioStream_ReadHeader; words are magic,size,IMA tag,rate; next symbol021277d0 is separate allocated marker-header pointer.

References: `src/main/AudioStream_PlayFile.c:24`, `src/main/AudioStream_PlayFile.c:86`, `src/main/AudioStream_RefillBuffer.c:89`, `src/main/AudioStream_ReadHeader.c:43`, `src/main/AudioStream_ReadHeader.c:47`, `src/main/AudioStream_ReadHeader.c:50`.

### data_021277d4 → gAudioStreamCompressedChunkSize

Standalone compressed-block read limit set0x400 when actual file tag is IMA-space; ReadDecodeChunk clamps its read size to this byte count.

References: `src/main/AudioStream_ReadHeader.c:51`, `src/main/AudioStream_ReadDecodeChunk.c:18`.

### data_021277d8 → gAudioStreamLoopEndSample

Standalone loop end boundary derived from selected marker record; refill compares decoded sample cursor and truncates copy at boundary before rewind.

References: `src/main/AudioStream_RefillBuffer.c:137`, `src/main/AudioStream_RefillBuffer.c:138`, `src/main/AudioStream_ReadHeader.c:73`, `src/main/AudioStream_ReadHeader.c:78`.

### data_021277dc → gAudioStreamLoopStartSample

Standalone loop start boundary derived from selected marker; refill captures containing block state and resumes decoding from its low10-bit sample offset.

References: `src/main/AudioStream_RefillBuffer.c:103`, `src/main/AudioStream_RefillBuffer.c:153`, `src/main/AudioStream_ReadHeader.c:72`, `src/main/AudioStream_ReadHeader.c:75`.

### data_021277e0 → gAudioStreamLoopFileOffset

Standalone loop-block relative file offset captured as FSFile.position-FSFile.top; used directly in FS_SeekFile on rewind and also as snapshot-valid sentinel.

References: `src/main/AudioStream_PlayFile.c:73`, `src/main/AudioStream_RefillBuffer.c:102`, `src/main/AudioStream_RefillBuffer.c:111`, `src/main/AudioStream_RefillBuffer.c:152`.

### data_021277e8 → gAudioStreamAlarmBufferIndex

Standalone modulo2 ring-half index toggled by AudioStream_OnBufferAlarm, compared against worker-serviced index to request refill.

References: `src/main/AudioStream_PlayFile.c:85`, `src/main/AudioStream_OnBufferAlarm.c:7`, `src/main/AudioStream_ThreadMain.c:17`, `src/main/AudioStream_ThreadMain.c:19`.

### data_021277ec → gAudioStreamRefillBufferIndex

Standalone worker-serviced ring-half index: worker refills previous value when alarm changes then copies alarm index; ProcessPause waits for value0.

References: `src/main/AudioStream_PlayFile.c:84`, `src/main/AudioStream_ProcessPause.c:16`, `src/main/AudioStream_ThreadMain.c:16`, `src/main/AudioStream_ThreadMain.c:19`.

### func_0201f1d8 → Sound_UpdateTask

Task_Create installs this callback at priority0x403; callback delegates to SndPlayer_UpdateSystem, updating game fades and SDK command processing.

References: `src/main/func_0201f1d8.c:5`, `src/main/func_0201f3a8.c:39`.

### func_020a2a08 → Sound_RequestCommonBanks

Public wrapper delegates bank mask to Sound_LoadCommonBanks; scene/task and packed-event consumers request shared menu/battle banks through it.

References: `src/ov015/StaffRoll_StateStep.c:65`, `src/ov008/func_ov008_02134fe0.c:160`, `src/ov011/func_ov011_02143350.c:106`, `src/main/func_020a2a08.c:3`, `src/main/EventScript_OpUnloadMidi.c:12`, `src/main/func_02088b58.c:110`, `src/main/func_0208891c.c:14`, `src/main/func_020ec878.c:31`, `src/main/func_020e40bc.c:297`, `src/main/func_0209f094.c:9`, `src/main/func_020f8cc4.c:7`, `src/ov004/func_ov004_02136d70.c:102`, `src/ov002/Setup_SequenceStep.c:94`.

### func_020a2aac → Sound_HasCommonBank

Scans four common-bank pointers and returns1 if any selected mask bit has a nonnull player; does not imply archive read completion.

References: `src/ov008/func_ov008_02134fe0.c:158`, `src/main/func_020a2aac.c:3`, `src/main/func_020e55f8.c:255`, `src/main/func_020ec878.c:15`, `src/main/func_020e40bc.c:269`, `src/main/func_020e40bc.c:286`, `src/main/func_0209f094.c:8`, `src/main/func_020e4b98.c:58`.

### func_0209cfb4 → EventScript_OpDrainStream

Packed command returnscontinue if stream inactive; otherwise requests two silent refills and returns0x26, whose scheduler handler waits drain completion then stops/closes stream.

References: `src/main/func_0209cfb4.c:4`.

### func_0209f094 → EventScript_OpLoadCommonSoundBank

Packed byte selects mask1 menu_common or2 battle_common; skips existing bank, requests load, stores mask in task wait value and yields0x28 until Sound_FinishCommonBankLoads.

References: `src/main/func_0209f094.c:5`.

### func_0201f1bc → Mem_GetLargestAllocatableSize

Resolves heap-ID entry and traverses free block list via0201af68 with alignment32, returning largest aligned allocatable payload; no total-free-byte claim.

References: `src/main/func_02036f48.c:78`, `src/main/func_02042744.c:30`, `src/main/func_020426f0.c:28`, `src/main/func_0201f1bc.c:9`.

### func_020426f0 → Mem_GetHeap6LargestAllocatableSize

Returns largest32-byte-aligned allocatable block size for exact heapID6 through0201f1bc; used before conditional heap6 allocation.

References: `src/main/func_02042700.c:29`, `src/main/func_020426f0.c:26`, `src/main/func_02057e00.c:6`.

### func_02042700 → Mem_TryAllocHeap6

Checks largest aligned heap6 block against requested byte size and returns0 if insufficient; otherwise calls heap6 allocation02042798.

References: `src/main/func_02042700.c:27`, `src/main/func_02042724.c:29`, `src/main/func_0206f4f4.c:41`.

### func_02042724 → Mem_AllocHeap6OrHeap5Tail

Tries heap6 through02042700, then falls back to Mem_AllocHeap5Tail when result0; resource readers/VM creation use this allocator policy.

References: `src/main/func_0205c6bc.c:38`, `src/main/File_ReadAllocated.c:7`, `src/main/func_02092664.c:7`, `src/main/func_020c2aac.c:140`, `src/main/func_0206b7fc.c:13`, `src/main/ScriptVm_Create.c:10`, `src/main/func_02042724.c:27`, `src/main/func_02047dd8.c:47`, `src/main/func_020ecbb0.c:49`.

### func_02042798 → Mem_AllocHeap6

Takes absolute requested size and calls Mem_AllocFromHeap(6,size,4,0); same game heap backend as existing heap5 helpers.

References: `src/main/func_0205ee10.c:36`, `src/main/func_020597e8.c:58`, `src/main/func_020597e8.c:70`, `src/main/func_02042700.c:32`, `src/main/func_02042798.c:26`, `src/main/func_0209183c.c:8`, `src/main/func_020a0e74.c:57`, `src/main/func_020a0e74.c:66`, `src/main/func_0206f2c4.c:18`, `src/main/func_0206f2c4.c:23`, `src/main/func_0206f4f4.c:32`, `src/main/func_020579a0.c:9`, `src/main/func_02057ad8.c:9`, `src/main/func_02057c68.c:10`.

### func_02042800 → PackedResource_FindNode

Traverses8-byte key/index/child records from supplied base using key comparisons and0xffff absent-child sentinel; SpriteResource_DecodeArchiveEntry uses returned node.

References: `src/main/func_02042800.c:31`, `src/main/SpriteResource_DecodeArchiveEntry.c:10`.

### func_0204284c → PackedResource_GetEntry

Uses node halfword+2 as16-byte record index relative to supplied packed-resource base; SpriteResource_DecodeArchiveEntry consumes selected record decoded-size and LZ payload.

References: `src/main/SpriteResource_DecodeArchiveEntry.c:12`, `src/main/func_0204284c.c:27`.

### func_02048fec → FileEntry_WaitForFreeSlot

Waits until FileEntry_HasFreeSlot>0, calling supplied task yield callback+0xc with1 each iteration; file-open helper invokes this before allocating a read handle.

References: `src/main/func_02048fec.c:4`, `src/main/func_02049018.c:9`.

### func_02049018 → File_OpenForRead

Waits for free FileEntry slot, opens supplied path, writes whole-file size to output, closes/rejects empty files and returns valid FileEntry handle.

References: `src/main/func_020ee3ac.c:40`, `src/main/func_0206f140.c:16`, `src/main/func_02049018.c:6`, `src/main/func_02049090.c:9`, `src/main/func_020ebdbc.c:16`.

### func_0204905c → File_WaitForRead

Polls FileEntry_IsDone for supplied handle and invokes task yield callback with1 until read completes; read-and-allocate helper calls it before closing.

References: `src/main/func_0204905c.c:4`, `src/main/func_02049090.c:13`.

### func_02049090 → File_ReadWithAllocator

Opens whole file and gets size, allocates through supplied size callback, starts read, yields until done, closes entry and returns allocated buffer; File_ReadAllocated supplies heap policy.

References: `src/main/File_ReadAllocated.c:7`, `src/main/func_02103064.c:30`, `src/main/func_02049090.c:6`.

### func_02049108 → FileLoadQueue_Init

Initializes12-byte queue header:head0,caller-owned0x28-byte request array pointer,countu16,completion flag0; battle context loader provides eight requests.

References: `src/main/func_0206f4f4.c:27`, `src/main/func_02049108.c:3`.

### func_02049120 → FileLoadQueue_ReadTask

Task reads queued path with File_ReadAllocated, stores buffer/size into request, invokes optional completion callback with request/task, then clears request task pointer.

References: `src/main/func_02049168.c:20`, `src/main/func_02049120.c:6`.

### func_02049168 → FileLoadQueue_Enqueue

Finds request with path0 in caller-owned array,stores path/callback/userdata,creates read task with stack/priority,binds task+8 to request and appends request to queue list.

References: `src/main/func_02049168.c:8`, `src/main/func_0206f4f4.c:37`, `src/main/func_0206f4f4.c:38`, `src/main/func_0206f4f4.c:39`, `src/main/func_0206f4f4.c:40`, `src/main/func_0206f4f4.c:50`.

### func_020491e4 → FileLoadQueue_Wait

Yields through caller task until all linked request task pointers are0; manages completion flag and does not free caller-owned queue/request storage.

References: `src/main/func_0206f4f4.c:54`, `src/main/func_020491e4.c:5`.

### func_0204926c → RangePool_FindFreeEntry

Scans0x18-byte inline metadata records after0x10-byte pool header for record sizeword0; returns record pointer for range allocation. Existing loop condition retained as-is.

References: `src/main/func_02049300.c:13`, `src/main/func_0204926c.c:4`.

### func_020492ac → RangePool_Create

Allocates/zeros0x10+count*0x18 bytes through caller allocator and stores range start,end,record count; SpriteAnim_InitManager uses separate0..0x1000 texture/palette ranges.

References: `src/main/SpriteAnim_InitManager.c:18`, `src/main/SpriteAnim_InitManager.c:19`, `src/main/func_020492ac.c:4`.

### func_02049300 → RangePool_AllocFromEnd

Uses free metadata record and descending allocated-list gaps to reserve requested integer range from high end; returns start address/offset or-1, not CPU memory.

References: `src/main/RangePool_AllocFromEnd.c:5`, `src/main/SpriteAnim_AllocPaletteRange.c:6`, `src/main/SpriteAnim_AllocTextureRange.c:6`.

### func_02049404 → RangePool_FindAllocation

Walks active range records and returns node whose stored start equals requested address/offset; paired with range free.

References: `src/main/func_02049404.c:4`, `src/main/func_0204942c.c:9`.

### func_0204942c → RangePool_Free

Finds allocation by range start,removes its metadata node from list and zeros the complete0x18-byte record to make it available; no memory-byte free implied.

References: `src/main/SpriteAnim_FreeTextureRange.c:6`, `src/main/RangePool_Free.c:7`, `src/main/SpriteAnim_FreePaletteRange.c:6`.

### func_0203d9bc → SpriteAnim_AllocTextureRange

Uses manager+0x5fac range pool identified by SpriteAnim_InitManager; layer update calls with texture byte count and stores result as texture address/offset.

References: `src/main/SpriteAnimLayer_Update.c:144`, `src/main/SpriteAnim_AllocTextureRange.c:3`.

### func_0203d9dc → SpriteAnim_FreeTextureRange

Uses same manager+0x5fac range pool; SpriteAnimLayer_Update/ReleaseLayer pass layer texture address to paired range free. Implicit second argument preserved in ROM.

References: `src/main/SpriteAnim_FreeTextureRange.c:3`, `src/main/SpriteAnimLayer_Update.c:138`, `src/main/SpriteAnim_ReleaseLayer.c:111`.

### func_0203d9f8 → SpriteAnim_AllocPaletteRange

Uses manager+0x5fb0 palette range pool; layer update allocates palette byte count and stores returned address/offset in palette allocation field.

References: `src/main/SpriteAnim_AllocPaletteRange.c:3`, `src/main/SpriteAnimLayer_Update.c:193`.

### func_0203da18 → SpriteAnim_FreePaletteRange

Uses manager+0x5fb0 palette range pool; layer update/release pass stored palette allocation to paired range free; preserves original omitted C argument.

References: `src/main/SpriteAnimLayer_Update.c:187`, `src/main/SpriteAnim_FreePaletteRange.c:3`, `src/main/SpriteAnim_ReleaseLayer.c:120`.

### func_0206f2c4 → Battle_OnAtProcessLoaded

Callback registered specifically with verified battle/atprocess.sbn path; copies loaded program into heap6 buffer,allocates/binds ScriptVm and prepares entry call,then releases file buffer.

References: `src/main/func_0206f2c4.c:14`, `src/main/func_0206f4f4.c:37`.

### func_0206f360 → Battle_OnAnimationTableLoaded

Callback queued with char/NaUnitAnimTable.bin; decodes loaded table into battle resource cache via SpriteResource_DecodeAnimationTable then frees read buffer.

References: `src/main/func_0206f360.c:5`, `src/main/func_0206f4f4.c:38`.

### func_0206f388 → Battle_OnSplashLoaded

Callback queued with verified char/NaSplash.bin; parses/uploads its sprite resources,binds them to battle actor manager then frees read buffer.

References: `src/main/func_0206f4f4.c:39`, `src/main/func_0206f388.c:7`.

### func_0206f3f4 → Battle_OnShadowLoaded

Callback queued with verified char/NaShadow.bin; parses/uploads resources,waits dependent context pointer,binds to actor manager then frees input buffer.

References: `src/main/func_0206f4f4.c:40`, `src/main/func_0206f3f4.c:8`.

### func_0206f474 → Battle_OnXLShadowLoaded

Callback queued only with verified char/NaXLShadow.bin; parses/uploads and binds corresponding actor-manager resource after dependency wait,then frees input.

References: `src/main/func_0206f474.c:8`, `src/main/func_0206f4f4.c:50`.

### func_0206f4f4 → Battle_CreateContext

Allocates/zeros0xc950-byte battle context,initializes sprite cache/manager and queued atprocess/animation/splash/shadow resources,waits queue and prerequisites,then publishes pointer in gBattleControl.

References: `src/main/func_0206fa3c.c:32`, `src/main/func_0206f4f4.c:20`.

### func_0204269c → Rect_Union

Outputs minimum of both x/y lower bounds and maximum upper bounds;020ee6c8 builds8x8 rectangles around points and unions them before containment checks.

References: `src/main/func_020ee6c8.c:22`, `src/main/func_020ecf58.c:154`, `src/main/func_0204269c.c:24`.

### func_02042e4c → Math_LerpVec3Fx8

Computes each of three integer components as a+((weight*(b-a))>>8);effect animation caller supplies timed interpolation weight. Fx8 describes weight denominator256.

References: `src/main/func_02042e4c.c:24`, `src/main/func_0205f450.c:107`, `src/main/func_0205f450.c:330`.

### func_02042e9c → Math_TransformVec4F32

Multiplies four-component float vector by supplied column-major4x4 float matrix;0204304c uses it for cubic basis weights and control-point interpolation.

References: `src/main/func_0204304c.c:84`, `src/main/func_0204304c.c:85`, `src/main/func_02042e9c.c:24`.

### func_0204263c → Rand_NextModulo

Returns next15-bit LCG-derived random value from02013f88 modulo supplied bound; centered-random game helper02042658 calls it four times.

References: `src/main/func_0204263c.c:26`, `src/main/func_02042658.c:28`, `src/main/func_02042658.c:29`, `src/main/func_02042658.c:30`, `src/main/func_02042658.c:31`.

## Validation and completion

All60 symbols exist. Zero overlaps against42 completed/queued out/verified TSV files plus tools/renames.txt (5668 exclusion records). Audit includes all statuses,not just accepted rows. All current source filenames and every queued mapping were projected in memory; new source and object paths have zero casefold collisions. No proposed name equals an existing symbol under casefold. Exact checks are in sound_extra_02_validation.json.

All accepted roles confirmed; no unresolved guess accepted. Explicit follow-ups and retained aliases are in sound_extra_02_unresolved.tsv. No source/configuration mutation or build was performed.

## SDK OS, MI and CARD functions

# SDK expansion pass 05 evidence

60 new function names: 60 keep, 0 fix, 0 drop. No globals or scoped identifiers are changed by this proposal. All source reads use the private naming tree `/Users/jocole/misc-repos/ffta2-decomp-naming`; artifacts are under the shared main-checkout build directory. This is investigation only: no production edits, Git mutations, compiles, or full build.

## Primary evidence and method

Compared the actual matched C or registered assembly, real callers/registration sites, and primary NitroSDK implementation bodies. The primary source files and headers are preserved in `sdk_extra_05_reference/`; `manifest.json` records every original URL and SHA256. Exact SDK/static labels are proposed only after this comparison. Current C declarations are sometimes simplified; the ABI notes below distinguish those declarations from the actual machine-level contract. No type or declaration edits are part of this output.

## Per-function proof

Each row points at the primary definition and a local caller/installation site; the matched source file has the original symbol basename under `src/main/` unless explicitly noted. A source read establishes the behavior; caller evidence establishes context and argument order.

| Old symbol | Proposed name | Primary definition | Actual caller / installation | Body evidence |
|---|---|---|---|---|
| `func_020064d0` | `OS_IrqDummy` | [os_irqTable.c:95](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqTable.c#L95) | `config/usa/arm9/dtcm/relocs.txt:1` and other dummy IRQ slots | Empty IRQ function occupies the primary SDK dummy slots in the real IRQ table. |
| `func_02007740` | `OS_IsRunOnEmulator` | [os_emulator.c:14](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_emulator.c#L14) | `src/main/SndCommand_IsAvailable.c:8` | Zero-argument constant false matches SDK_FINALROM emulator detection and the sound command probe caller. |
| `func_02007bd4` | `OSi_WaitVCount0` | [os_init.c:12](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_init.c#L12) | `src/main/OS_Init.c:37` | ARM body saves IME, polls VCOUNT until zero and restores IME exactly as the SDK initializer helper. |
| `func_02008314` | `OS_InitException` | [os_exception.c:51](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_exception.c#L51) | `src/main/OS_Init.c:28` | Validates debugger exception vector, installs fallback exception entry and clears the user handler. |
| `func_02008384` | `OSi_ExceptionHandler` | [os_exception.c:154](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_exception.c#L154) | `src/main/func_02008314.c:15`; `src/main/func_02008314.c:16` | Exact primary ARM exception entry chains debugger handler and dispatches abort/undefined contexts. |
| `func_02008408` | `OSi_GetAndDisplayContext` | [os_exception.c:206](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_exception.c#L206) | `src/main/func_02008384.s:30`; `src/main/func_02008384.s:35` | Exact no-argument ARM wrapper preserves r0/lr and calls context capture then display. |
| `func_0200841c` | `OSi_SetExContext` | [os_exception.c:215](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_exception.c#L215) | `src/main/func_02008408.s:10` | Exact ARM exception capture stores saved registers, CPU mode, banked SP/LR and SPSR into SDK context. |
| `func_020084ac` | `OSi_DisplayExContext` | [os_exception.c:265](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_exception.c#L265) | `src/main/func_02008408.s:11` | Final-ROM exception display switches processor mode and MPU state around the user context callback. |
| `func_02008528` | `OSi_SetTimerReserved` | [os_timer.c:23](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_timer.c#L23) | `src/main/func_02008544.c:10`; `src/main/OS_InitAlarm.c:8` | One timer index sets its bit in the reservation bitmap used by alarm and tick initialization. |
| `func_02008544` | `OS_InitTick` | [os_tick.c:16](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_tick.c#L16) | `src/main/func_0201d8b4.c:32` | Idempotently reserves timer0, clears tick state and starts prescaler64 IRQ counting with the SDK callback. |
| `func_020085bc` | `OS_IsTickAvailable` | [os_tick.c:37](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_tick.c#L37) | `src/main/func_02113e64.c:7`; `src/main/func_02113ea0.c:11` | Zero-argument getter returns the tick initialization flag set by OS_InitTick. |
| `func_020085cc` | `OSi_CountUpTick` | [os_tick.c:42](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_tick.c#L42) | `src/main/func_02008544.c:16` | Timer0 callback increments the 64-bit overflow count, handles deferred reset and rearms itself. |
| `func_020089e0` | `OSi_ArrangeTimer` | [os_alarm.c:248](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alarm.c#L248) | `src/main/OSi_AlarmHandler.s:9` | Timer1 dispatcher removes the due alarm, invokes its argument callback and reinserts periodic alarms. |
| `func_02008ad0` | `OS_InitVAlarm` | [os_valarm.c:39](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_valarm.c#L39) | `src/main/OS_Init.c:30`; `src/main/func_0201d8b4.c:34` | Idempotently initializes VCOUNT alarm queue and counters and disables the VCOUNT IRQ. |
| `func_02008bc4` | `OS_InitReset` | [os_reset.c:34](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_reset.c#L34) | `src/main/OS_Init.c:33` | Initializes the OS-tag PXI reset receiver after waiting for the ARM7 callback. |
| `func_02008c18` | `OSi_CommonCallback` | [os_reset.c:55](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_reset.c#L55) | `src/main/func_02008bc4.c:12` | OS-tag PXI callback decodes reset command16, sets reset-occurred flag or terminates on unknown commands. |
| `func_02008c4c` | `OSi_SendToPxi` | [os_reset.c:89](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_reset.c#L89) | `src/main/func_02008c78.c:23`; `src/main/func_02008c78.s:45` | One reset command is shifted eight bits and retried through OS-tag PXI until successful. |
| `func_02008c78` | `OS_ResetSystem` | [os_reset.c:101](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_reset.c#L101) | `src/main/func_0201edbc.c:40` | Primary ARM9 reset sequence locks ROM, stops DMA, writes reset parameter and changes stack before reset. |
| `func_02008d50` | `OS_GetOwnerInfo` | [os_ownerInfo.c:14](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_ownerInfo.c#L14) | `src/main/func_0210d28c.c:10` | Copies NVRAM language, favorite color, birthday and bounded nickname/comment with output terminators. |
| `func_02008dd4` | `OsCountZeroBits` | [os_vramExclusive.c:9](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_vramExclusive.c#L9) | `src/main/OSi_UnlockVram.c:14` | Exact SDK VRAM bitmap helper consists of CLZ r0,r0 and BX lr and is used by VRAM unlock. |
| `func_02008ddc` | `OSi_InitVramExclusive` | [os_vramExclusive.c:17](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_vramExclusive.c#L17) | `src/main/OS_Init.c:31` | Clears the VRAM lock bitmap and all nine per-bank lock IDs as in primary SDK. |
| `func_02008eb4` | `MI_SetWramBank` | [mi_wram.c:15](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/mi/src/mi_wram.c#L15) | `src/main/func_02009a4c.c:5` | One bank mode byte is written to WRAMCNT at 0x04000247; MI initializer passes ARM7-all mode3. |
| `func_0200f2c8` | `CARDi_SetTask` | [card_common.c:15](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L15) | `src/main/func_020102e4.c:44`; `src/main/func_0200faf0.c:30` | Sets the task function and current worker thread, marks task pending and wakes that thread at configured priority. |
| `func_0200f304` | `CARDi_LockResource` | [card_common.c:28](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L28) | `src/main/func_0200f610.c:4`; `src/main/func_0200f5d8.c:5` | Two-argument owner/target lock waits on the CARD lock queue, checks recursive target reuse and increments references. |
| `func_0200f388` | `CARDi_UnlockResource` | [card_common.c:49](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L49) | `src/main/func_0200f620.c:9`; `src/main/func_0200f5f4.c:6` | Two-argument owner/target unlock checks ownership and releases the waiter queue on the final reference. |
| `func_0200f414` | `CARDi_InitCommon` | [card_common.c:70](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L70) | `src/main/func_020103dc.c:19` | Initializes shared CARD command state, copies ROM header, creates the CARD worker and installs FS-tag PXI callback. |
| `func_0200f524` | `CARD_IsEnabled` | [card_common.c:119](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L119) | `src/main/func_0200f534.c:5` | Zero-argument getter returns the CARD enable flag set by CARD_Enable and common initialization. |
| `func_0200f534` | `CARD_CheckEnabled` | [card_common.c:124](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L124) | `src/main/func_020102e4.c:20`; `src/main/func_0200fc14.c:26` | Zero-argument guard terminates when CARD_IsEnabled returns false, matching final-ROM permission check. |
| `func_0200f54c` | `CARD_Enable` | [card_common.c:131](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L131) | `src/main/func_0200f414.c:42` | One Boolean argument sets the same CARD enable flag read by CARD_IsEnabled. |
| `func_0200f55c` | `CARDi_WaitAsync` | [card_common.c:136](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L136) | `src/main/func_0200fd4c.c:4`; `src/main/func_02010440.c:4` | Waits until the CARD busy flag clears then returns whether command result is success. |
| `func_0200f5a8` | `CARDi_TryWaitAsync` | [card_common.c:152](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L152) | `src/main/func_0200fd58.c:4` | Zero-argument nonblocking test returns whether the CARD busy flag is clear. |
| `func_0200f5c4` | `CARD_GetResultCode` | [card_common.c:166](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L166) | `src/main/func_0210d16c.c:27`; `src/main/func_0210cf9c.c:22` | Returns the current CARD command result from the shared command record. |
| `func_0200f5d8` | `CARD_LockRom` | [card_common.c:198](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L198) | `src/main/func_02008c78.c:15`; `src/main/func_0200c65c.c:11` | One lock ID acquires CARD target ROM then hardware card lock in primary SDK order. |
| `func_0200f5f4` | `CARD_UnlockRom` | [card_common.c:214](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L214) | `src/main/func_0200c65c.c:14` | One incoming lock ID is passed unchanged in r0 to OS_UnlockCard then releases CARD target ROM. |
| `func_0200f610` | `CARD_LockBackup` | [card_common.c:232](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L232) | `src/main/func_0210d16c.c:20`; `src/main/func_0210cf9c.c:20` | One lock ID acquires CARD backup target without ARM9 hardware card locking. |
| `func_0200f620` | `CARD_UnlockBackup` | [card_common.c:242](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_common.c#L242) | `src/main/func_0210d16c.c:28`; `src/main/func_0210cf9c.c:23` | Waits for any outstanding backup transfer before releasing the backup target lock ID. |
| `func_0200f648` | `CARDi_IdentifyBackupCore` | [card_spi.c:212](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_spi.c#L212) | `src/main/func_0200fc14.c:35` | One encoded backup type selects EEPROM/flash/FRAM geometry, timings and capabilities, rejecting unsupported types. |
| `func_0200fbd8` | `CARD_GetCurrentBackupType` | [card_backup.c:211](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_backup.c#L211) | `src/main/func_0210cf9c.c:13`; `src/main/func_0210cf9c.c:26` | Returns the command type word written by CARDi_IdentifyBackupCore. |
| `func_0200fbec` | `CARD_GetBackupTotalSize` | [card_backup.c:217](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_backup.c#L217) | `src/ov009/func_ov009_02133684.c:134`; `src/main/func_0210cf9c.c:27` | Returns backup total_size from the beginning of the command specification record. |
| `func_0200fc00` | `CARD_GetBackupSectorSize` | [card_backup.c:223](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_backup.c#L223) | `src/main/func_0200f918.c:34` | Returns backup sect_size used to size sector erase requests. |
| `func_0200fc14` | `CARD_IdentifyBackup` | [card_backup.c:235](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_backup.c#L235) | `src/main/func_0210cf9c.c:21` | One backup type initializes its specification, requests identification and probes the first backup byte synchronously. |
| `func_0200fd4c` | `CARD_WaitBackupAsync` | [card_backup.c:264](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_backup.c#L264) | `src/main/func_0200f620.c:7` | Zero-argument backup wrapper directly returns CARDi_WaitAsync result. |
| `func_0200fd58` | `CARD_TryWaitBackupAsync` | [card_backup.c:269](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_backup.c#L269) | `src/main/func_0200f620.c:6`; `src/main/func_0210d16c.c:23` | Zero-argument backup wrapper directly returns CARDi_TryWaitAsync result. |
| `func_0200fd64` | `CARDi_ReadFromCache` | [card_rom.c:26](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L26) | `src/main/func_0201024c.c:19`; `src/main/func_02010100.c:39` | One ROM state pointer copies matching cached page bytes and advances CARD source/destination/remaining length. |
| `func_02010100` | `CARDi_ReadCard` | [card_rom.c:149](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L149) | `src/main/func_0201044c.c:4` | One ROM state pointer issues page-read commands, reads card data and uses page cache for partial or unaligned reads. |
| `func_020101f0` | `CARDi_ReadRomIDCore` | [card_rom.c:197](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L197) | `src/main/func_0200fea4.c:29`; `src/main/func_0201024c.c:23` | Zero-argument helper issues B8 card-ID command and returns ready data after masking latency1 bits. |
| `func_0201024c` | `CARDi_ReadRomSyncCore` | [card_rom.c:244](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L244) | `src/main/func_020102e4.c:44`; `src/main/func_020102e4.c:48` | Synchronous task consumes cached ROM data, calls ROM accessor if needed and completes CARD task/callback. |
| `func_020102e4` | `CARDi_ReadRom` | [card_rom.c:255](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L255) | `src/main/FSi_ReadRomCallback.c:9` | Seven-argument ROM API stores DMA/source/destination/length/callback/argument/async flag and selects DMA or worker path. |
| `func_020103dc` | `CARD_Init` | [card_rom.c:288](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L288) | `src/main/OS_Init.c:35`; `src/main/FSi_InitRom.c:39` | Idempotently initializes CARD transfer state and ROM base, common worker, ROM accessor and pullout reception. |
| `func_02010440` | `CARD_WaitRomAsync` | [card_rom.c:312](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L312) | `src/main/func_020102e4.c:40` | Zero-argument void ROM wrapper calls CARDi_WaitAsync and discards its result. |
| `func_0201044c` | `CARDi_GetRomAccessor` | [card_rom.c:322](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L322) | `src/main/func_020103dc.c:20` | Zero-argument getter returns the CARDi_ReadCard function pointer installed in ROM state. |
| `func_02010458` | `CARDi_OnFifoRecv` | [card_request.c:8](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_request.c#L8) | `src/main/func_0200f414.c:40` | Three-argument FS-tag callback clears CARD request-pending state and wakes the current requester on acknowledgment. |
| `func_0201048c` | `CARDi_TaskThread` | [card_request.c:20](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_request.c#L20) | `src/main/func_0200f414.c:38` | Worker entry ignores its startup argument, sleeps until CARD task-pending and invokes task function with CARD common state. |
| `func_020104dc` | `CARDi_Request` | [card_request.c:36](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_request.c#L36) | `src/main/func_0200fc14.c:37`; `src/main/func_0200fc14.c:41` | Three-argument CARD state/request/retry routine initializes ARM7 command channel, sends requests and retries timeouts. |
| `func_02010630` | `CARD_InitPulledOutCallback` | [card_pullOut.c:12](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_pullOut.c#L12) | `src/main/func_020103dc.c:21` | Initializes CARD-tag PXI receive callback and clears the user pullout callback. |
| `func_0201065c` | `CARDi_PulledOutCallback` | [card_pullOut.c:20](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_pullOut.c#L20) | `src/main/func_02010630.c:8`; `src/main/func_0201074c.c:18` | CARD-tag callback handles pulled-out command17 once and invokes user decision callback before termination. |
| `func_020106b0` | `CARD_IsPulledOut` | [card_pullOut.c:53](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_pullOut.c#L53) | `src/main/FSi_OnRomReadDone.c:9` | Zero-argument getter returns the pulled-out flag set by the CARD pullout callback. |
| `func_020106c0` | `CARD_TerminateForPulledOut` | [card_pullOut.c:58](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_pullOut.c#L58) | `src/main/func_0201065c.c:17` | Stops all DMA, attempts power-off when folded, otherwise sends CARD terminate command and terminates. |
| `func_0201074c` | `CARDi_CheckPulledOutCore` | [card_pullOut.c:86](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_pullOut.c#L86) | `src/main/func_0200fea4.c:30`; `src/main/func_0201024c.c:24` | One freshly read card ID is compared with boot ID and mismatch synthesizes pulled-out notification under IRQ lock. |
| `func_020107ac` | `CARDi_SendtoPxi` | [card_pullOut.c:103](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_pullOut.c#L103) | `src/main/func_020106c0.c:25` | Two arguments send CARD-tag data and retry with the supplied wait-loop count. |

## ABI and assembly checks

- `OS_IrqDummy(void)`: the empty body alone would be insufficient. The real DTCM relocation table installs 0x020064d0 at VBlank/HBlank/VCOUNT, reserved, and other default slots, with the named timer/DMA trampolines in their exact SDK slots. This establishes the default IRQ handler identity. Its caller is the indirect IRQ table dispatcher, not a source-level direct call.
- `OS_IsRunOnEmulator(void)`: primary `os_emulator.c` has an explicit `SDK_FINALROM` constant-false branch. The local no-argument routine returns zero; `SndCommand_IsAvailable` only enters emulator I/O probing when it returns nonzero. This confirms the build specialization and excludes naming an arbitrary zero-return stub from its body alone.
- Registered assembly is authoritative for `func_02007bd4`, `func_02008384`, `func_02008408`, `func_0200841c`, `func_020084ac`, `func_02008c78`, and `func_02008dd4`. Exception entry/capture/display instructions match primary ARM9 sequences, including conditional-instruction workaround branches, stack record offsets, saved processor state, and callback mode/MPU transitions.
- `OS_ResetSystem(u32 parameter)`: the registered `.s` and raw ROM at 0x02008cf0–0x02008d00 load IRQ stack end and stack size, subtract them, change SP, and call `OSi_DoResetSystem`. The stale C draft omits this inline-assembly stack switch. The assembly matches the primary ARM9 implementation, and game caller `func_0201edbc` passes the reset parameter read from 0x027ffc20 plus one. The proposal renames both representations; it does not modify either implementation.
- `OSi_CommonCallback(PXIFifoTag,u32,BOOL)` and `CARDi_PulledOutCallback(PXIFifoTag,u32,BOOL)` each have only two parameters in the matching C draft. The real PXI dispatcher `PXIi_HandlerRecvFifoNotEmpty.c:30` supplies tag/data/error in r0/r1/r2. The primary bodies ignore tag/error as appropriate, and the local bodies consume only the data register. Missing unused trailing C parameters do not change the callback contract. `CARDi_OnFifoRecv` consumes tag and error and has all three parameters in the draft.
- `OSi_CountUpTick(void)` is declared to return `u32` in its draft, but the primary callback is void. The original ROM at 0x02008610–0x02008620 tail-branches to `OSi_EnterTimerCallback(0,self,0)` after incrementing the 64-bit counter and optional reset. Its installation is a no-argument IRQ callback; no semantic return value is used. No return-type change is proposed.
- `OS_IsTickAvailable(void)` returns SDK `BOOL`; the draft returns the stored `u16` flag. Initialization writes only 0/1, so the full register result agrees. `OSi_SetTimerReserved(int)` uses one word-sized timer index, with independent initializers passing 0 and 1.
- `OSi_SendToPxi(u16)`, `CARD_LockRom(u16)`, `CARD_UnlockRom(u16)`, `CARD_LockBackup(u16)`, and `CARD_UnlockBackup(u16)` appear with word-sized parameters in local drafts. Their proven call sites pass narrow command/lock values in a single ARM argument register; the reset caller explicitly zero-extends the lock ID. Naming does not narrow these declarations.
- `CARD_UnlockRom`: local draft declares `OS_UnlockCard(void)`, which hides a pass-through argument. The raw ROM at 0x0200f5f4 saves incoming r0 in r4 without changing r0 before the call at 0x0200f5fc. It then restores r0 from r4 and calls resource unlock with target1 in r1. This establishes the primary lock-ID argument order despite the draft prototype.
- `MI_SetWramBank(MIWram)` consumes a single enum word; the draft parameter is `u8` and the hardware store consumes its low byte. The real MI initializer passes mode3; the primary implementation writes the same WRAMCNT byte at 0x04000247.
- `CARDi_ReadRomSyncCore(CARDiCommon *)` and `CARDi_TaskThread(void *)` ignore their primary parameters. Their local drafts use `(void)`. The ROM/API caller supplies CARD common state to the synchronous task; `OS_CreateThread` installs the worker with a null initial argument. Bodies overwrite/ignore incoming r0 exactly as the primary routines do.
- `CARD_IsPulledOut(void)` is called with an extra archive argument by the simplified `FSi_OnRomReadDone` draft. The actual getter loads the pullout flag into r0 without reading incoming r0. Primary API and actual machine body are zero-argument; the caller uses the returned flag to select archive result5 versus result0.
- `CARDi_ReadRomIDCore(void)` returns the card ID in r0. Draft completion routines declare that callee void and then declare `CARDi_CheckPulledOutCore` without arguments. Raw ROM at 0x02010274/0x02010278 performs the two calls consecutively without clobbering r0. This is the primary inline `CARDi_ReadEnd` sequence passing the returned ID to the check; the actual check reads incoming r0 and compares it with the boot ID.
- `CARDi_ReadRom` has exactly seven logical arguments: dma, source, destination, length, callback, callback argument, asynchronous flag. `FSi_ReadRomCallback.c:9` supplies them in that order, with `FSi_OnRomReadDone`, archive, and TRUE in the last three positions. The body stores each role and selects DMA, worker, or synchronous completion consistently with the primary implementation.
- `OsCountZeroBits(u32)` is the exact primary internal spelling, although the instruction counts leading zero bits. Local ARM assembly is exactly CLZ r0,r0 / BX lr, and `OSi_UnlockVram` uses `31-result` to find the highest set VRAM-bank bit. This is not a population-count proposal.

## Structure and SDK-version boundaries

`CARDiCommon`, `CARDiCommandArg`, and `CARDRomStat` definitions were read from `libraries/card/include/card_common.h` and `card_rom.h`, preserved locally. The common state accessed by the matched functions has command at0, owner/ref at8/12, lock queue at16, target at24, source/destination/length at28/32/36, task at64, worker thread at68, current thread at260, priority at264, busy queue at268, and flags at276. Matched definitions and readers/writers establish each selected API behavior; no new structure field names or bounds are proposed here.

For backup getters, the actual producer `CARDi_IdentifyBackupCore` writes type at command+4, total size at+0x18, and sector size at+0x1c. Consumers independently test the device byte/type, compute capacity, or use sector size to split erase operations. The primary definitions establish these roles. Primary source is a newer SDK variant with additional flash vendor/subsector options and extra specification fields after sector size; those later offsets must not be copied into this ROM. The function identity and one encoded-type argument of `CARDi_IdentifyBackupCore` are established by the full EEPROM/flash/FRAM decision tree, matching timings/capabilities and unsupported-type exit; the extra newer-device branches are explicitly not claimed to be present locally.

`CARDRomStat` has read callback/control/cached page followed by a page cache at0x20. The actual cache reader takes this state pointer, copies only the matching page remainder, and advances the separate CARD transfer state. The ROM accessor getter returns the page reader and CARD initialization stores it into the same state. This cross-check distinguishes the CPU page reader from DMA setup/completion helpers, which remain leads for a later pass.

`OSOwnerInfo` was read from `include/nitro/os/common/ownerInfo.h`. The output language/color/birthday fields occupy the first four bytes; bounded nickname/comment copies and terminating UTF-16 units match `os_ownerInfo.c`. Caller `func_0210d28c` allocates0x54 bytes and interprets byte0 as language, corroborating the output record. No NVRAM field names are inferred solely from offsets.

## Exclusion, collision, and validation audit

`sdk_extra_05_exclusion_audit.json` records the check against all accepted keep/fix rows in every other TSV in the naming-pass1 directory and the current naming-tree registry/configuration: 2,793 accepted rows scanned, no old-symbol overlap, no proposed-name overlap, no missing old symbols, and no existing new symbol names. Excluded prior pass04 inputs were preserved, including the obsolete mixed-case alias proposal; no previous outputs were rewritten.

Current naming-tree command `python3 -B tools/rename.py check /Users/jocole/misc-repos/ffta2-decomp/build/research/names/naming-pass1/sdk_extra_05_out.tsv` returns **60 valid, 0 refused**. The updated tool checks C identifiers, all source/header/assembly token collisions, current symbols, case-folded source destinations, sidecars and distinct-owner object paths before any apply writes. This invocation performs no writes.

`sdk_extra_05_path_audit.json` records every planned source/sidecar destination and base source SHA256, plus independent case-fold checks against queued plans. Same-owner C drafts and registered assembly are allowed to share an object path; different owners are not. `sdk_extra_05_callers.json` retains actual caller snippets. `sdk_extra_05_abi_disassembly.txt` preserves the decisive raw-ROM instructions described above.

The cap of60 is reached without any global or numeric-placeholder proposals. `sdk_extra_05_unresolved.tsv` records concrete remaining function leads as drop rows, not names to apply. No source changes, compile checks, full build or Git operations were performed by this investigator.

## Investigation checks

Known at start: private naming tree and prior accepted proposal tables. Assumptions to verify were symbol freshness, exact SDK identities, real ABI/argument order despite simplified drafts, and portable filename/object uniqueness. Those checks are now supported by current source/configuration reads, primary snapshots, actual caller/registration data, raw ROM instructions and the read-only validator. Differences from naive C-draft interpretation are documented above; none remain hidden. Confidence: high for the60 proposed function names. Future field/scoped work must re-check the SDK-version boundaries.

## Game heaps, scenes, UI and maps

# Game extra03 naming evidence

60 accepted names:59 functions and one whole BSS record. Read-only investigation;
only build research artifacts written. No production edits, git mutations,
compilation or builds. Names are proposals, with full ROM gating left to parent.

## Exoskeleton scan and verification

Known: existing matching constructors and consumers expose graphics/resource
heap descriptors, map controls, reset controls and text/UI request lists.
Assumed: anonymous adjacent helpers all shared the observed record owner;
verify each function body, actual models, call graph and selected ROM data.
Initial confidence medium. Verification confirmed accepted rows independently,
with narrow role names where high-level game meaning is unknown. Conflicting
hypotheses were resolved: graphics free/used getters are NOT true tail branches;
the ROM uses BL then POP without changingr0, and callers consume its value,
although matching C declares void. Soft-reset preparatory02113ddc is an
unclassified control setter, not assumed sound shutdown. Render scratch getter
does not advance a cursor, so it is a shared reusable buffer rather than a bump
allocator. The secondary text list's specific node purpose remains unknown;
its name describes only established secondary-list ownership.

All accepted symbols exist in current actual symbol models. The one global is
kind:bss, configured size0, so its12-byte envelope is established by constructors
and consumers rather than fabricated Sym.size or zero-filled ROM extraction.
No guessed flags, channel names, layout modes from scene names, or address-based
labels are introduced. All available accepted *_out.tsv files and existing
registry/current symbol names were checked to avoid duplicates; preflight
rename.py check reports60 valid,0 refused.

## Models and primary checks

Generic heap: read02086284,020862b4,02086220,02086304,0208645c,020864ac,
02086540,020865d0 and020861ac plus existing Heap_AllocById/FreeById and
ResourceHeap_Alloc/Free. Five-word descriptor is{base,size,freeList,usedList,id};
region node has next+4,start+8,size+c and pool-used flag+10. Head/tail allocation
and free-node movement are directly observed, not inferred from function order.
Graphics constructors clear15*20-byte descriptors and four subBG descriptors;
pool constructor clears0x88=17pointers+17counts and allocates20-byte nodes.
Scene9 heap1->8 mapping stays explicit without assigning a guessed scene name.

Resource layouts:0211408c allocates0x29ee0 plus600 arena-owned nodes and
normal regions0x18800/0xe800;0211426c uses0x10a00 plus128 nodes and one0x10000
region. Default/compact names describe these directly observed alternatives.
The entry-pool helper clears all indices except retained3,then constructs4;
ClearEntryPool clears only4 and count,without claiming to free storage.
Render scratch whole state is02132ea8..02132eb4,12bytes. Init clears12,
allocates0x2000,sets both base/current pointers and capacity; getter bounds
required size and returns current pointer; shutdown frees base and clears12.
Geometry functions020351ec/02035388/02035660 partition the returned buffer
into temporary vector/vertex arrays, supporting RenderScratch ownership.

SubBG: four descriptors contain offsets; tile API multiplies/divides32 and
free converts tile index back to base-relative byte address. Address API calls
G2S_GetBG0..3CharPtr. Independently read actual ARM9 transfer dispatch table at
0211a18c: entries0x14..0x17 target addresses02005940/02005a00/02005ac0/02005b80,
which actual symbols identify as GXS_LoadBG0Char..GXS_LoadBG3Char. Dispatcher
01ff94dc loads table by queued ID then calls(source,offset,size), supporting
SubBgChar_QueueTransfer,including push-and-free choice,without guessing IDs.

Soft reset: exact PAD mask0x30c and ten-held-poll threshold; update checks
inhibition byte then disables main/sub display and calls02008c78,whose reset
chain reaches OSi_DoResetSystem. Set/clear helpers modify that same inhibition
byte. No semantics assigned to unrelated shutdown setter02113ddc.
Scene task registration and controller use12-byte entries with callback+0,
stack-size+4. Task_Create actual model confirms positive stack allocation.
Previous scene record is exactly two u16 writes in Scene_RequestChange.

Text destructor explicitly frees owned/borrowed allocations as observed and
removes primary node; DestroyById delegates. DestroyAll saves next before
free. Secondary list clearing remains separate; ResetLists clears12bytes.
UI requests are20*0x18 records: free-slot routine clears state0 slots, completion
and cleanup helpers operate first FileEntry and second buffer word. The updater
handles states1/2/3,transfer completion,owner count and callback. ReleaseLoadRequest
does NOT imply freeing buffer; that operation is a separate helper.

Map control is whole12-byte pointer/two-readiness-word record; local pointer-only
extern views alias first word. Blocking control loader calls actual
FileEntry_ReadBlocking chain. Init allocates0x1e8 context and sets state2 only
when control data ready. RequestLoad sets mapID/options,finds matching entry
and sets3;0208e6cc handles3 by requesting indices and eventually map resource
loads. RequestUnload sets0x11 only from loaded0x10;0208f29c frees loaded resources,
returns2 and honors deferred release flag. ReleaseContext therefore may defer
free until unload completes; its name does not promise immediate destruction.

## Per-symbol evidence

### func_020a0c84 -> GraphicsHeap_InitEntryPools

Clears the0x88-byte17-pointer/17-count pool descriptor, sets mode-specific counts and allocates/clears0x14-byte bookkeeping entries; GraphicsHeap initialization020a0e74 calls it first.

- Actual model: main,0x020a0c84,function,size0x1a4.
- Definition: `src/main/func_020a0c84.c`; SHA256 `dc7101a76a26be170661601fcc19fb6e1f0869ee6f9fc4ff952827bc198cf30b`.
- Caller/model reference: `src/main/func_020a0e74.c:18,33`.

### func_020a0e28 -> GraphicsHeap_FreeEntryPools

Loops17 pool slots, frees each nonnull entry buffer and clears its pointer/count;020a152c calls after releasing every graphics/subBG region list.

- Actual model: main,0x020a0e28,function,size0x4c.
- Definition: `src/main/func_020a0e28.c`; SHA256 `d9f6553f06987bb643872487fba0d794bbfcb06062ba72a6a1ec3d4a5efd3fb8`.
- Caller/model reference: `src/main/func_020a152c.c:11,43`.

### func_020a0e74 -> GraphicsHeap_Init

Initializes15 graphics heap descriptors plus four subBG character heaps and optional auxiliary heaps, seeds free regions from mode-specific VRAM ranges and assigns heap IDs; uses actual five-word heap model.

- Actual model: main,0x020a0e74,function,size0x6b8.
- Definition: `src/main/func_020a0e74.c`; SHA256 `e117b791b67d5a61892d1bf8c835bc1bff4d16021c1a2f5f372549a6bfaf0dda`.
- Caller/model reference: `src/ov012/func_ov012_02132fc0.c:4,48`.
- Caller/model reference: `src/ov015/StaffRoll_StateStep.c:9,39`.
- Caller/model reference: `src/ov009/func_ov009_02133684.c:40,90`.
- Caller/model reference: `src/ov006/func_ov006_02134eac.c:58,144`.
- Caller/model reference: `src/ov011/func_ov011_02142df8.c:10,21`.

### func_020a152c -> GraphicsHeap_Shutdown

Releases free/used bookkeeping lists for15 graphics and four subBG heaps, clears graphics descriptors, frees optional auxiliary descriptors and finally frees entry-pool buffers.

- Actual model: main,0x020a152c,function,size0x144.
- Definition: `src/main/func_020a152c.c`; SHA256 `7b1976acffb5a61b287ade290b0081c1ed84c55bb84fe792b043c434aada4a34`.
- Caller/model reference: `src/ov012/func_ov012_02132fc0.c:38,113`.
- Caller/model reference: `src/ov015/StaffRoll_StateStep.c:30,76`.
- Caller/model reference: `src/ov009/func_ov009_021339fc.c:40,91`.
- Caller/model reference: `src/ov006/func_ov006_0213593c.c:50,122`.
- Caller/model reference: `src/ov011/func_ov011_02142edc.c:15,38`.

### func_020a16c8 -> GraphicsHeap_ResetById

Resolves scene9 heapID1 to8 then resets selected descriptor via02086284; init loop and heap1 reconfiguration use it.

- Actual model: main,0x020a16c8,function,size0x38.
- Definition: `src/main/func_020a16c8.c`; SHA256 `ca80e7480217c93fb4c22c0db83f62980a728c5a2dbaa7cf76f3c711f69fe8b5`.
- Caller/model reference: `src/main/func_020a1a1c.c:13,19`.
- Caller/model reference: `src/main/func_020a1ac0.c:11,15`.
- Caller/model reference: `src/main/func_020a0e74.c:20,38`.

### func_020a1700 -> GraphicsHeap_GetFreeSizeById

Resolves scene9 heapID1 to8 and calls sum of region sizes on free-list alias;020a39c0 consumes result as available bytes. Matching C omits explicit return; caller and ROM preserve result in r0 through pop-return.

- Actual model: main,0x020a1700,function,size0x34.
- Definition: `src/main/func_020a1700.c`; SHA256 `c1d926bf437f893eb19ffd9976dc7c743719c6c89ca40ce8599a67b4608aa79d`.
- Caller/model reference: `src/main/func_020a39c0.c:12,50`.

### func_020a1734 -> GraphicsHeap_GetUsedSizeById

Resolves scene9 heapID1 to8 and calls region-size sum on allocated-list alias;020f8edc and020a2824 test zero to wait until heap allocations are gone. C return omission retained.

- Actual model: main,0x020a1734,function,size0x34.
- Definition: `src/main/func_020a1734.c`; SHA256 `d564dbbbab067ca767e28d0f90cf7a1ea40b5e3ed0252ef62382978db3f84498`.
- Caller/model reference: `src/main/func_020f8edc.c:40,170`.
- Caller/model reference: `src/main/func_020a2824.c:2,4`.

### func_020a1810 -> GraphicsHeap_AllocTailById

Rounds bytes16, resolves scene9 heap1 to8, selects bookkeeping pool by heap class and calls end-of-free-region allocator02086540; Heap_AllocById deliberately uses it for heap2.

- Actual model: main,0x020a1810,function,size0x94.
- Definition: `src/main/func_020a1810.c`; SHA256 `da6c42f009a72e015556fdc0e8c74bbbdc6f50f8a7b0729be1a2688cb322d8af`.
- Caller/model reference: `src/main/Heap_AllocById.c:6,11`.
- Caller/model reference: `src/main/UiTexture_GetOrLoad.c:12,38`.

### func_02086284 -> Heap_ResetDescriptor

Zeros descriptor base/size and frees both free-region and allocated-region node lists back to supplied pool; used by graphics,subBG and resource-heap resets.

- Actual model: main,0x02086284,function,size0x30.
- Definition: `src/main/func_02086284.c`; SHA256 `25c2b1a3c4febadbfc8f64eacbe254424cb1144be06a1533a09fd797918d2b1e`.
- Caller/model reference: `src/main/func_020a25c8.c:4,6`.
- Caller/model reference: `src/main/func_0211408c.c:19,49`.
- Caller/model reference: `src/main/func_021143b8.c:5,9`.
- Caller/model reference: `src/main/func_020a2398.c:4,6`.
- Caller/model reference: `src/main/func_020a16c8.c:6,11`.

### func_020862b4 -> Heap_ResetFreeRegions

Releases both region lists, then creates one free region with the existing descriptor base/size through supplied bookkeeping pool; graphics heap1 reconfiguration uses it.

- Actual model: main,0x020862b4,function,size0x50.
- Definition: `src/main/func_020862b4.c`; SHA256 `196abf02a3dd9b525f9aa077a76f32479cea7a409290d220386daaff530a002b`.
- Caller/model reference: `src/main/func_020a1a1c.c:10,16,17`.
- Caller/model reference: `src/main/func_020a1ac0.c:8,14`.

### func_02086220 -> Heap_SumRegionSizes

Traverses region next pointers and sums each size at+0xc; free/used graphics getters supply corresponding lists, establishing byte total without largest-block claim.

- Actual model: main,0x02086220,function,size0x24.
- Definition: `src/main/func_02086220.c`; SHA256 `8bc0620a64a93d00b8120c452d8afed049d97e36f5e44c9633578bf344e8e5ed`.
- Caller/model reference: `src/main/func_020a1700.c:5,10`.
- Caller/model reference: `src/main/func_020a1734.c:5,10`.

### func_0208645c -> Heap_FindFreeRegion

Walks descriptor free-list head+8 and returns first region whose size is at least requested bytes; both head and tail allocators use it.

- Actual model: main,0x0208645c,function,size0x28.
- Definition: `src/main/func_0208645c.c`; SHA256 `7e19f334c5a7f2939f88577f24f9f106d57c25800e0f2bac5f8a818a6f00bd5e`.
- Caller/model reference: `src/main/func_020a23b8.c:6,13`.
- Caller/model reference: `src/main/func_02086540.c:6,17`.
- Caller/model reference: `src/main/func_020864ac.c:6,17`.
- Caller/model reference: `src/main/func_020a25e8.c:6,15`.

### func_02086304 -> Heap_FindRegionByAddress

Traverses supplied region list and compares stored start address exactly against key; free-address routine searches allocated list with it.

- Actual model: main,0x02086304,function,size0x28.
- Definition: `src/main/func_02086304.c`; SHA256 `9b08033c38d2afcd1741e7c755543a51ef3c0b2c3b0a00024eaec867608f89d6`.
- Caller/model reference: `src/main/func_020a24f8.c:6,13`.
- Caller/model reference: `src/main/func_020865d0.c:6,17`.
- Caller/model reference: `src/main/func_020a2738.c:6,13`.

### func_020864ac -> Heap_AllocHead

Reserves requested bytes at selected free-region start, appends allocation node, advances/shrinks free region and releases exhausted free node; Heap_AllocById and ResourceHeap_Alloc use it.

- Actual model: main,0x020864ac,function,size0x94.
- Definition: `src/main/func_020864ac.c`; SHA256 `2efefe07df49ac376f6415b2becd5f356d2da55a9b95920ced57030a759c4b4b`.
- Caller/model reference: `src/main/ResourceHeap_Alloc.c:4,11,13`.
- Caller/model reference: `src/main/func_020a2148.c:7,10`.
- Caller/model reference: `src/main/func_020a2120.c:6,8`.
- Caller/model reference: `src/main/Heap_AllocById.c:7,17,19`.

### func_02086540 -> Heap_AllocTail

Reserves selected free-region end minus byte count, appends allocation node and shrinks/reclaims free region; graphics/resource tail wrappers use it.

- Actual model: main,0x02086540,function,size0x90.
- Definition: `src/main/func_02086540.c`; SHA256 `ff15f8b4af29f6b05a834bdb1f3cc852737f4adc8a45be9eb600cf2f0356002f`.
- Caller/model reference: `src/main/func_0211445c.c:4,11,13`.
- Caller/model reference: `src/main/func_020a1810.c:6,13,15`.

### func_020865d0 -> Heap_FreeAddress

Finds allocated region by exact start address, creates corresponding free node, reinserts/coalesces via0208632c, removes allocation node and returns success; existing Heap_FreeById/ResourceHeap_Free call it.

- Actual model: main,0x020865d0,function,size0x74.
- Definition: `src/main/func_020865d0.c`; SHA256 `9ac0643c6946beddb8c81df722481ede91b5f266d05bf501999b8a9d122e10ad`.
- Caller/model reference: `src/main/ResourceHeap_Free.c:4,8,10`.
- Caller/model reference: `src/main/func_020a2190.c:6,11`.
- Caller/model reference: `src/main/func_020a21c8.c:6,8`.
- Caller/model reference: `src/main/Heap_FreeById.c:6,13,15`.

### func_020861ac -> Pool_FreeEntry

Searches all17 entry buffers/counts for exact supplied entry pointer and clears its used bit; allocation counterpart Pool_AllocEntry marks same bit. Null pool/entry safely returns.

- Actual model: main,0x020861ac,function,size0x74.
- Definition: `src/main/func_020861ac.c`; SHA256 `9bc2523ce0005ee3ff77f1f4464580b569461df704497b5a9e396f0cbc821741`.
- Caller/model reference: `src/main/func_020a23b8.c:10,24`.
- Caller/model reference: `src/main/func_020a2458.c:10,24`.
- Caller/model reference: `src/main/func_02086540.c:8,26`.
- Caller/model reference: `src/main/func_020a2690.c:10,25`.
- Caller/model reference: `src/main/func_020a24f8.c:10,23`.

### func_02113fd4 -> ResourceHeap_AllocArenaTail

Rejects request above remaining bytes, decrements remaining count and returns backing base plus new remainder; default/compact layouts allocate their regions and entry pool through it.

- Actual model: main,0x02113fd4,function,size0x2c.
- Definition: `src/main/func_02113fd4.c`; SHA256 `a7e6b0d3dd0045bf8f0ed2b5dd8e1ffb610f6d6049dfbc3814c94aeb91ba87d7`.
- Caller/model reference: `src/main/func_0211408c.c:16,44,46`.
- Caller/model reference: `src/main/func_0211426c.c:11,29`.
- Caller/model reference: `src/main/func_02114000.c:2,20`.

### func_02114000 -> ResourceHeap_InitEntryPool

Clears17 pointer/count pairs except retained index3, sets index4 count and allocates aligned0x14-byte entries from resource arena; both resource layout initializers call it.

- Actual model: main,0x02114000,function,size0x74.
- Definition: `src/main/func_02114000.c`; SHA256 `68a16aed7c7da5bd86a0b7da30370e4431ceda3a6934b3f5c0bea5add2cfe784`.
- Caller/model reference: `src/main/func_0211408c.c:14,29`.
- Caller/model reference: `src/main/func_0211426c.c:9,21`.

### func_02114074 -> ResourceHeap_ClearEntryPool

Clears resource pool index4 pointer and its count at word0x15; shutdown frees backing arena separately, so this routine does not free independent storage.

- Actual model: main,0x02114074,function,size0x18.
- Definition: `src/main/func_02114074.c`; SHA256 `eb717f969c5fdcf661bc2078c8ad0d78ac59f177770a253eb0291bd15db4fe01`.
- Caller/model reference: `src/main/func_0211431c.c:8,26`.

### func_0211408c -> ResourceHeap_InitDefaultLayout

Allocates0x29ee0-byte backing arena and600 entry nodes, initializes normal resource regions0x18800/0xe800 plus optional heap4 and shared render scratch; main startup0201d990 selects this layout.

- Actual model: main,0x0211408c,function,size0x1e0.
- Definition: `src/main/func_0211408c.c`; SHA256 `51d7efd8cec5bfc78b0813573f965b05c7efc967f99f0ed140f2396b4ccab5e1`.
- Caller/model reference: `src/main/func_020f8434.c:9,101`.
- Caller/model reference: `src/main/func_0201d990.c:5,14`.
- Caller/model reference: `src/main/func_02106ae0.c:12,39`.

### func_0211426c -> ResourceHeap_InitCompactLayout

Allocates0x10a00-byte backing arena and128 entry nodes, initializes one0x10000-byte heap0 free region plus render scratch;02106b80 and020f8434 select this smaller alternative.

- Actual model: main,0x0211426c,function,size0xb0.
- Definition: `src/main/func_0211426c.c`; SHA256 `a4d5a49b8f980697e276049708fc3bf8f88cf63772684e6b740b0b6e1d1b8b1d`.
- Caller/model reference: `src/main/func_020f8434.c:8,34`.
- Caller/model reference: `src/main/func_02106b80.c:9,28`.

### func_0211431c -> ResourceHeap_Shutdown

Releases lists/clears region descriptors except separately managed heap4, clears arena-owned entry pool, frees backing arena and shuts down render scratch; paired with both layouts.

- Actual model: main,0x0211431c,function,size0x9c.
- Definition: `src/main/func_0211431c.c`; SHA256 `4163b373f8a191de9dbeee751de5f37bf07048b841fcec0848856b8b99141eb3`.
- Caller/model reference: `src/main/func_020f8434.c:7,33,100`.
- Caller/model reference: `src/main/func_02106ae0.c:11,37`.
- Caller/model reference: `src/main/func_02106b80.c:8,27`.

### func_021143b8 -> ResourceHeap_ResetById

Computes20-byte descriptor stride, resets selected descriptor with common region-list helper and stores supplied heap ID in descriptor+0x10.

- Actual model: main,0x021143b8,function,size0x38.
- Definition: `src/main/func_021143b8.c`; SHA256 `d9aac46ff8f0a60330da24df42e87ca69742f0b2f541b1eea56afce945eb23af`.
- Caller/model reference: `src/main/func_0211408c.c:15,40`.
- Caller/model reference: `src/main/func_0211426c.c:10,25`.

### func_0211445c -> ResourceHeap_AllocTail

Rejects zero bytes,rounds4,selects node pool3 for heap4 or4 otherwise,calls tail allocator02086540 and translates-1 failure to0; paired existing ResourceHeap_Alloc uses head allocator.

- Actual model: main,0x0211445c,function,size0x6c.
- Definition: `src/main/func_0211445c.c`; SHA256 `0a6e5c932d6139b963fccb25d0bad166135a18e8cd21fbfd61b6a2f1ebbe8d37`.
- Caller/model reference: `src/main/Mem_AllocTailByCategory.c:4,22,23`.

### func_0211465c -> RenderScratch_Init

Clears whole12-byte scratch record,allocates0x2000 bytes and installs base/current pointers+capacity; both resource layout constructors call it and geometry renderers request slices through021146c8.

- Actual model: main,0x0211465c,function,size0x3c.
- Definition: `src/main/func_0211465c.c`; SHA256 `29f9f1791685edeaf66842f84ad0858d886722d09c6373c1520352d20f4669dc`.
- Caller/model reference: `src/main/func_0211408c.c:22,75`.
- Caller/model reference: `src/main/func_0211426c.c:14,35`.

### func_02114698 -> RenderScratch_Shutdown

Frees scratch backing base when nonnull and clears all12 state bytes; ResourceHeap_Shutdown calls it.

- Actual model: main,0x02114698,function,size0x30.
- Definition: `src/main/func_02114698.c`; SHA256 `d1e409ec9dd14a2d17040442fb65016fba2d025fd07ca6532c944b3ec9f36ac6`.
- Caller/model reference: `src/main/func_0211431c.c:10,31`.

### func_021146c8 -> RenderScratch_GetBuffer

Checks requested size against scratch capacity and returns current buffer pointer without advancing it; geometry functions020351ec/02035388/02035660 partition result into temporary vector/vertex arrays.

- Actual model: main,0x021146c8,function,size0x1c.
- Definition: `src/main/func_021146c8.c`; SHA256 `960a5841eafe502cb8434487f6f9ec9dc084d7c409be73ef6542fa9433239b05`.
- Caller/model reference: `src/main/func_02035388.c:31,56`.
- Caller/model reference: `src/main/func_02035660.c:54,103`.
- Caller/model reference: `src/main/func_020351ec.c:22,36`.

### data_02132ea8 -> gRenderScratchBufferState

Whole12-byte BSS record{backingBase,currentBuffer,capacity}; init sets both pointers to allocated0x2000 buffer,getter bounds request and returns current pointer,shutdown frees base and clears all12. No bump allocation or unnamed tail inferred.

- Actual model: main,0x02132ea8,bss,size0x0.
- Caller/model reference: `src/main/func_021146c8.c:2,5,6`.
- Caller/model reference: `src/main/func_0211465c.c:2,8,9`.
- Caller/model reference: `src/main/func_02114698.c:2,7,8`.

### func_020a20fc -> SubBgChar_ResetHeap

Selects one of four subBG character heap descriptors and invokes common reset with graphics bookkeeping pool; mode initialization loops over allfour.

- Actual model: main,0x020a20fc,function,size0x24.
- Definition: `src/main/func_020a20fc.c`; SHA256 `43bdd84d21de0759d3d9f6e30ffc5d7d63ace7bf648daa66fea9942d7f944915`.
- Caller/model reference: `src/main/func_020a0e74.c:26,83,140`.

### func_020a2120 -> SubBgChar_AllocBytes

Allocates requested byte count from indexed subBG character heap using region-head allocator and bookkeeping pool3; initialization reserves first tile through this byte API.

- Actual model: main,0x020a2120,function,size0x28.
- Definition: `src/main/func_020a2120.c`; SHA256 `b6aaca52226d88324d5a2de1020c83fdcfcf9434c0669576a45cf275f0667bc1`.
- Caller/model reference: `src/ov008/func_ov008_021376d0.c:4,11`.
- Caller/model reference: `src/main/func_0210dd8c.c:4,12`.
- Caller/model reference: `src/main/func_0210206c.c:3,10`.
- Caller/model reference: `src/main/func_020a0e74.c:27,91,148`.
- Caller/model reference: `src/main/func_021020b0.c:6,17`.

### func_020a2148 -> SubBgChar_AllocTiles

Converts requested tiles to bytes with<<5,allocates from selected character heap and returns(base-relative allocation)/32 as tile index; paired free converts index back.

- Actual model: main,0x020a2148,function,size0x48.
- Definition: `src/main/func_020a2148.c`; SHA256 `d05690b2f84becb88654226eeb62614a089b97a03b5537d16eb54633ead7575e`.
- Caller/model reference: `src/main/func_0205691c.c:16,197`.
- Caller/model reference: `src/main/func_020a9cec.c:17,52`.

### func_020a21c8 -> SubBgChar_FreeTiles

Converts supplied tile index to heap base plus(index<<5) and frees that region through common allocator with pool3; paired with020a2148.

- Actual model: main,0x020a21c8,function,size0x34.
- Definition: `src/main/func_020a21c8.c`; SHA256 `03233ca0c70a22d1573c060cbf91d74ddc6d59359171f1bc223a2d1b6d8a46f8`.
- Caller/model reference: `src/main/func_020a968c.c:9,24`.
- Caller/model reference: `src/main/func_02052fd4.c:13,34`.

### func_020a21fc -> SubBgChar_QueueTransfer

Routes background index0..3 to transfer classes0x14..0x17 and chooses normal or push-and-free queue using flag; class sink targets subBG character memory, independently confirmed by address helper020a22e8.

- Actual model: main,0x020a21fc,function,size0xec.
- Definition: `src/main/func_020a21fc.c`; SHA256 `3864fb4a295b3f5404d05122ede1c7c81e15e520b72f762e30e857452295fc01`.
- Caller/model reference: `src/ov008/func_ov008_02137748.c:5,9`.
- Caller/model reference: `src/ov008/func_ov008_02137778.c:7,27`.
- Caller/model reference: `src/main/func_020a0e74.c:28,93,150`.
- Caller/model reference: `src/main/func_0210de1c.c:5,9`.
- Caller/model reference: `src/main/func_0210de50.c:8,29`.

### func_020a22e8 -> SubBgChar_GetAddress

Selects G2S_GetBG0..3CharPtr and adds indexed character-heap base plus supplied byte offset; returns CPU address for subBG character data.

- Actual model: main,0x020a22e8,function,size0xb0.
- Definition: `src/main/func_020a22e8.c`; SHA256 `433675186af763ed3c225fc0d1892adbcb879684ad9c60f924215304f177fa74`.
- Caller/model reference: `src/main/func_0210221c.c:6,16`.

### func_0201ed4c -> SoftReset_Init

Clears allfour reset-control bytes then sets inhibition bit0 via0201ee98; main startup calls initializer.

- Actual model: main,0x0201ed4c,function,size0x24.
- Definition: `src/main/func_0201ed4c.c`; SHA256 `f8bfb76aab464786cbc02e18f640c86bdc1a5d43d6cfbe9b2d1529bddad28dbb`.
- Caller/model reference: `src/main/func_0201d990.c:1,10`.

### func_0201ed70 -> SoftReset_IsKeyComboHeld

Checks exact held PAD mask0x30c(Start,Select,L,R),counts consecutive samples and returns1 at>=10; otherwise clears count; reset update consumes boolean.

- Actual model: main,0x0201ed70,function,size0x4c.
- Definition: `src/main/func_0201ed70.c`; SHA256 `8257655cfbcf962e900c9adc18df36b699cc1136596afcaca1ad383788b52f2e`.
- Caller/model reference: `src/main/func_0201edbc.c:8,17`.

### func_0201edbc -> SoftReset_Update

Updates key-combo request and age,returns while inhibition mask/nonrequest,then disables display output and invokes reset primitive02008c78 with incremented reset parameter.

- Actual model: main,0x0201edbc,function,size0xbc.
- Definition: `src/main/func_0201edbc.c`; SHA256 `587fb4d44245a2965b99f87408c620fdb642d02acd38574d443d3de4bcb27daa`.
- Caller/model reference: `src/main/main.c:20,45`.

### func_0201ee78 -> SoftReset_ClearInhibit

Clears selected bit in reset-control byte1; reset update returns while any bit remains and scene setup clears bit0 for applicable scene.

- Actual model: main,0x0201ee78,function,size0x20.
- Definition: `src/main/func_0201ee78.c`; SHA256 `baebb6515999e131228cd6d3dea92a5f86da543735df0133882572d2dfa2f455`.
- Caller/model reference: `src/ov014/SaveWrite_Main.c:14,36`.
- Caller/model reference: `src/ov013/Wireless_Main.c:16,62`.
- Caller/model reference: `src/ov009/func_ov009_021339fc.c:42,95`.
- Caller/model reference: `src/main/func_0210dca4.c:7,23`.
- Caller/model reference: `src/main/func_02089b4c.c:11,26`.

### func_0201ee98 -> SoftReset_SetInhibit

Sets selected bit in reset-control byte1; initializer sets bit0 and reset update tests this byte before executing reset.

- Actual model: main,0x0201ee98,function,size0x1c.
- Definition: `src/main/func_0201ee98.c`; SHA256 `38ddf05bf75ea9b730bac2972c33f25a66603ce68176f4291de3d429d909fbdc`.
- Caller/model reference: `src/ov014/SaveWrite_Main.c:6,26`.
- Caller/model reference: `src/ov013/Wireless_Main.c:8,25`.
- Caller/model reference: `src/ov009/func_ov009_02133684.c:32,69`.
- Caller/model reference: `src/main/func_0210dca4.c:3,16`.
- Caller/model reference: `src/main/func_0201ed4c.c:5,10`.

### func_0201f54c -> Scene_GetPreviousState

Returns address of saved pair written by Scene_RequestChange as current-scene u16 then submode u16; no scalar-only assumption.

- Actual model: main,0x0201f54c,function,size0xc.
- Definition: `src/main/func_0201f54c.c`; SHA256 `b915630af54def89164946bd5c9e150264ff16dd3751f6d8990f777104511bd8`.
- Caller/model reference: `src/ov009/func_ov009_02133684.c:37,81`.
- Caller/model reference: `src/ov006/func_ov006_02134eac.c:55,131`.
- Caller/model reference: `src/ov011/func_ov011_02142edc.c:3,18`.
- Caller/model reference: `src/main/func_0208a94c.c:13,45`.
- Caller/model reference: `src/main/func_02106558.c:35,84`.

### func_0201f3a8 -> Scene_InitTasks

Registers11 scene callbacks and their task stack sizes,initializes scheduler helper and creates scene-controller,sound and other periodic tasks; does not claim particular scene labels from numbers.

- Actual model: main,0x0201f3a8,function,size0x150.
- Definition: `src/main/func_0201f3a8.c`; SHA256 `9e903655aae5283dd7f7ab9ac3c1fcdd5beda9a874abb046f2f55808293dda45`.
- Caller/model reference: `src/main/main.c:13,37`.

### func_0201f1f4 -> Scene_UpdateTask

Task callback selects registered callback/stack size for current scene,creates taskID0x80,waits high-bit scene request,kills previous task and advances scene state; registered by0201f3a8.

- Actual model: main,0x0201f1f4,function,size0x190.
- Definition: `src/main/func_0201f1f4.c`; SHA256 `ee0c241d9599cdb632462abae1e36293f3700719d9ea02212dc8dbad20fdd0e8`.
- Caller/model reference: `src/main/func_0201f3a8.c:14,37`.

### func_0204bdac -> TextObject_Destroy

Releases owned graphics allocation unless borrowed,conditionally frees owned buffer,removes supplied text-object node from primary list and decrements count; DestroyById and destroy-all delegate here.

- Actual model: main,0x0204bdac,function,size0x94.
- Definition: `src/main/func_0204bdac.c`; SHA256 `94b21b32ac942f2f4a4c2c51b73013cc20bde97482f9b42ddd83d75d6577304c`.
- Caller/model reference: `src/main/func_0204be40.c:5,14`.
- Caller/model reference: `src/main/TextObject_DestroyById.c:5,15`.
- Caller/model reference: `src/main/func_0204c8cc.c:2,5`.

### func_0204be40 -> TextObject_DestroyAll

Walks primary text-object list saving next pointer before calling destructor0204bdac for every node; list reset calls it before clearing secondary list.

- Actual model: main,0x0204be40,function,size0x2c.
- Definition: `src/main/func_0204be40.c`; SHA256 `0bab2357e9f596cf2e3d469b10fbea2920d6538d73a2e25a540cbb05f277b7fc`.
- Caller/model reference: `src/main/func_0204beb0.c:4,10`.

### func_0204be6c -> TextObject_ClearSecondaryList

Walks second linked-list head at gTextObjectLists+4,removes/frees each node and decrements second count byte+9. Specific secondary-node purpose remains unclassified.

- Actual model: main,0x0204be6c,function,size0x44.
- Definition: `src/main/func_0204be6c.c`; SHA256 `6b218827a839cf30f8254416f4e3a31922c3a7a26a9aa90ac7701cc921b7658d`.
- Caller/model reference: `src/main/func_0204beb0.c:5,11`.

### func_0204beb0 -> TextObject_ResetLists

Destroys primary text objects,clears secondary list then zeroes complete12-byte list-head/count record; no extra text-state ownership inferred.

- Actual model: main,0x0204beb0,function,size0x24.
- Definition: `src/main/func_0204beb0.c`; SHA256 `7d377b17b4a77a666f569d2787e4c1ec7158941b19802d2dd3717fff80731ae7`.
- Caller/model reference: `src/main/func_0204bef4.c:3,8`.

### func_020a3bac -> UiResource_GetFreeLoadRequest

Scans20 inline0x18-byte requests for state byte0,zeros the selected record and returns it; returns0 on exhaustion. Does not itself mark request active.

- Actual model: main,0x020a3bac,function,size0x50.
- Definition: `src/main/func_020a3bac.c`; SHA256 `c4d4565a255e646dcd4ef6c1a56e30a8f809db2e886c08fcca36a9a2247f3a0c`.
- Caller/model reference: `src/main/func_020a4120.c:8,18`.
- Caller/model reference: `src/main/func_020a3d14.c:5,8`.
- Caller/model reference: `src/main/func_020a5278.c:6,24`.
- Caller/model reference: `src/main/func_020a3ce8.c:5,8`.
- Caller/model reference: `src/main/func_020a5354.c:6,32`.

### func_020a3bfc -> UiResource_IsRequestFileDone

Returns1 for null request or zeroFileEntry,otherwise calls FileEntry_IsDone on first word; load-request updater uses this guard before consuming results.

- Actual model: main,0x020a3bfc,function,size0x20.
- Definition: `src/main/func_020a3bfc.c`; SHA256 `46d5d907ae7c5a4da2c9c4d306228e68297e7025e31955bd5ad692b34c50a39d`.
- Caller/model reference: `src/main/func_020a3d54.c:5,23,62`.

### func_020a3c1c -> UiResource_CloseRequestFile

Closes nonzero FileEntry stored in first request word then clears it; update and request release invoke this helper.

- Actual model: main,0x020a3c1c,function,size0x24.
- Definition: `src/main/func_020a3c1c.c`; SHA256 `7325f821afd8aff648f1cf772bd65b64d27ca7e88f7e6a4e9cfb9811267810af`.
- Caller/model reference: `src/main/func_020a3c40.c:3,8`.
- Caller/model reference: `src/main/func_020a3d54.c:6,24,63`.

### func_020a3c40 -> UiResource_ReleaseLoadRequest

Null-safe closes request file then clears state/type/data-owner/callback-related fields to make slot available; buffer freeing remains separate020a3c78.

- Actual model: main,0x020a3c40,function,size0x38.
- Definition: `src/main/func_020a3c40.c`; SHA256 `b1f46fe189cd62186af13b661090ff6d0bd1ca082b33c797c43221dcd6c52052`.
- Caller/model reference: `src/main/func_020a3cb8.c:4,10`.
- Caller/model reference: `src/main/func_020a3d54.c:7,43,58`.

### func_020a3c78 -> UiResource_FreeRequestBuffer

Frees nonzero second request word with Mem_Free and clears it; updater invokes after transfer completion/cancellation cleanup.

- Actual model: main,0x020a3c78,function,size0x24.
- Definition: `src/main/func_020a3c78.c`; SHA256 `69a8ad4efaa707789ceed5c4d9e508212f2f3c94335cb7136080295a448430a9`.
- Caller/model reference: `src/main/func_020a3d54.c:8,57,64`.

### func_020a3c9c -> UiResource_ClearLoadRequests

Zeroes exactly0x1e0 bytes,all20 inline0x18-byte request slots; initialization/reset operation,does not walk/free active resources.

- Actual model: main,0x020a3c9c,function,size0x1c.
- Definition: `src/main/func_020a3c9c.c`; SHA256 `e1c57a894b0f2256e465759fe234ad7acab60914144559368acc7dc0974bbbaf`.
- Caller/model reference: `src/ov002/Setup_SequenceStep.c:21,62`.

### func_020a3d54 -> UiResource_UpdateLoadRequests

Loops20 requests,advances states1/2/3 through file completion/resource transfer completion,updates owner outstanding counts,invokes completion callbacks and releases request storage.

- Actual model: main,0x020a3d54,function,size0x1a0.
- Definition: `src/main/func_020a3d54.c`; SHA256 `0125d55d5b1b72601e88572305e0dc44fb70fceca1c45f1381ec71f9cf18fc7c`.
- Caller/model reference: `src/main/func_020a4c2c.c:2,8`.
- Caller/model reference: `src/main/func_020885bc.c:3,15`.

### func_0208ef60 -> Map_LoadControlFilesBlocking

Synchronously reads control file plus data/texture/palette archive-index files through0208aca4(FileEntry_ReadBlocking) and marks both readiness words in whole map-control record.

- Actual model: main,0x0208ef60,function,size0x7c.
- Definition: `src/main/func_0208ef60.c`; SHA256 `45e37fa9de4e51c5d7b6952b379e949c7e5084ea0d7398ee3b1d93594381b10a`.
- Caller/model reference: `src/ov002/Setup_SequenceStep.c:15,56`.

### func_0208efdc -> Map_InitContext

When not initialized/blocked,allocates and zeros0x1e8-byte map context,installs pointer,resets loader state and marks context state2 if control data already ready.

- Actual model: main,0x0208efdc,function,size0x6c.
- Definition: `src/main/func_0208efdc.c`; SHA256 `a88525be3362ec52a55772ac36f9bcf0eda6f0dd528056a1dd15d9f964783036`.
- Caller/model reference: `src/main/func_0208f8f0.c:5,12`.

### func_0208f074 -> Map_ReleaseContext

If context absent returns;otherwise requests unload and marks deferred-release flag while busy,or frees idle context and clears control pointer. Updater calls it after unload completes.

- Actual model: main,0x0208f074,function,size0x60.
- Definition: `src/main/func_0208f074.c`; SHA256 `6e0613f79578b6410c75560f9485146c890c684a65066c8c585fb9f339a68a6e`.
- Caller/model reference: `src/ov011/func_ov011_02143350.c:67,211`.
- Caller/model reference: `src/main/func_02088b58.c:29,108`.
- Caller/model reference: `src/main/func_0208f29c.c:38,83`.

### func_0208f0d4 -> Map_IsContextMissing

Returns comparison of map-control first pointer against0; release uses it as absent-context guard,distinct from initialized/loaded queries.

- Actual model: main,0x0208f0d4,function,size0x1c.
- Definition: `src/main/func_0208f0d4.c`; SHA256 `219a445a669075de0d96ee3333a745cd316f335605bc521d707e4f3a9e2ac7bd`.
- Caller/model reference: `src/ov011/func_ov011_02143350.c:70,221`.
- Caller/model reference: `src/main/func_02088b58.c:32,116`.
- Caller/model reference: `src/main/func_0208f074.c:3,9`.

### func_0208f100 -> Map_RequestLoad

Requires initialized idle context,copies requested mapID/three optionbytes,finds matching0x14-byte control entry by ID and sets load state3; loader consumes this state.

- Actual model: main,0x0208f100,function,size0x100.
- Definition: `src/main/func_0208f100.c`; SHA256 `7239233118bf9c2570a0b022a3bc9da3d8a83f18a77b97b325b016b8d3b8663b`.
- Caller/model reference: `src/main/func_0208f0f0.c:2,5`.
- Caller/model reference: `src/main/func_02088a54.c:9,25`.

### func_0208f234 -> Map_RequestUnload

Requires initialized and loaded(state0x10) context then sets state0x11; updater state0x11 frees loaded map resources and returns state2.

- Actual model: main,0x0208f234,function,size0x34.
- Definition: `src/main/func_0208f234.c`; SHA256 `5e0c6f655fa2f3f28b21dfe14776b80366cda2b410dbc44e4013a35bb7a2ca44`.
- Caller/model reference: `src/ov011/func_ov011_02143350.c:59,187`.
- Caller/model reference: `src/main/func_02088b30.c:6,13`.
- Caller/model reference: `src/main/func_0208f074.c:5,11`.


## Sound leads

```tsv
data	data_02127798	gAudioStreamDeferredLoopSkip	drop	Retained standalone4-byte deferred skip state; assigned loop-start low10bits when loop-end copy fills ring before exact end; later influences remainder-copy source index. Next: Prove invariant across successive short-loop refills before choosing a specific resume/skip name; it is not part of CarrySampleOffset object.
data	data_021277e4	gAudioStreamUnknownFlag	drop	Standalone byte only zeroed in AudioStream_Init in current source references; meaningful runtime role not established. Next: Do not invent flag semantics from adjacency to pause/drain/active bytes.
data	data_02127cf8	gAudioStreamThreadStack	drop	Thread creation passes this address as stack TOP; another subsystem uses address+4 as a list item. Next: Verify actual storage envelope/ownership before naming; top-of-stack is not a stack object base.
data	data_0212f27c	gSoundState	drop	Broad stale draft struct reaches common-player pointers at+0x20 but crosses several independently named config symbols. Next: Keep sound ownership at already verified whole gCommonSoundPlayers array; adjacent UI/event state requires separate writer tracing.
func	func_02042658	Rand_NextGaussian	drop	Computes(sum of two modulo draws minus sum of two draws)>>1; does not implement proven Gaussian sampler. Next: A future name can describe centered difference arithmetic; no distribution claim from shape alone.
func	func_02042744	Mem_CompactHeap	drop	Allocates largest available block then immediately frees it; source proves allocate/free cycle but no payload movement or compaction. Next: Trace backend side effects and caller requirements before selecting maintenance purpose name; wrappers02042778/88 remain unnamed.
func	func_0204304c	Spline_EvaluateCatmullRom	drop	Uses three16-float basis matrices,edge control-point branches and polynomial weights; exact spline family not independently proved. Next: Decode actual matrices02119ab4/02119af4/02119b34 and establish basis normalization/end behavior before exact family naming.
func	func_02057b94	BattleSplash_AllocVram	drop	Supported allocation helper for splash path,also potentially reused elsewhere; allocates texture/palette according header counts. Next: Read all consumers before assigning Splash-only module; generic SpriteFrame resource allocation may be more accurate.
func	func_0204925c	Timing_GetFrameCounter	drop	Direct getter for standalone frame counter already queued by game_state01; excluded to avoid cross-agent domain ownership. Next: Let game-state owner name accessor with same timing module used by its other clock APIs.
```

## SDK leads

```tsv
func	func_02009a4c		drop	Lead: MI initializer calls the verified WRAM-bank setter with ARM7-all mode3; compare full MI_Init primary initialization body before naming.
func	func_020099d8		drop	Lead: CARD DMA setup calls this four-argument helper with DMA channel, card-data register, destination and 512 bytes; verify its full body and MIi_CardDmaCopy32 signature.
func	func_0200f918		drop	Lead: backup stream worker chunks transfers, prepares cached send/receive data and retries verification; compare primary CARDi_RequestStreamCommandCore with this older SDK variant lacking subsector branch.
func	func_0200faf0		drop	Lead: nine-argument backup stream API stores transfer/callback/request/retry/mode fields and chooses worker versus synchronous execution; verify complete ABI against CARDi_RequestStreamCommand.
func	func_0200fe50		drop	Lead: no-argument CARD page-DMA setup loads common transfer state, starts DMA then issues B7 page read; primary CARDi_SetCardDma is available, cap60 reached.
func	func_0200fea4		drop	Lead: CARD DMA completion stops DMA, advances by512, either rearms page transfer or finalizes callback/pullout check; compare complete primary CARDi_OnReadCard ABI.
func	func_0200ff74		drop	Lead: CARD DMA eligibility checks destination/cache alignment, transfer size, channel and TCM overlap, then configures IRQ/cache; compare full CARDi_TryReadCardDma body and helper boundaries.
func	func_020107fc		drop	Lead: initializes cartridge subsystem work and gets a lock ID; fetch primary CTRDG implementation and check complete state ownership and ABI.
func	func_02010834		drop	Lead: tests cartridge-presence predicate and negates a cartridge-header flag; fetch exact CTRDG APIs and avoid choosing an AGB-specific label from this wrapper alone.
func	func_02010904		drop	Lead: cartridge-presence routine locks cartridge bus and checks header module ID/game code before setting sticky removal state; fetch primary CTRDG implementation and header model.
func	func_02010a10		drop	Lead: saves cartridge wait-state bits and programs bus timing in EXMEMCNT; find exact primary CTRDG helper signature and state record.
func	func_02010a58		drop	Lead: restores the two EXMEMCNT cartridge timing values saved by the paired helper; verify primary helper name and state layout.
func	func_02010a8c		drop	Lead: disables interrupts and obtains cartridge lock unless already owned, recording owner/IRQ state; compare primary CTRDG lock helper and actual caller contract.
func	func_02010ae8		drop	Lead: conditionally unlocks cartridge then restores saved interrupts from two-word state; compare primary CTRDG paired unlock helper.
func	func_02010b0c		drop	Lead: one word is sent through cartridge-tag PXI with wait-loop retries; compare exact CTRDG command-send contract before naming.
```

## Game leads

```tsv
func	func_0208f268		drop	Returns1 when context uninitialized OR state2; trace all callers before choosing a positive readiness/idle name that includes the null case.
func	func_02114510		drop	Initializes resource heap2 from suppliedbase with fixed0x8000; find actual resource lifetime/callers to choose domain name rather than index2 or size.
func	func_02114560		drop	Clears heap2 free/usedlists and base/size; pair with02114510 and establish external backing-resource ownership.
func	func_021145a0		drop	Creates heap3 with0x23000 bytes from game heap5; trace callers before naming particular resource role.
func	func_0211460c		drop	Releases heap3 bookkeeping and backing allocation; resource purpose depends on021145a0 caller investigation.
func	func_020a1a1c		drop	Reconfigures graphics heap1 to0x18000/0x28000 and resets other heaps; determine scene/hardware-bank role before domain-specific name.
func	func_020a1ac0		drop	Restores heap1 to0x40000/0x14000; pair with020a1a1c but scene meaning remains unproved.
data	data_0212f048		drop	Two auxiliary heap-descriptor pointers constructed in modes2/3; trace020a2398/25c8 consumers and transfer destinations to establish distinct owners.
func	func_020a2398		drop	Resets first auxiliary descriptor from0212f048; owner semantics unresolved with pair.
func	func_020a25c8		drop	Resets second auxiliary descriptor from0212f048; owner semantics unresolved with pair.
data	data_021299d4		drop	Exact interior alias of secondary text list head at wholelist+4; generic secondary label possible but specific node purpose still needs constructor/consumer investigation.
func	func_020d6cec		drop	Increments active fog-effect count before common effect initialization can fail; inspect common effect lifecycle/callers before promising successful creation.
func	func_020d6f44		drop	Clears fog density/layer flags and decrements effect count; establish callback lifecycle/ownership before deciding release versus reset name.
```
