# Sound, SDK and game state naming evidence

Seventh checkpoint: 217 verified symbol names and 263 scoped sound bindings.
The corrected alias name is descriptive; the exact SDK spelling is preserved below.
The interrupted attempt was recovered with a complete byte/path proof before reapplication.

## Sound archive and stream names

# Sound extra01 naming evidence

Read-only investigation. Only build/research artifacts written.

Exoskeleton SCAN: current SndPlayer_Start/FadeVolume and EventAudio bindings are already named. Assumed the anonymous adjacent functions form their loader/lifetime APIs; verify by reading their definitions, callees, all caller references and ROM instructions. Initial confidence medium. VERIFY: confirmed eleven0xc4-byte game records and their0x94-byte SDAT archive views, separate4-byte handles at+0x94, loaded payload+0x98, pending FileEntry+0xa0, game slot index+0xa4. Confirmed volume fields+0xa8/+0xac and fade fields+0xb0/+0xb4/+0xb8/+0xbc from update and setter together.

## Player implementation evidence

Read all src/main/func_02041e88.c, func_02041fa4.c, func_02042058.c through func_02042630.c and SndPlayer_Start.c/FadeVolume.c; read EventAudio_LoadMidi.c/UnloadPlayer.c/StopPlayer.c and EventScript_OpLoadSoundEffects.c for callers. Read SDK callees0201c010,0201c0d4,0201c0fc,0201cef0,0201cfd4,0201d538,0201d17c,0201b458,0201b468,0201b894,0201ba20,0201bb94,0201d590,0201b4c4,0201b4d0,0201b4f0,0201b284.

SDAT view proof:0201c010 copies the first0x30 bytes of archive header, converts header offsets to pointers at+0x84/+0x88/+0x8c and indexes FAT16-byte entries. Game archive payload ownership is outside that view, so020425c8 copies archive view, not full player state or sample data. It resets source volume too through02042058; name deliberately does not imply a pure source-preserving clone.

Stop proof: build/research/names/naming-pass1/vm_extra_02_disasm.txt lines9..25 show02042588 writesr1=0 before tail-calling0201b458, while020425a8 preservesr1.0201b458 passes handle[0] and duration to0201b894; zero duration invokes immediate teardown0201ba20. Nonzero duration calls0201d590 at sequence+0x1c with target0 and supplied duration, changes priority to0 and state to2. Consequently FadeOutAndStop is supported beyond setter shape.

Selection proof: read ROM with arm-none-eabi-objdump for020422c4..02042350.020422c4 preserves incomingr1 (entry index), setsr0=0 (SSAR index), calls0201c0fc; loaded metadata byte+5 controls SDK player. Incoming source C omits second parameter but actual register use proves it. Default player>=16 is retained by returning-1 while ownership is recorded; values<16 are replaced by rotating player1..15. Names distinguish game archive slot, sequence entry and SDK sequence-player ID.

Exact rows and per-symbol summaries are in sound_extra_01_out.tsv.

## Stream implementation, resource and ownership evidence

Read every C body at02020080,02020154,020201c0,020201e8,02020288,02020760,020207b4,020207d0,02020818,020208d8,02020900,02020928,02020984,02020ae4,02020b00,02020b14,02020b68,02020f90,02020fac,02021018,02021034; also AudioStream_FadeVolumePercent/UpdateVolumeFade/GetVolumePercent/IsActive and EventAudio_PlayStream. The latter formats gBgmStreamPathFmt and calls02020b68.

Actual ROM FNT/FAT was decoded read-only from build/ffta2_usa.nds. sound_extra_01_resources.tsv records all19 real filesystem entries and header bytes. Sixteen stream files strm/bgm18.bin through bgm53.bin (selected IDs, not contiguous) all begin RIFF plus IMA-space at+8. Example bgm18 file offset0x542fc00, size2265644; first16 bytes524946462c922200494d4120d87f0000. It is a custom IMA container, not a claim of a standard WAV chunk layout. Packed common SDAT content is inside master/pc.bin, so actual SDAT resource bytes were not extracted in this pass.

IMA identity is grounded in literal IMA header, code and table bytes. At0211964c the16s32 entries are(-1,-1,-1,-1,2,4,6,8) repeated. At0211968c the89s32 values equal the IMA step table multiplied256:1792,2048,...,8388352 (7*256 through32767*256).02020080 consumes the high nibble first, reconstructs signed step/8 plus bit-weighted differences, clamps predictor[-0x800000,0x7fff00], clamps index[0,88], outputs(pred+0x80)/256 and updates both state words.02020154 is unconditionally stereo: four128-byte blocks for each channel produce1024 samples per output. No mono support is claimed.

Buffer layout:0x3480-byte allocation at data_02127790. Compressed input starts+0; output rings at+0x480/+0xc80 and+0x1480/+0x1c80, each half0x800 bytes. Temporary decoded1024-sample outputs at+0x2480 and+0x2c80. data_02127780 feeds first decoder output+0x2c80 and data_02127778 feeds second+0x2480. Refill maps+0x2480 to ring+0x480 (hardware channel1), and+0x2c80 to ring+0x1480 (channel0). No left/right global names are proposed without independent primary proof of the packed channel pan argument. data_02127770/68 are the corresponding loop snapshots.

Pause is proved as an acknowledged protocol, not guessed from setter shape.02020f90 requests0->1. Worker02020760 calls02020fac after refill only if state1;02020fac waits until half index0, issues SND_StopTimer(3,0,1,0), flushes/waits, then state2. Query02021018 tests2; resume02021034 issues the matching SND_StartTimer and resets0. Higher-level02113ca8 requests and02113ce0 waits;02113c70 resumes. No channel file/state teardown occurs during pause.

Drain protocol is separate:02020b00 sets byte021277e6 to3.02020288 fills both selected ring halves with zeros while the byte is nonzero, decrementing only while>1.02020ae4 recognizes1. EventScript_UpdateTask handles status0x26 by waiting for completion then02020b14 stop/close;0209cfb4 requests this protocol only when stream active. Thus DrainComplete is narrower than playback stopped.

Thread ownership:02020818 passes02127838 to OS_CreateThread(entry02020760) and OS_WakeupThreadDirect.021277f0..02127838 is the complete0x48-byte FSFile.02020900 calls0201e408 on the stream thread: inspected primitive sets target+0x64 runnable1, current+0x64 sleeping0 and invokes OS_RescheduleThread; file-read worker0201f850 calls this while yielding for stream refill.020208d8 instead invokes OS_WakeupThreadDirect. Guard02127764 is set1 after initialization.02127cf8 is passed as stack TOP, but is also another subsystem symbol, so it is deliberately not proposed as a stack array name.

Standalone byte globals are independent config labels at021277e5/e6/e7: pause, drain and active.02127790 and021277d0 each own a pointer to separately allocated whole buffers, not an interior view of another game record. Volume globals021277b4 and021277a4 are whole standalone words; current and target units are SDK0..127 scaled10000.

Fade-out completion checked beyond its setter:0201b63c advances sequence+0x1c interpolation via0201d5ec, converts interpolated value into sequence attenuation, and when sequence state2 and interpolation complete calls0201ba20 to stop the sequence. This proves020425a8 both fades volume toward0 and eventually stops.

## Common bank evidence

Read020a28c8,020a2918,020a2a14,020a2a64,020a2b30,020a2b54,020a2b78,020a2ba0 and existing Sound_PlayMenuEffect/BattleEffect. Actual ARM9 strings at0211d0a4,0211d0b0,0211d0c0,0211d0cc decode menu_common,battle_common,menu_ext,menu_hensei. gSoundCommonSdatPathFmt is verified sound/common/%s.sdat.020a2918 supplies them to020a28c8 and writes players into table0212f29c[0..3].0212f29c..0212f2ac is exactly four pointers; broader anonymous struct declarations based at0212f27c are overlapping draft views and are not being renamed as sound ownership. MenuHensei preserves the actual resource name without speculative translation. Start wrappers accept sequence-entry IDs, not bank IDs.

## Completion check

All proposed roles confirmed from definitions plus actual call-chain/resource evidence; current row count60. Two initially considered left/right decoder-state names were withheld because packed argument semantics were not independently proved; no accepted-risk guess is used. Concrete remaining leads are in sound_extra_01_unresolved.tsv. Final duplicate/existence validation is recorded separately.

## Per-row source references

### func_02041e88 → SndPlayer_InitSystem

Zeros all11 player records and SDK-player ownership slots; initializes sound SDK and allocates0x59800 bytes partitioned among archive slots.

References: `src/main/func_02041e88.c:21`, `src/main/func_0201d8b4.c:47`.

### func_02041fa4 → SndPlayer_UpdateSystem

Updates active slot volume interpolation and sends changed0..127 handle volume; then runs SDK sound main and command flush.

References: `src/main/func_02041fa4.c:28`, `src/main/func_0201f1d8.c:7`.

### func_02042058 → SndPlayer_ResetVolume

Returns indexed0xc4-byte player after setting full volume, zero fade countdown and zero previously applied volume.

References: `src/main/func_02042058.c:13`, `src/main/func_020425c8.c:31`, `src/main/func_020425c8.c:33`, `src/main/func_020425c8.c:34`, `src/main/func_02042080.c:36`.

### func_02042080 → SndPlayer_LoadFileEntry

Initializes indexed game slot from FileEntry, allocates special owned archive buffers for slots6/8, starts read and initializes the4-byte sequence handle.

References: `src/main/func_020421f4.c:36`, `src/main/func_0204222c.c:36`, `src/main/func_02042080.c:31`.

### func_020421f4 → SndPlayer_LoadArchive

Opens supplied SDAT path and rejects zero-sized file, then passes FileEntry and game slot index to02042080.

References: `src/main/func_020f9bec.c:22`, `src/main/func_020421f4.c:29`, `src/main/func_020a28c8.c:12`, `src/main/func_020424ec.c:39`.

### func_0204222c → SndPlayer_LoadPackedArchive

Opens indexed event MIDI/SE archive member with FileEntry_OpenPacked then delegates valid file entry and game slot index to02042080.

References: `src/main/EventAudio_LoadMidi.c:12`, `src/main/func_020ec878.c:18`, `src/main/EventScript_OpLoadSoundEffects.c:15`, `src/main/func_0204222c.c:29`.

### func_02042268 → SndPlayer_FinishArchiveLoad

Polls pending file read; closes completed FileEntry, initializes SDAT view from loaded buffer, initializes archive player settings and handle; returns1 when ready.

References: `src/ov015/StaffRoll_StateStep.c:54`, `src/ov009/func_ov009_02133684.c:118`, `src/ov011/func_ov011_02143350.c:159`, `src/ov010/func_ov010_0213400c.c:149`, `src/main/func_020f8edc.c:152`, `src/main/EventScript_UpdateTask.c:106`, `src/main/func_02042268.c:30`, `src/main/func_020d9e64.c:17`, `src/main/func_020ec878.c:23`, `src/main/func_0203869c.c:25`, `src/main/func_020a2a14.c:10`, `src/main/func_02023fac.c:87`, `src/main/func_020e3a78.c:127`, `src/ov004/func_ov004_0213bf1c.c:98`, `src/ov004/func_ov004_0213bf1c.c:213`, `src/ov003/func_ov003_02136da8.c:14`, `src/ov003/WorldMap_Init.c:373`, `src/ov003/func_ov003_02139d40.c:29`, `src/ov005/func_ov005_02137bdc.c:133`, `src/ov005/func_ov005_02137bdc.c:141`.

### func_020422c4 → SndPlayer_SelectSequencePlayer

Reads archive0 sequence-entry metadata via0201c0fc with incoming entry ID preserved inr1; records owner game slot and selects sequence player1..15 round-robin when metadata player<16.

References: `src/main/func_020422c4.c:28`, `src/main/SndPlayer_Start.c:37`.

### func_02042350 → SndPlayer_StopOwnedSequences

For SDK sequence-player indices1..31 owned by supplied game slot, stops every associated sequence through0201b468 and clears owner to-1.

References: `src/main/func_02042350.c:27`, `src/main/func_020423a0.c:41`.

### func_020423a0 → SndPlayer_UnloadArchive

Stops player and owned sequences, releases handle, waits for sound commands, closes pending FileEntry, clears reserved active slots and frees only owned archive payload.

References: `src/ov015/StaffRoll_StateStep.c:63`, `src/ov009/func_ov009_021339fc.c:56`, `src/ov011/func_ov011_02143350.c:201`, `src/ov010/func_ov010_02134704.c:65`, `src/main/func_020f9c7c.c:8`, `src/main/func_020e3eec.c:75`, `src/main/func_020ec9b0.c:7`, `src/main/func_02028198.c:28`, `src/main/func_020a2a64.c:10`, `src/main/func_020d9f34.c:9`, `src/main/EventAudio_UnloadPlayer.c:11`, `src/main/func_02028278.c:29`, `src/main/func_02042630.c:28`, `src/main/func_020423a0.c:35`, `src/ov003/func_ov003_02136d40.c:13`.

### func_020424ec → SndPlayer_LoadArchiveAuto

Searches inactive game slots2..5 then calls path loader020421f4; if all four occupied selects fallback slot6 with its owned archive allocation.

References: `src/main/func_020d9e64.c:12`, `src/main/func_020280a0.c:39`, `src/main/func_020a28c8.c:10`, `src/main/func_020424ec.c:27`.

### func_02042588 → SndPlayer_Stop

Zeros current/previous volume and fade countdown and tail-calls handle stop withr1=0; ROM disassembly confirms immediate stop argument.

References: `src/ov010/TitleOverlayRuntime.c:1232`, `src/main/func_02042588.c:26`, `src/main/func_020423a0.c:39`, `src/main/EventAudio_StopPlayer.c:9`, `src/ov004/func_ov004_0213bf1c.c:187`.

### func_020425a8 → SndPlayer_FadeOutAndStop

Zeros cached volume/fade state but preserves suppliedr1 for handle stop;0201b894 uses nonzero duration to initialize interpolation toward zero and marks releasing sequence.

References: `src/main/func_020f8edc.c:171`, `src/main/func_020425a8.c:26`.

### func_020425c8 → SndPlayer_CopyArchiveView

Resets destination slot, copies only0x94-byte SDAT archive view from source slot, initializes independent handle and active flag; no payload buffer ownership copied.

References: `src/main/EventScript_UpdateTask.c:108`, `src/main/func_020425c8.c:29`.

### func_02042630 → SndPlayer_ReleaseArchiveView

Delegates to archive unload; EventAudio auxiliary SE slot created by020425c8 is released through this wrapper.

References: `src/main/EventAudio_UnloadPlayer.c:16`, `src/main/func_02042630.c:26`.

### data_02128fb4 → gSndSequencePlayerCursor

020422c4 increments modulo15 and maps result+1 to rotating SDK sequence-player IDs1..15.

References: `src/main/func_020422c4.c:41`, `src/main/func_020422c4.c:43`.

### data_02128fb8 → gSndSequencePlayerOwners

32s32 entries initialized-1 by02041e88;020422c4 stores game slot index by SDK sequence player;02042350 stops and clears owners1..31.

References: `src/main/func_02042350.c:32`, `src/main/func_02042350.c:34`, `src/main/func_020422c4.c:38`, `src/main/func_020422c4.c:44`, `src/main/func_02041e88.c:29`.

### data_02129038 → gSndArchiveBuffer

02041e88 stores0x59800-byte heap allocation whose partitions back archive buffers for player slots0..5,7,9.

References: `src/main/func_02041e88.c:35`.

### func_02020080 → AudioStream_DecodeImaSamples

Decodes high-nibble-first IMA samples using the actual16-entry index and89-entry step tables; clamps index0..88 and24-bit predictor, emits roundeds16 and saves predictor/index.

References: `src/main/func_02020080.c:7`, `src/main/func_02020154.c:10`, `src/main/func_02020154.c:12`.

### func_02020154 → AudioStream_DecodeStereoImaChunk

Calls IMA decoder four times per channel for256 samples each, alternating128-byte compressed left/right blocks into separate1024-sample buffers.

References: `src/main/func_02020154.c:5`, `src/main/func_020201e8.c:28`.

### func_020201c0 → AudioStream_ResetImaStates

Zeros the two8-byte predictor/index states used by both stereo decoders; called at file start, loop rewind and EOF restart.

References: `src/main/func_02020288.c:92`, `src/main/func_020201c0.c:6`, `src/main/func_02020b68.c:83`.

### func_020201e8 → AudioStream_ReadDecodeChunk

Reads at most configured compressed-block bytes into stream buffer, terminates on read failure, decodes stereo chunk and subtracts read bytes from remaining payload.

References: `src/main/func_02020288.c:125`, `src/main/func_02020288.c:157`, `src/main/func_02020288.c:195`, `src/main/func_020201e8.c:14`.

### func_02020288 → AudioStream_RefillBuffer

Fills selected half of both stereo PCM ring buffers; handles drain silence, EOF seeks, saved IMA loop states and partial loop chunks.

References: `src/main/func_02020760.c:18`, `src/main/func_02020288.c:52`, `src/main/func_02020b68.c:89`, `src/main/func_02020b68.c:90`.

### func_02020760 → AudioStream_ThreadMain

Infinite stream worker: refills on alarm buffer change, services pending pause after refill, updates volume fade, then yields through0201e204.

References: `src/main/func_02020760.c:12`, `src/main/func_02020818.c:27`.

### func_020207b4 → AudioStream_OnBufferAlarm

Alarm callback installed by02020b68; toggles active ring-buffer half modulo2 to request the next refill.

References: `src/main/func_020207b4.c:5`, `src/main/func_02020b68.c:95`.

### func_020207d0 → AudioStream_AllocBuffers

Allocates0x3480-byte compressed/PCM workspace and0x4c-byte stream header storage from heap1.

References: `src/main/func_020207d0.c:8`, `src/main/func_02020818.c:25`.

### func_02020818 → AudioStream_Init

Initializes FSFile, allocates buffers, creates and wakes stream worker thread with0x400-byte stack, sets full fixed-point volume and initialization flag.

References: `src/main/main.c:33`, `src/main/func_02020818.c:20`.

### func_020208d8 → AudioStream_WakeThread

When stream initialization flag is set, wakes actual OSThread created by02020818; called by file-read completion scheduling path.

References: `src/main/func_020208d8.c:7`, `src/main/func_0201e1b8.c:19`.

### func_02020900 → AudioStream_YieldToThread

When initialized, passes stream OSThread to0201e408, which marks target runnable, marks current thread sleeping and reschedules; invoked inside file-reader worker.

References: `src/main/func_0201f850.c:66`, `src/main/func_02020900.c:7`.

### func_02020928 → AudioStream_StopAndCloseFile

Stops stereo channel/alarm timers, submits paired channel-release command02009c10, clears active flag and closes stream FSFile if its open flag is set.

References: `src/main/func_02020928.c:10`, `src/main/func_02020b14.c:21`, `src/main/func_02020b68.c:58`.

### func_02020984 → AudioStream_ReadHeader

Reads16-byte RIFF/IMA header plus12-byte marker header and count*8 marker records, derives payload bytes and start/end sample positions.

References: `src/main/func_02020984.c:35`, `src/main/func_02020b68.c:82`.

### func_02020ae4 → AudioStream_IsDrainComplete

Returns drain countdown==1; request sets3, refill emits silence and decrements3->2->1, then callers stop/close stream.

References: `src/main/func_0210099c.c:44`, `src/main/func_020dcb84.c:86`, `src/main/EventScript_UpdateTask.c:116`, `src/main/func_02020ae4.c:5`, `src/main/func_02089bcc.c:66`.

### func_02020b00 → AudioStream_RequestDrain

Sets drain countdown3; next two stereo refills are silent before countdown1 acknowledges drained buffers.

References: `src/main/func_0210099c.c:40`, `src/main/func_020dcb84.c:82`, `src/main/func_0209cfb4.c:7`, `src/main/func_02089bcc.c:64`, `src/main/func_02020b00.c:5`.

### func_02020b14 → AudioStream_Stop

If active, drains outstanding sound replies, stops timer and closes file through02020928, flushes and waits until stop command completes.

References: `src/main/func_0210099c.c:47`, `src/main/func_020dcb84.c:87`, `src/main/EventScript_UpdateTask.c:117`, `src/main/func_02020b14.c:10`, `src/main/func_02089bcc.c:69`.

### func_02020b68 → AudioStream_PlayFile

Stops prior playback, opens supplied actual strm/bgm*.bin path, reads RIFF/IMA header, resets decoder/ring state, fills stereo halves and starts channels0/1 plus refill alarm.

References: `src/main/EventAudio_PlayStream.c:13`, `src/main/func_02020b68.c:44`.

### func_02020f90 → AudioStream_RequestPause

Changes running pause state0 to pending1; worker02020760 applies pause after a buffer refill via02020fac.

References: `src/main/func_02020f90.c:5`, `src/main/func_02113ca8.c:9`.

### func_02020fac → AudioStream_ProcessPause

At ring half0, drains sound replies and stops channel/alarm timers, flushes/waits for completion and sets paused state2.

References: `src/main/func_02020fac.c:11`, `src/main/func_02020760.c:21`.

### func_02021018 → AudioStream_IsPaused

Returns pause state==2;02113ce0 polls this after requesting stream pause through02113ca8.

References: `src/main/func_02021018.c:5`, `src/main/func_02113ce0.c:10`.

### func_02021034 → AudioStream_Resume

Drains sound replies, restarts same stereo channel/alarm timers, flushes and resets pause state0;02113c70 calls this to resume active audio.

References: `src/main/func_02021034.c:8`, `src/main/func_02113c70.c:9`.

### func_020a28c8 → Sound_LoadCommonArchive

Formats verified sound/common/%s.sdat path; chooses an automatically free archive slot for bank-kind3 or specified game player slot otherwise.

References: `src/main/func_020a2918.c:11`, `src/main/func_020a2918.c:41`, `src/main/func_020a28c8.c:6`.

### func_020a2918 → Sound_LoadCommonBanks

Loads menu_common,battle_common,menu_ext,menu_hensei SDAT views selected by mask, storing four players and respecting mutual exclusion of battle/menu_ext banks.

References: `src/main/func_020a2a08.c:4`, `src/main/func_020a2918.c:6`.

### func_020a2a14 → Sound_FinishCommonBankLoads

For selected bits0..3 and nonnull common-player pointers, polls02042268 and returns0 until every requested archive is initialized.

References: `src/ov015/StaffRoll_StateStep.c:69`, `src/ov008/func_ov008_02134fe0.c:167`, `src/ov011/func_ov011_02143350.c:123`, `src/ov011/func_ov011_02143350.c:216`, `src/main/EventScript_UpdateTask.c:125`, `src/main/EventScript_UpdateTask.c:245`, `src/main/EventScript_UpdateTask.c:277`, `src/main/func_02088b58.c:117`, `src/main/func_020ec878.c:36`, `src/main/func_020a2a14.c:4`, `src/main/func_02088a1c.c:12`, `src/main/func_020f8cd8.c:5`, `src/main/func_020f8cd8.c:6`, `src/main/func_020e3a78.c:87`, `src/main/func_020e3a78.c:130`, `src/ov004/func_ov004_02136d70.c:103`, `src/ov002/Setup_SequenceStep.c:98`.

### func_020a2a64 → Sound_UnloadCommonBanks

For selected common-bank mask bits, unloads corresponding player archive and clears that pointer in four-entry table.

References: `src/ov015/StaffRoll_StateStep.c:43`, `src/ov008/func_ov008_02134fe0.c:493`, `src/ov011/func_ov011_02143350.c:212`, `src/main/func_020e3eec.c:78`, `src/main/func_020f8c7c.c:9`, `src/main/func_02088b58.c:109`, `src/main/func_020a2a64.c:4`, `src/main/func_0208891c.c:13`, `src/main/func_020ec878.c:17`, `src/main/EventScript_OpLoadMidi.c:21`, `src/main/func_020e40bc.c:288`, `src/main/EventScript_OpLoadSoundEffects.c:14`, `src/ov004/func_ov004_021377fc.c:47`, `src/ov002/Setup_SequenceStep.c:93`.

### func_020a2b30 → Sound_PlayMenuExtEffect

Starts supplied sequence entry on common-bank table[2], loaded by020a2918 from literal menu_ext into same slot+0x28.

References: `src/ov008/func_ov008_02137bdc.c:146`, `src/ov008/func_ov008_02136ec0.c:331`, `src/ov008/func_ov008_02134fe0.c:412`, `src/ov010/TitleOverlayRuntime.c:1106`, `src/main/func_02108e84.c:717`, `src/main/func_020dbac8.c:230`, `src/main/func_020fd1ec.c:60`, `src/main/func_020e55f8.c:259`, `src/main/func_020a2b30.c:4`, `src/main/func_020fce0c.c:68`, `src/ov004/Auction_PlaySound.c:10`, `src/ov003/WorldMap_PlaySound.c:7`, `src/ov005/func_ov005_021330dc.c:10`.

### func_020a2b54 → Sound_PlayMenuHenseiEffect

Starts supplied sequence entry on common-bank table[3], loaded by020a2918 from literal menu_hensei into slot+0x2c; preserves resource acronym.

References: `src/ov007/func_ov007_021383fc.c:286`, `src/ov008/func_ov008_02137bdc.c:81`, `src/ov008/func_ov008_02137bdc.c:87`, `src/ov011/func_ov011_02139740.c:94`, `src/ov011/func_ov011_02139740.c:135`, `src/ov011/func_ov011_0214158c.c:618`, `src/ov011/func_ov011_02135068.c:70`, `src/ov011/func_ov011_0213b65c.c:54`, `src/ov011/func_ov011_02137e28.c:61`, `src/ov011/func_ov011_021339c4.c:10`, `src/ov011/func_ov011_02140ab4.c:93`, `src/ov011/func_ov011_02136310.c:63`, `src/ov011/func_ov011_0213518c.c:48`, `src/ov011/func_ov011_0213518c.c:62`, `src/ov011/func_ov011_02137fb0.c:79`, `src/ov011/func_ov011_02138fa0.c:64`, `src/ov011/func_ov011_021394a0.c:89`, `src/main/func_020e55f8.c:260`, `src/main/func_020a2b54.c:4`, `src/ov004/Auction_PlaySound.c:12`, `src/ov005/func_ov005_021330dc.c:12`.

### func_020a2b78 → Sound_SetMenuEffectVolumePercent

Applies SndPlayer_FadeVolume with duration0 and supplied percentage to menu_common player also used by Sound_PlayMenuEffect.

References: `src/main/func_02027fb8.c:21`, `src/main/func_0203869c.c:36`, `src/main/func_020a2b78.c:4`.

### func_020a2ba0 → Sound_SetBattleEffectVolumePercent

Applies SndPlayer_FadeVolume with duration0 and supplied percentage to battle_common player also used by Sound_PlayBattleEffect.

References: `src/main/func_020a2ba0.c:4`, `src/main/func_02027fb8.c:20`, `src/main/func_0203869c.c:31`, `src/main/func_0203869c.c:48`.

### data_021277f0 → gAudioStreamFile

Whole0x48-byte FSFile record before OSThread; FS_InitFile/Open/Read/Seek/Close all target this record in stream engine.

References: `src/main/func_02020928.c:17`, `src/main/func_02020928.c:19`, `src/main/func_02020288.c:88`, `src/main/func_02020288.c:111`, `src/main/func_02020288.c:152`, `src/main/func_02020984.c:43`, `src/main/func_02020984.c:44`, `src/main/func_02020984.c:45`, `src/main/func_020201e8.c:23`, `src/main/func_02020818.c:24`, `src/main/func_02020b68.c:20`, `src/main/func_02020b68.c:64`, `src/main/func_02020b68.c:79`, `src/main/func_02020b68.c:81`.

### data_02127838 → gAudioStreamThread

Actual OSThread passed to OS_CreateThread/OS_WakeupThreadDirect and scheduling primitive; entry02020760 services stream refills.

References: `src/main/func_020208d8.c:12`, `src/main/func_02020900.c:12`, `src/main/func_02020818.c:27`, `src/main/func_02020818.c:28`.

### data_02127790 → gAudioStreamBuffer

Pointer to0x3480-byte allocation; contains compressed data and four PCM ring halves plus two decoder-output blocks, exclusively used by audio stream engine.

References: `src/main/func_020207d0.c:10`, `src/main/func_02020288.c:70`, `src/main/func_02020288.c:71`, `src/main/func_02020288.c:73`, `src/main/func_02020288.c:74`, `src/main/func_02020288.c:84`, `src/main/func_02020288.c:86`, `src/main/func_020201e8.c:23`, `src/main/func_020201e8.c:28`, `src/main/func_02020b68.c:92`, `src/main/func_02020b68.c:93`.

### data_021277d0 → gAudioStreamHeader

Pointer to0x4c-byte allocated stream header/marker storage;02020984 loads it and02020288 reads mode/count/loop metadata.

References: `src/main/func_020207d0.c:11`, `src/main/func_02020288.c:88`, `src/main/func_02020288.c:91`, `src/main/func_02020288.c:98`, `src/main/func_02020288.c:127`, `src/main/func_02020984.c:44`, `src/main/func_02020984.c:45`, `src/main/func_02020984.c:46`, `src/main/func_02020984.c:61`.

### data_021277e5 → gAudioStreamPauseState

Entire standalone byte:0 running,1 request pending,2 timer-stop acknowledged; used only by stream pause/resume worker and query.

References: `src/main/func_02021018.c:7`, `src/main/func_02020f90.c:7`, `src/main/func_02020f90.c:8`, `src/main/func_02020fac.c:26`, `src/main/func_02021034.c:16`, `src/main/func_02020760.c:20`, `src/main/func_02020818.c:22`, `src/main/func_02020b68.c:94`.

### data_021277e6 → gAudioStreamDrainCountdown

Entire standalone byte: request3, silent refill decrements3->2->1, and completion query tests1 before stop.

References: `src/main/func_02020ae4.c:7`, `src/main/func_02020288.c:76`, `src/main/func_02020288.c:79`, `src/main/func_02020288.c:80`, `src/main/func_02020b00.c:7`, `src/main/func_02020b68.c:66`.

### data_021277e7 → gAudioStreamActive

Entire standalone byte set1 when file playback configures channels, cleared by StopAndCloseFile; AudioStream_IsActive returns nonzero test.

References: `src/main/func_02020928.c:16`, `src/main/func_02020288.c:66`, `src/main/func_02020b14.c:15`, `src/main/AudioStream_UpdateVolumeFade.c:19`, `src/main/AudioStream_IsActive.c:7`, `src/main/func_02020818.c:23`, `src/main/func_02020b68.c:57`, `src/main/func_02020b68.c:88`.

### data_021277b4 → gAudioStreamVolume

Whole standalone current-volume word in units1/10000 of SDK volume; getter converts to percent, fade setter clamps0..1270000 and updater applies value/10000 to stereo channels.

References: `src/main/AudioStream_FadeVolumePercent.c:22`, `src/main/AudioStream_FadeVolumePercent.c:25`, `src/main/AudioStream_GetVolumePercent.c:7`, `src/main/AudioStream_UpdateVolumeFade.c:28`, `src/main/AudioStream_UpdateVolumeFade.c:30`, `src/main/AudioStream_UpdateVolumeFade.c:33`, `src/main/AudioStream_UpdateVolumeFade.c:36`, `src/main/AudioStream_UpdateVolumeFade.c:40`, `src/main/func_02020818.c:29`, `src/main/func_02020b68.c:67`.

### data_021277a4 → gAudioStreamFadeTargetVolume

Whole standalone volume target word initialized by AudioStream_FadeVolumePercent and copied/interpolated into current volume by AudioStream_UpdateVolumeFade.

References: `src/main/AudioStream_FadeVolumePercent.c:23`, `src/main/AudioStream_UpdateVolumeFade.c:28`, `src/main/AudioStream_UpdateVolumeFade.c:30`.

### data_0211964c → gAudioStreamImaIndexTable

Actual16s32 values -1,-1,-1,-1,2,4,6,8 repeated for sign bit; only IMA decoder uses nibble-index delta table.

References: `src/main/func_02020080.c:21`.

### data_0211968c → gAudioStreamImaStepTable

Actual89s32 IMA steps scaled256, from7*256 through32767*256;02020080 clamps index0..88 and uses these to reconstruct predictor delta.

References: `src/main/func_02020080.c:22`, `src/main/func_02020080.c:62`.

### data_0212f29c → gCommonSoundPlayers

Whole four-pointer table at0212f29c..0212f2ac used by masked common SDAT load/poll/unload; element0 menu_common,1 battle_common,2 menu_ext,3 menu_hensei.

References: `src/main/func_020a2aac.c:8`, `src/main/func_020a2a64.c:9`, `src/main/func_020a2a64.c:10`, `src/main/func_020a2a64.c:11`, `src/main/func_020a2a14.c:9`, `src/main/func_020a2a14.c:10`, `src/main/func_020a2918.c:38`, `src/main/func_020a2918.c:41`.

### data_02127764 → gAudioStreamInitialized

Standaloneword set1 by02020818 after thread creation; guards worker wake and file-reader yield-to-stream scheduling wrappers.

References: `src/main/func_020208d8.c:9`, `src/main/func_02020900.c:9`, `src/main/func_02020818.c:32`.

Final validation:60 rows,44functions/16globals, all symbols exist, zero duplicate old or new names against34 completed/queued out/verified TSVs plus tools/renames.txt. Strict audit includes drop/unresolved statuses too;0 overlaps. No production edits or build commands were run.

## SDK global state

# SDK mutable state pass 01

56 new names, all actual model.kind `bss`. No ROM bytes were read or interpreted for this pass. Every configured `Sym.size` is zero; the extents below come from actual typed accesses, explicit lengths and SDK definitions, not a fabricated configured size. `data` in the output is rename.py's category, not a claim that these objects occupy the ROM data section.

## Investigation protocol

Using the exoskeleton skill. SCAN known: source is already matching and the parent requested read-only mutable SDK state research. Assumed: some anonymous labels behind named APIs represent grouped translation-unit storage or aliases, rather than independent scalars. Verification: load actual symbols with match.load_symbols; compare every accessed offset and stride against ARM9 SDK definitions; inspect initialization and readers/writers across source views. Confidence began medium. VERIFIED: all 56 labels exist, are still anonymous, and have BSS kind; grouped and aliased layouts below explain every named role. Unresolved ownership or unhelpful middle-array aliases remain outside the accepted list. Completion check: no unverified role assumptions in accepted names; unresolved leads preserved separately. No source/config/docs/tools edits, git mutations, builds or subagents.

Primary implementation source is the ntrtwl-NitroSDK source repository linked per symbol. Downloaded copies under sdk_state_01_reference retain exact reviewed definitions. This does not assume its overall version is the game's SDK version: the selected ARM9, final-ROM and SDK_THREAD_INFINITY layouts are checked against actual local instruction-level behavior. ARM7-only extra VBlank callback entry is excluded; ARM9 has eight IRQ callback records. Thread context is 0x64 bytes and infinity OSThread is 0xc0; ThreadInfo is 16 bytes with current at4. The non-infinity ThreadInfo variant would place current at8 and is explicitly rejected by the local accesses.

## Group and alias ownership

- GX state: known gGXState at e8e4 contains a 26-byte GX_VRAMCnt_ of thirteen u16 members, ending e8fe with alignment before e900. Proposed labels are exact fields listed in gxstate.h, not adjacent-bank guesses. e8ea ARM7 bank has no source alias in this set.
- GX 2D loader e900-e91c: seven u32 words at offsets0/subBG bank,4/OBJ LCDC base,8/OBJ bank,c/BG LCDC bias,10/BG LCDC base,14/BG bank,18/subOBJ bank. Every field appears in corresponding Begin/Load/End functions. GX 3D loader e91c-e93c: eight words0/clear-image bank,4/texture first LCDC block,8/palette LCDC block,c/palette bank,10/clear-image LCDC base,14/texture bank,18/texture second LCDC block,1c/first-block byte size. These are whole loader states, not first-member names.
- IRQ callback table e93c-e99c: eight 12-byte records; timer alias e96c equals base+4*12 and covers four remaining records. The SDK definition places argument at8 and enable at4, exactly as local OSi_EnterTimerCallback.
- Thread unit e9a4-ec20: offsets0/system switch callback,4/scheduler nesting,8/current-field pointer,c/initialized,1c/destructor stack,20/thread-ID count,24/ThreadInfo,34/idle thread,f4/launcher thread,1b4/idle stack. ThreadInfo aliases e9c8+4=e9cc current; e9ac is pointer-to-current, a different object. Idle/launcher records are each c0 bytes; idle stack starts eb58 and ends ec20, since OS_CreateThread receives high ec20 and lengthc8. ec20 is a one-past stack boundary in that call and is also the next arena unit's real base; it is not an idle-stack object alias.
- Arena unit ec20-ec28: initialized BOOL then main-ex arena-enabled BOOL, proven by init, getters and disable setter. ec28-ec4c is nine pointers, matching OS_ARENA_MAX=9 and actual heap-info models read before interpretation.
- Exception unit ec4c-ecf8: debugger handler at0,user arg at4,user callback at8,SDK OSi_ExceptionHookStack[8] atc,OSiExContext at2c. Context stores extend to+7c and its SDK size is80, ending at ecf8. All proposed interior aliases have explicit load/store/callback relations. The scratch stack has no independent existing label; no new symbol is added.
- Timer unit ecf8 holds the u16 reserved mask. Tick unit ecfc-ed0c contains use/reset/counter; alarm unit ed0c-ed18 contains use/head/tail; VAlarm unit ed18-ed2c contains use/frame/previous scanline/head/tail. None is renamed as just its first enable flag. The VAlarm initializer is currently its only source reference, so this proposal describes that observed grouped state, not unobserved runtime queue usage.
- VRAM ownership ed30 bitmap and ed34 nine-u16 bank-lock table are separate objects. The last owner word ends ed46 and is followed by alignment before ed48.
- Sound shared-work buffer ede0-f060 is280 bytes, as explicit init flush and SNDSharedWork layout show. Command pool f060-20860 is256*24=1800 bytes. The last command alias20848 is pool+255*24 and its next pointer is cleared; the middle alias1fd80 is deliberately withheld. Sound alarm records20860-208c0 are eight*12. The shared-work pointer208c0 is a different four-byte global from the backing buffer. PXI's initialization u16 at208c4 is separate from its already-named32-callback table208c8-20948.
- FS archive unit20948-20958 is the list-head pointer followed by current_dir_pos (12 bytes). FS_RegisterArchiveName's misleading local field `tail` at+4 is actually currentDir.arc, proved by full primary implementation and FSi_FindPath's FSDirPos model. Consequently base20948 is named for the whole archive state, not list head alone. ROM control2095c-20974 contains lock ID,DMA,ARM9 region,ARM7 region; each region alias is eight bytes. ROM archive20974-209d0 is precisely5c bytes, independently proved by FS_InitArchive's fill length and FSArchive definition.
- Touch unit209d0-20a0c is init guard+SDK tpState, 60 bytes. Its calibrated-data subrecord209ec is exactly+1c, six signed words with roles verified by calibration setter and inverse coordinate conversion. It is separate from game-level gTouch.
- PM unit20a0c-20a74 is104 bytes: init u16,alignment; sync at4,sleep-end at8,pre-list atc,LCD count at10,post-list at14,work at18 (lock/callback/arg/work pointer),mutex at28 (24-byte infinity-thread OSMutex),five PMData16 records at40 (8 bytes each: u16 flag plus alignment plus pointer). All proposed aliases are exact members. The register-buffer pointer alias20a50 is a strided member view, not a second contiguous table, and is withheld.

## Per-symbol evidence

### data_0211e8e6 -> gGxBgVramBanks

- Actual model: module=main, addr=0x0211e8e6, kind=bss, configured size=0.
- Role: BSS exact u16 interior alias of gGXState.vramCnt.bg at +2; gxstate.h declares 13 u16 members; corresponding GX disable/reset wrapper passes this field to shared bank helper. Not a standalone state record.
- Local source views: `src/main/GX_DisableBankForBG.c:2`, `src/main/GX_DisableBankForBG.c:5`.
- Primary definitions: [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h), [gx_vramcnt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c).

### data_0211e8e8 -> gGxObjVramBanks

- Actual model: module=main, addr=0x0211e8e8, kind=bss, configured size=0.
- Role: BSS exact u16 interior alias of gGXState.vramCnt.obj at +4; gxstate.h declares 13 u16 members; corresponding GX disable/reset wrapper passes this field to shared bank helper. Not a standalone state record.
- Local source views: `src/main/GX_DisableBankForOBJ.c:2`, `src/main/GX_DisableBankForOBJ.c:5`.
- Primary definitions: [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h), [gx_vramcnt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c).

### data_0211e8ec -> gGxTextureVramBanks

- Actual model: module=main, addr=0x0211e8ec, kind=bss, configured size=0.
- Role: BSS exact u16 interior alias of gGXState.vramCnt.tex at +8; gxstate.h declares 13 u16 members; corresponding GX disable/reset wrapper passes this field to shared bank helper. Not a standalone state record.
- Local source views: `src/main/GX_ResetBankForTex.c:2`, `src/main/GX_ResetBankForTex.c:5`, `src/main/GX_DisableBankForTex.c:2`, `src/main/GX_DisableBankForTex.c:5`.
- Primary definitions: [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h), [gx_vramcnt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c).

### data_0211e8ee -> gGxTexturePaletteVramBanks

- Actual model: module=main, addr=0x0211e8ee, kind=bss, configured size=0.
- Role: BSS exact u16 interior alias of gGXState.vramCnt.texPltt at +10; gxstate.h declares 13 u16 members; corresponding GX disable/reset wrapper passes this field to shared bank helper. Not a standalone state record.
- Local source views: `src/main/GX_DisableBankForTexPltt.c:2`, `src/main/GX_DisableBankForTexPltt.c:5`, `src/main/GX_ResetBankForTexPltt.c:2`, `src/main/GX_ResetBankForTexPltt.c:5`.
- Primary definitions: [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h), [gx_vramcnt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c).

### data_0211e8f0 -> gGxClearImageVramBanks

- Actual model: module=main, addr=0x0211e8f0, kind=bss, configured size=0.
- Role: BSS exact u16 interior alias of gGXState.vramCnt.clrImg at +12; gxstate.h declares 13 u16 members; corresponding GX disable/reset wrapper passes this field to shared bank helper. Not a standalone state record.
- Local source views: `src/main/GX_DisableBankForClearImage.c:2`, `src/main/GX_DisableBankForClearImage.c:5`, `src/main/GX_ResetBankForClearImage.c:2`, `src/main/GX_ResetBankForClearImage.c:5`.
- Primary definitions: [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h), [gx_vramcnt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c).

### data_0211e8f2 -> gGxBgExtPaletteVramBanks

- Actual model: module=main, addr=0x0211e8f2, kind=bss, configured size=0.
- Role: BSS exact u16 interior alias of gGXState.vramCnt.bgExtPltt at +14; gxstate.h declares 13 u16 members; corresponding GX disable/reset wrapper passes this field to shared bank helper. Not a standalone state record.
- Local source views: `src/main/GX_ResetBankForBGExtPltt.c:2`, `src/main/GX_ResetBankForBGExtPltt.c:6`, `src/main/GX_DisableBankForBGExtPltt.c:2`, `src/main/GX_DisableBankForBGExtPltt.c:6`.
- Primary definitions: [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h), [gx_vramcnt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c).

### data_0211e8f4 -> gGxObjExtPaletteVramBanks

- Actual model: module=main, addr=0x0211e8f4, kind=bss, configured size=0.
- Role: BSS exact u16 interior alias of gGXState.vramCnt.objExtPltt at +16; gxstate.h declares 13 u16 members; corresponding GX disable/reset wrapper passes this field to shared bank helper. Not a standalone state record.
- Local source views: `src/main/GX_ResetBankForOBJExtPltt.c:2`, `src/main/GX_ResetBankForOBJExtPltt.c:6`, `src/main/GX_DisableBankForOBJExtPltt.c:2`, `src/main/GX_DisableBankForOBJExtPltt.c:6`.
- Primary definitions: [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h), [gx_vramcnt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c).

### data_0211e8f6 -> gGxSubBgVramBanks

- Actual model: module=main, addr=0x0211e8f6, kind=bss, configured size=0.
- Role: BSS exact u16 interior alias of gGXState.vramCnt.sub_bg at +18; gxstate.h declares 13 u16 members; corresponding GX disable/reset wrapper passes this field to shared bank helper. Not a standalone state record.
- Local source views: `src/main/GX_ResetBankForSubBG.c:2`, `src/main/GX_ResetBankForSubBG.c:5`, `src/main/GX_DisableBankForSubBG.c:2`, `src/main/GX_DisableBankForSubBG.c:5`.
- Primary definitions: [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h), [gx_vramcnt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c).

### data_0211e8f8 -> gGxSubObjVramBanks

- Actual model: module=main, addr=0x0211e8f8, kind=bss, configured size=0.
- Role: BSS exact u16 interior alias of gGXState.vramCnt.sub_obj at +20; gxstate.h declares 13 u16 members; corresponding GX disable/reset wrapper passes this field to shared bank helper. Not a standalone state record.
- Local source views: `src/main/GX_DisableBankForSubOBJ.c:2`, `src/main/GX_DisableBankForSubOBJ.c:5`, `src/main/GX_ResetBankForSubOBJ.c:2`, `src/main/GX_ResetBankForSubOBJ.c:5`.
- Primary definitions: [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h), [gx_vramcnt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c).

### data_0211e8fa -> gGxSubBgExtPaletteVramBanks

- Actual model: module=main, addr=0x0211e8fa, kind=bss, configured size=0.
- Role: BSS exact u16 interior alias of gGXState.vramCnt.sub_bgExtPltt at +22; gxstate.h declares 13 u16 members; corresponding GX disable/reset wrapper passes this field to shared bank helper. Not a standalone state record.
- Local source views: `src/main/GX_ResetBankForSubBGExtPltt.c:2`, `src/main/GX_ResetBankForSubBGExtPltt.c:6`, `src/main/GX_DisableBankForSubBGExtPltt.c:2`, `src/main/GX_DisableBankForSubBGExtPltt.c:6`.
- Primary definitions: [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h), [gx_vramcnt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c).

### data_0211e8fc -> gGxSubObjExtPaletteVramBanks

- Actual model: module=main, addr=0x0211e8fc, kind=bss, configured size=0.
- Role: BSS exact u16 interior alias of gGXState.vramCnt.sub_objExtPltt at +24; gxstate.h declares 13 u16 members; corresponding GX disable/reset wrapper passes this field to shared bank helper. Not a standalone state record.
- Local source views: `src/main/GX_ResetBankForSubOBJExtPltt.c:2`, `src/main/GX_ResetBankForSubOBJExtPltt.c:6`, `src/main/GX_DisableBankForSubOBJExtPltt.c:2`, `src/main/GX_DisableBankForSubOBJExtPltt.c:6`.
- Primary definitions: [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h), [gx_vramcnt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c).

### data_0211e900 -> gGxExtendedPaletteLoadState

- Actual model: module=main, addr=0x0211e900, kind=bss, configured size=0.
- Role: BSS grouped 28-byte gx_load2d state: sub-BG bank, OBJ LCDC base, OBJ bank, BG LCDC offset, BG LCDC base, BG bank, sub-OBJ bank. All seven words established by Begin/Load/End bodies; not only the first bank.
- Local source views: `src/main/GX_BeginLoadBGExtPltt.c:3`, `src/main/GX_BeginLoadBGExtPltt.c:8`, `src/main/GX_BeginLoadBGExtPltt.c:13`, `src/main/GX_BeginLoadBGExtPltt.c:14`, `src/main/GX_BeginLoadBGExtPltt.c:17`, `src/main/GX_BeginLoadBGExtPltt.c:18`, `src/main/GX_BeginLoadBGExtPltt.c:22`, `src/main/GX_BeginLoadBGExtPltt.c:23`, `src/main/GXS_EndLoadBGExtPltt.c:3`, `src/main/GXS_EndLoadBGExtPltt.c:11`.
- Primary definitions: [gx_load2d.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load2d.c).

### data_0211e91c -> gGxTextureLoadState

- Actual model: module=main, addr=0x0211e91c, kind=bss, configured size=0.
- Role: BSS grouped 32-byte gx_load3d state: clear-image bank, texture block1, palette base, palette bank, clear-image base, texture bank, texture block2, first-block size; established by complete Begin/Load/End families.
- Local source views: `src/main/GX_LoadTex.c:3`, `src/main/GX_LoadTex.c:10`, `src/main/GX_LoadTex.c:13`, `src/main/GX_LoadTex.c:15`, `src/main/GX_LoadTex.c:17`, `src/main/GX_LoadTex.c:22`, `src/main/GX_LoadClearImageColor.c:4`, `src/main/GX_LoadClearImageColor.c:10`, `src/main/GX_EndLoadClearImage.c:4`, `src/main/GX_EndLoadClearImage.c:13`.
- Primary definitions: [gx_load3d.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_load3d.c).

### data_0211e96c -> gOsTimerIrqCallbacks

- Actual model: module=main, addr=0x0211e96c, kind=bss, configured size=0.
- Role: BSS exact alias of OSi_IrqCallbackInfo[4], four timer entries of {callback,enable,arg} stride12 through e99c. OSi_EnterTimerCallback writes callback/arg/enable at offsets0/8/4; SDK os_interrupt.c uses timerNo+4.
- Local source views: `src/main/OSi_EnterTimerCallback.c:4`, `src/main/OSi_EnterTimerCallback.c:9`, `src/main/OSi_EnterTimerCallback.c:10`, `src/main/OSi_EnterTimerCallback.c:12`.
- Primary definitions: [os_interrupt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_interrupt.c), [os_irqTable.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqTable.c).

### data_0211e99c -> gOsIrqStackWarningOffset

- Actual model: module=main, addr=0x0211e99c, kind=bss, configured size=0.
- Role: BSS u32 stored by IRQ-stack warning-offset setter and used to place stack sentinel relative to IRQ stack top; SDK os_interrupt.c OSi_IrqStackWarningOffset.
- Local source views: `src/main/func_020067f8.c:4`, `src/main/func_020067f8.c:8`.
- Primary definitions: [os_interrupt.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_interrupt.c).

### data_0211e9a0 -> gOsLockInitialized

- Actual model: module=main, addr=0x0211e9a0, kind=bss, configured size=0.
- Role: BSS BOOL guards OS_InitLock body: lock-word handshake, lock-ID bitmap initialization and EXMEMCNT setup; exact SDK os_spinLock.c function-local isInitialized.
- Local source views: `src/main/func_02006834.c:4`, `src/main/func_02006834.c:13`, `src/main/func_02006834.c:16`.
- Primary definitions: [os_spinLock.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c).

### data_0211e9a4 -> gOsThreadState

- Actual model: module=main, addr=0x0211e9a4, kind=bss, configured size=0.
- Role: BSS grouped OS-thread unit through ec20: system switch callback, scheduler disable count, current-thread indirection, init flag, bookkeeping, destructor stack, ID counter, thread info, idle/launcher threads and idle stack. OS_InitThread and all scheduler views establish ownership; not merely callback0.
- Local source views: `src/main/OSi_ExitThread_ArgSpecified.c:10`, `src/main/OSi_ExitThread_ArgSpecified.c:18`, `src/main/OSi_ExitThread_ArgSpecified.c:19`, `src/main/OS_DestroyThread.c:12`, `src/main/OS_DestroyThread.c:30`, `src/main/OS_EnableScheduler.c:3`, `src/main/OS_EnableScheduler.c:14`, `src/main/OS_EnableScheduler.c:16`, `src/main/OSi_GetUnusedThreadId.c:3`, `src/main/OSi_GetUnusedThreadId.c:7`.
- Primary definitions: [os_thread.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c), [thread.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/thread.h), [context.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/context.h).

### data_0211e9ac -> gOsCurrentThreadPointer

- Actual model: module=main, addr=0x0211e9ac, kind=bss, configured size=0.
- Role: BSS exact pointer-to-current-field alias at thread-state+8. OS_InitThread stores address e9cc here; OS_Sleep dereferences it; SDK OSi_CurrentThreadPtr = &OSi_ThreadInfo.current.
- Local source views: `src/main/func_0201e408.c:4`, `src/main/func_0201e408.c:14`, `src/main/func_0201e448.c:4`, `src/main/func_0201e448.c:15`.
- Primary definitions: [os_thread.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c), [thread.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/thread.h), [context.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/context.h).

### data_0211e9c8 -> gOsThreadInfo

- Actual model: module=main, addr=0x0211e9c8, kind=bss, configured size=0.
- Role: BSS exact 16-byte OSThreadInfo alias at thread-state+0x24: u16 needRescheduling,irqDepth; current,list,switchCallback. SDK_THREAD_INFINITY layout verified against scheduler and switch-callback setter.
- Local source views: `src/itcm/func_01ff8068.s:3`, `src/itcm/func_01ff8068.s:119`, `src/main/func_020102e4.c:6`, `src/main/func_020102e4.c:47`, `src/main/OS_UnlockMutex.c:6`, `src/main/OS_UnlockMutex.c:16`, `src/main/OS_InitThread.c:34`, `src/main/OS_InitThread.c:75`, `src/main/OS_LockMutex.c:10`, `src/main/OS_LockMutex.c:20`.
- Primary definitions: [os_thread.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c), [thread.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/thread.h), [context.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/context.h).

### data_0211e9cc -> gOsCurrentThread

- Actual model: module=main, addr=0x0211e9cc, kind=bss, configured size=0.
- Role: BSS exact u32 OSThreadInfo.current field at thread-info+4; initializer points currentThreadPointer here and assigns launcher thread via thread-state+0x28.
- Local source views: `src/main/OS_InitThread.c:32`, `src/main/OS_InitThread.c:56`.
- Primary definitions: [os_thread.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c), [thread.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/thread.h), [context.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/context.h).

### data_0211e9d8 -> gOsIdleThread

- Actual model: module=main, addr=0x0211e9d8, kind=bss, configured size=0.
- Role: BSS exact idle OSThread at thread-state+0x34. OS_InitThread passes this address to OS_CreateThread with OSi_IdleThreadProc, c8-byte stack and priority31; actual thread extent c0 ends at launcher.
- Local source views: `src/main/OS_InitThread.c:35`, `src/main/OS_InitThread.c:77`, `src/main/OS_SetThreadPriority.c:11`, `src/main/OS_SetThreadPriority.c:28`.
- Primary definitions: [os_thread.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c), [thread.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/thread.h), [context.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/context.h).

### data_0211ea98 -> gOsLauncherThread

- Actual model: module=main, addr=0x0211ea98, kind=bss, configured size=0.
- Role: BSS exact launcher OSThread at thread-state+0xf4, extent c0. OS_InitThread sets current/list to it and state/id/priority=1/0/16, establishes launcher stack and sentinels; SDK OSi_LauncherThread.
- Local source views: `src/main/OS_InitThread.c:33`, `src/main/OS_InitThread.c:62`, `src/main/OS_InitThread.c:63`.
- Primary definitions: [os_thread.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_thread.c), [thread.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/thread.h), [context.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/context.h).

### data_0211ec20 -> gOsArenaState

- Actual model: module=main, addr=0x0211ec20, kind=bss, configured size=0.
- Role: BSS grouped eight-byte arena-control record: initialized BOOL at0 and MainExArenaEnabled BOOL at4; arena initializer and initial-bound getters plus disable setter access both. SDK os_arena.c defines both flags.
- Local source views: `src/main/OS_GetInitArenaHi.c:3`, `src/main/OS_GetInitArenaHi.c:17`, `src/main/OS_InitThread.c:36`, `src/main/OS_InitThread.c:77`, `src/main/func_02007c3c.c:3`, `src/main/func_02007c3c.c:12`, `src/main/func_02007c3c.c:15`, `src/main/OS_GetInitArenaLo.c:3`, `src/main/OS_GetInitArenaLo.c:13`, `src/main/func_02007f88.c:3`.
- Primary definitions: [os_arena.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_arena.c).

### data_0211ec28 -> gOsHeapInfoByArena

- Actual model: module=main, addr=0x0211ec28, kind=bss, configured size=0.
- Role: BSS nine-pointer OSiHeapInfo[OS_ARENA_MAX] array, extent24 to ec4c. AllocFromHeap,FreeToHeap,CreateHeap and InitAlloc index by arena; actual heap-info model has currentHeap,numHeaps,arenaStart,arenaEnd,heapArray.
- Local source views: `src/main/func_020081c0.c:7`, `src/main/func_020081c0.c:22`, `src/main/func_02007fe0.c:7`, `src/main/func_02007fe0.c:23`, `src/main/func_020080e8.c:5`, `src/main/func_020080e8.c:17`, `src/main/func_02008258.c:7`, `src/main/func_02008258.c:20`, `src/main/func_02008118.c:7`, `src/main/func_02008118.c:19`.
- Primary definitions: [os_alloc.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alloc.c), [arena.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/arena.h).

### data_0211ec4c -> gOsExceptionState

- Actual model: module=main, addr=0x0211ec4c, kind=bss, configured size=0.
- Role: BSS grouped exception unit extent ac to ecf8: debugger handler at0, user arg at4, user handler at8, SDK debugger-hook scratch stack[8] atc, exception-context at2c through ac. Init plus hand-written save/display-context assembly establish all records; not just debugger pointer.
- Local source views: `src/main/func_020084ac.s:3`, `src/main/func_020084ac.s:40`, `src/main/func_02008384.s:3`, `src/main/func_02008384.s:49`, `src/main/func_02008314.c:2`, `src/main/func_02008314.c:9`, `src/main/func_02008314.c:11`, `src/main/func_02008314.c:13`, `src/main/func_02008314.c:18`.
- Primary definitions: [os_exception.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_exception.c).

### data_0211ec50 -> gOsUserExceptionArgument

- Actual model: module=main, addr=0x0211ec50, kind=bss, configured size=0.
- Role: BSS exact exception-state+4 field: OSi_DisplayExContext loads as callback r1 while r0 receives saved context and handler is loaded from +8; SDK OSi_UserExceptionHandlerArg.
- Local source views: `src/main/func_020084ac.s:4`, `src/main/func_020084ac.s:46`.
- Primary definitions: [os_exception.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_exception.c).

### data_0211ec54 -> gOsUserExceptionHandler

- Actual model: module=main, addr=0x0211ec54, kind=bss, configured size=0.
- Role: BSS exact exception-state+8 field: initializer clears it and OSi_DisplayExContext guards/calls it with context and user argument; SDK OSi_UserExceptionHandler.
- Local source views: `src/main/func_020084ac.s:5`, `src/main/func_020084ac.s:48`.
- Primary definitions: [os_exception.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_exception.c).

### data_0211ec78 -> gOsExceptionContext

- Actual model: module=main, addr=0x0211ec78, kind=bss, configured size=0.
- Role: BSS exact saved exception-context alias at exception-state+2c, extent80 to ecf8. OSi_SetExContext assembly writes CPSR,registers,SP/LR,SPSR and exception metadata; SDK OSiExContext layout.
- Local source views: `src/main/func_020084ac.s:6`, `src/main/func_020084ac.s:44`, `src/main/func_0200841c.s:3`, `src/main/func_0200841c.s:44`.
- Primary definitions: [os_exception.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_exception.c).

### data_0211ecf8 -> gOsReservedTimers

- Actual model: module=main, addr=0x0211ecf8, kind=bss, configured size=0.
- Role: BSS u16 OSi_TimerReserved bitmap. Timer-reservation setter ORs 1<<timer; tick and alarm init reserve timer0 and timer1; SDK os_timer.c.
- Local source views: `src/main/func_02008528.c:2`, `src/main/func_02008528.c:4`.
- Primary definitions: [os_timer.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_timer.c).

### data_0211ecfc -> gOsTickState

- Actual model: module=main, addr=0x0211ecfc, kind=bss, configured size=0.
- Role: BSS grouped 16-byte tick record: useTick u16 at0, needResetTimer BOOL at4, u64 overflow counter at8. Init/count-up/GetTick paths match SDK os_tick.c, including pending-IRQ adjustment.
- Local source views: `src/main/func_02008544.c:2`, `src/main/func_02008544.c:8`, `src/main/func_02008544.c:9`, `src/main/func_02008544.c:11`, `src/main/func_02008544.c:12`, `src/main/func_02008544.c:18`, `src/main/func_020085cc.c:2`, `src/main/func_020085cc.c:6`, `src/main/func_020085cc.c:7`, `src/main/func_020085cc.c:11`.
- Primary definitions: [os_tick.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_tick.c).

### data_0211ed0c -> gOsAlarmState

- Actual model: module=main, addr=0x0211ed0c, kind=bss, configured size=0.
- Role: BSS grouped 12-byte alarm record: useAlarm u16 at0, head at4,tail at8. Init/insert/cancel/arrange preserve both queue links and timer1 ownership; SDK os_alarm.c.
- Local source views: `src/main/func_020089e0.c:12`, `src/main/func_020089e0.c:27`, `src/main/func_020089e0.c:34`, `src/main/func_020089e0.c:36`, `src/main/func_020089e0.c:51`, `src/main/func_020089e0.c:52`, `src/main/OS_CancelAlarm.c:12`, `src/main/OS_CancelAlarm.c:26`, `src/main/OS_CancelAlarm.c:33`, `src/main/OS_InitAlarm.c:2`.
- Primary definitions: [os_alarm.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alarm.c).

### data_0211ed18 -> gOsVAlarmState

- Actual model: module=main, addr=0x0211ed18, kind=bss, configured size=0.
- Role: BSS grouped 20-byte VCount alarm record: useVAlarm u16 at0, frameCount at4,previousVCount at8,queue head/tail atc/10. Init writes all five fields in the same sequence as SDK os_valarm.c.
- Local source views: `src/main/func_02008ad0.c:2`, `src/main/func_02008ad0.c:5`, `src/main/func_02008ad0.c:6`, `src/main/func_02008ad0.c:7`, `src/main/func_02008ad0.c:8`, `src/main/func_02008ad0.c:10`, `src/main/func_02008ad0.c:11`.
- Primary definitions: [os_valarm.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_valarm.c).

### data_0211ed30 -> gOsLockedVramBanks

- Actual model: module=main, addr=0x0211ed30, kind=bss, configured size=0.
- Role: BSS u32 OSi_vramExclusive bitmap distinct from following nine-u16 owner table. Init clears; unlock intersects mask and clears only banks owned by matching lock ID; SDK os_vramExclusive.c.
- Local source views: `src/main/func_02008ddc.c:2`, `src/main/func_02008ddc.c:6`, `src/main/OSi_UnlockVram.c:2`, `src/main/OSi_UnlockVram.c:12`, `src/main/OSi_UnlockVram.c:20`.
- Primary definitions: [os_vramExclusive.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_vramExclusive.c).

### data_0211ed34 -> gOsVramBankLockIds

- Actual model: module=main, addr=0x0211ed34, kind=bss, configured size=0.
- Role: BSS nine-u16 OSi_vramLockId bank-owner table, extent12 plus alignment. Init explicitly clears nine entries; UnlockVram indexes owner and compares lock ID before clearing bitmap; SDK os_vramExclusive.c.
- Local source views: `src/main/func_02008ddc.c:3`, `src/main/func_02008ddc.c:8`, `src/main/OSi_UnlockVram.c:3`, `src/main/OSi_UnlockVram.c:18`, `src/main/OSi_UnlockVram.c:19`.
- Primary definitions: [os_vramExclusive.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_vramExclusive.c).

### data_0211ed48 -> gSndInitialized

- Actual model: module=main, addr=0x0211ed48, kind=bss, configured size=0.
- Role: BSS four-byte SND_Init local initialized guard immediately preceding separately named sound mutex; sets1 before mutex,command and alarm initialization. Exact SDK snd_main.c ARM9 implementation.
- Local source views: `src/main/func_02009db8.c:2`, `src/main/func_02009db8.c:8`, `src/main/func_02009db8.c:9`.
- Primary definitions: [snd_main.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_main.c).

### data_0211ede0 -> gSndSharedWorkBuffer

- Actual model: module=main, addr=0x0211ede0, kind=bss, configured size=0.
- Role: BSS 0x280-byte SNDSharedWork sSharedWork, preceding command pool. CommandInit assigns global shared-work pointer to it and SNDi_InitSharedWork clears statuses,16 player variable/tick records,16 globals and flushes280 bytes; SDK snd_command.c/work.h.
- Local source views: `src/main/SND_CommandInit.c:8`, `src/main/SND_CommandInit.c:37`, `src/main/SND_CommandInit.c:38`.
- Primary definitions: [snd_command.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_command.c), [work.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/snd/common/work.h).

### data_0211f060 -> gSndCommandPool

- Actual model: module=main, addr=0x0211f060, kind=bss, configured size=0.
- Role: BSS 256*24=0x1800-byte SNDCommand sCommandArray. CommandInit links entries0..254, terminates entry255; FlushCommand flushes exactly1800 bytes; existing middle aliases are not separate arrays.
- Local source views: `src/main/SND_FlushCommand.c:6`, `src/main/SND_FlushCommand.c:33`, `src/main/SND_FlushCommand.c:44`, `src/main/SND_CommandInit.c:3`, `src/main/SND_CommandInit.c:20`, `src/main/SND_CommandInit.c:24`.
- Primary definitions: [snd_command.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_command.c), [work.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/snd/common/work.h).

### data_02120848 -> gSndLastCommand

- Actual model: module=main, addr=0x02120848, kind=bss, configured size=0.
- Role: BSS exact last SNDCommand record alias: commandPool+255*24. CommandInit stores this in freeListEnd and clears its next pointer using another pool-relative view; record extent24 ends at alarm table0860.
- Local source views: `src/main/SND_CommandInit.c:7`, `src/main/SND_CommandInit.c:29`.
- Primary definitions: [snd_command.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_command.c), [work.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/snd/common/work.h).

### data_02120860 -> gSndAlarmCallbacks

- Actual model: module=main, addr=0x02120860, kind=bss, configured size=0.
- Role: BSS eight 12-byte AlarmCallbackInfo records {function,arg,u8 generation,padding}, extent60 to08c0. AlarmInit clears all; callback setter increments generation; dispatcher checks encoded generation and invokes function(arg); SDK snd_alarm.c.
- Local source views: `src/main/func_0200a578.c:3`, `src/main/func_0200a578.c:6`, `src/main/func_0200a578.c:7`, `src/main/func_0200a5a8.c:3`, `src/main/func_0200a5a8.c:5`, `src/main/func_0200a528.c:3`, `src/main/func_0200a528.c:7`, `src/main/func_0200a528.c:8`, `src/main/func_0200a528.c:9`, `src/main/SNDi_IncAlarmId.c:3`.
- Primary definitions: [snd_alarm.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_alarm.c).

### data_021208c0 -> gSndSharedWork

- Actual model: module=main, addr=0x021208c0, kind=bss, configured size=0.
- Role: BSS four-byte SNDSharedWork pointer SNDi_SharedWork. CommandInit assigns shared buffer; status/finished-command readers invalidate fields through it. Distinct from backing buffer at ede0; SDK snd_work.c.
- Local source views: `src/main/func_0200a5ec.c:2`, `src/main/func_0200a5ec.c:5`, `src/main/func_0200a5ec.c:6`, `src/main/SNDi_GetFinishedCommandTag.c:2`, `src/main/SNDi_GetFinishedCommandTag.c:5`, `src/main/SNDi_GetFinishedCommandTag.c:6`, `src/main/SND_CommandInit.c:9`, `src/main/SND_CommandInit.c:37`, `src/main/SND_CommandInit.c:42`.
- Primary definitions: [snd_work.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_work.c).

### data_021208c4 -> gPxiFifoInitialized

- Actual model: module=main, addr=0x021208c4, kind=bss, configured size=0.
- Role: BSS u16 FifoCtrlInit with alignment before 32-entry callback table. PXI_InitFifo guards initialization and sets1 while clearing callbacks and handshaking; exact SDK pxi_fifo.c.
- Local source views: `src/main/PXI_InitFifo.c:2`, `src/main/PXI_InitFifo.c:12`, `src/main/PXI_InitFifo.c:19`.
- Primary definitions: [pxi_fifo.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/pxi/src/pxi_fifo.c).

### data_02120948 -> gFsArchiveState

- Actual model: module=main, addr=0x02120948, kind=bss, configured size=0.
- Role: BSS grouped16-byte archive-unit state: archive-list head at0, current FSDirPos at4 (archive pointer,u16 position fields,u32 index). FS_RegisterArchiveName initializes both for first archive; FS_FindArchive only reads head. SDK fs_archive.c arc_list + current_dir_pos.
- Local source views: `src/main/FS_RegisterArchiveName.c:20`, `src/main/FS_RegisterArchiveName.c:32`, `src/main/FS_RegisterArchiveName.c:34`, `src/main/FS_RegisterArchiveName.c:35`, `src/main/FS_RegisterArchiveName.c:36`, `src/main/FS_RegisterArchiveName.c:37`, `src/main/FS_RegisterArchiveName.c:38`, `src/main/FS_FindArchive.c:4`, `src/main/FS_FindArchive.c:11`.
- Primary definitions: [fs_archive.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c).

### data_0212094c -> gFsCurrentDirectory

- Actual model: module=main, addr=0x0212094c, kind=bss, configured size=0.
- Role: BSS exact FSDirPos alias at fsArchiveState+4, extentc ending0958. FSi_FindPath copies it for relative paths and resets root fields for absolute paths; SDK current_dir_pos.
- Local source views: `src/main/FSi_FindPath.c:25`, `src/main/FSi_FindPath.c:47`, `src/main/FSi_FindPath.c:52`.
- Primary definitions: [fs_archive.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c).

### data_02120958 -> gFsInitialized

- Actual model: module=main, addr=0x02120958, kind=bss, configured size=0.
- Role: BSS four-byte FS_Init initialized guard; first invocation sets1 and initializes ROM archive with DMA argument. FS unit ends at following ROM state095c.
- Local source views: `src/main/FS_Init.c:3`, `src/main/FS_Init.c:8`, `src/main/FS_Init.c:9`.
- Primary definitions: [fs_file.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_file.c).

### data_0212095c -> gFsRomState

- Actual model: module=main, addr=0x0212095c, kind=bss, configured size=0.
- Role: BSS grouped24-byte ROM filesystem control record: cardLockId at0,defaultDMA at4,ARM9 overlay region at8,ARM7 region at10. Init writes all; ROM read uses DMA and archive proc uses lock ID; not just first lock scalar.
- Local source views: `src/main/func_0200c65c.c:3`, `src/main/func_0200c65c.c:11`, `src/main/func_0200c65c.c:14`, `src/main/FSi_InitRom.c:14`, `src/main/FSi_InitRom.c:33`, `src/main/FSi_InitRom.c:34`, `src/main/FSi_InitRom.c:35`, `src/main/FSi_InitRom.c:36`, `src/main/FSi_InitRom.c:37`, `src/main/FSi_InitRom.c:38`.
- Primary definitions: [fs_rom.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c), [fs_overlay.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c), [archive.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/fs/archive.h).

### data_02120964 -> gFsArm9OverlayTableRegion

- Actual model: module=main, addr=0x02120964, kind=bss, configured size=0.
- Role: BSS exact eight-byte CARDRomRegion fsi_ovt9 alias at fsRomState+8: base pointer and byte length. FS_LoadOverlayInfo selects for processor0, bounds checks index*32, copies entry; SDK fs_rom.c/fs_overlay.c.
- Local source views: `src/main/FS_LoadOverlayInfo.c:22`, `src/main/FS_LoadOverlayInfo.c:41`.
- Primary definitions: [fs_rom.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c), [fs_overlay.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c), [archive.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/fs/archive.h).

### data_0212096c -> gFsArm7OverlayTableRegion

- Actual model: module=main, addr=0x0212096c, kind=bss, configured size=0.
- Role: BSS exact eight-byte CARDRomRegion fsi_ovt7 alias at fsRomState+10: base pointer and byte length. FS_LoadOverlayInfo selects for nonzero processor, bounds checks index*32; SDK fs_rom.c/fs_overlay.c.
- Local source views: `src/main/FS_LoadOverlayInfo.c:23`, `src/main/FS_LoadOverlayInfo.c:43`.
- Primary definitions: [fs_rom.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c), [fs_overlay.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c), [archive.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/fs/archive.h).

### data_02120974 -> gFsRomArchive

- Actual model: module=main, addr=0x02120974, kind=bss, configured size=0.
- Role: BSS FSArchive fsi_arc_rom object, extent5c to touch-panel state09d0. FSi_InitRom initializes/registers name rom, installs archive procedure,loads FAT/FNT with ROM callbacks; SDK archive.h FSArchive layout and fs_rom.c.
- Local source views: `src/main/FSi_InitRom.c:15`, `src/main/FSi_InitRom.c:40`, `src/main/FSi_InitRom.c:41`, `src/main/FSi_InitRom.c:48`, `src/main/FSi_InitRom.c:49`, `src/main/FSi_InitRom.c:52`, `src/main/FSi_InitRom.c:55`, `src/main/func_0200c878.c:6`, `src/main/func_0200c878.c:11`, `src/main/FS_LoadOverlayInfo.c:24`.
- Primary definitions: [fs_rom.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c), [fs_overlay.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c), [archive.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/fs/archive.h).

### data_021209d0 -> gTouchPanelSdkState

- Actual model: module=main, addr=0x021209d0, kind=bss, configured size=0.
- Role: BSS grouped60-byte TP unit: init flag,callback,sampled data,index/frequency,sampling buffer/length,24-byte calibration,calibrated flag,state,error and pending-command masks. TP FIFO callback and calibration reader verify all record fields; SDK tp.c tpState plus init guard.
- Local source views: `src/main/func_0200decc.c:10`, `src/main/func_0200decc.c:16`, `src/main/func_0200dbfc.c:11`, `src/main/func_0200dbfc.c:26`, `src/main/func_0200dbfc.c:27`, `src/main/func_0200dbfc.c:30`, `src/main/func_0200dbfc.c:33`, `src/main/func_0200dbfc.c:34`, `src/main/func_0200d9c8.c:18`, `src/main/func_0200d9c8.c:26`.
- Primary definitions: [tp.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/tp.c).

### data_021209ec -> gTouchPanelCalibration

- Actual model: module=main, addr=0x021209ec, kind=bss, configured size=0.
- Role: BSS exact24-byte TPiCalibrateParam at touchPanelSdkState+1c: x origin,dot size,inverse; y origin,dot size,inverse. calibrated-coordinate conversion reads x[0,2],y[0,2]; SDK tp.c layout.
- Local source views: `src/main/func_0200decc.c:11`, `src/main/func_0200decc.c:21`.
- Primary definitions: [tp.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/tp.c).

### data_02120a0c -> gPowerManagementState

- Actual model: module=main, addr=0x02120a0c, kind=bss, configured size=0.
- Role: BSS grouped104-byte PM unit through0a74: init,sync/sleep flags,pre/post-sleep lists,LCD count,PMiWork lock/callback/arg/result pointer,mutex and five register-result records. PM Init/WaitBusy/FIFO callback/list wrappers establish complete grouping; SDK pm.c.
- Local source views: `src/main/func_0200e0cc.c:17`, `src/main/func_0200e0cc.c:29`, `src/main/func_0200e0cc.c:32`, `src/main/func_0200e0cc.c:33`, `src/main/func_0200e0cc.c:34`, `src/main/func_0200e0cc.c:43`, `src/main/PMi_WaitBusy.c:8`, `src/main/PMi_WaitBusy.c:16`, `src/main/func_0200e2cc.c:9`, `src/main/func_0200e2cc.c:18`.
- Primary definitions: [pm.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c), [mutex.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/mutex.h), [pm.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/spi/ARM9/pm.h).

### data_02120a18 -> gPowerPreSleepCallbacks

- Actual model: module=main, addr=0x02120a18, kind=bss, configured size=0.
- Role: BSS exact PMi_PreSleepCallbackList pointer at powerManagementState+c. append/prepend/delete wrappers pass its address to list helpers; SDK pm.c pre-sleep wrappers.
- Local source views: `src/main/func_0200ea4c.c:3`, `src/main/func_0200ea4c.c:8`, `src/main/func_0200ea64.c:3`, `src/main/func_0200ea64.c:8`, `src/main/func_0200ea94.c:2`, `src/main/func_0200ea94.c:5`.
- Primary definitions: [pm.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c), [mutex.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/mutex.h), [pm.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/spi/ARM9/pm.h).

### data_02120a20 -> gPowerPostSleepCallbacks

- Actual model: module=main, addr=0x02120a20, kind=bss, configured size=0.
- Role: BSS exact PMi_PostSleepCallbackList pointer at powerManagementState+14. append/delete wrappers pass address to same list helpers; SDK pm.c post-sleep wrappers.
- Local source views: `src/main/func_0200eaac.c:2`, `src/main/func_0200eaac.c:5`, `src/main/func_0200ea7c.c:2`, `src/main/func_0200ea7c.c:5`.
- Primary definitions: [pm.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c), [mutex.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/mutex.h), [pm.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/spi/ARM9/pm.h).

### data_02120a24 -> gPowerWorkLock

- Actual model: module=main, addr=0x02120a24, kind=bss, configured size=0.
- Role: BSS exact PMi_Work.lock at powerManagementState+18. PMi_WaitBusy polls it with IRQ-disabled FIFO servicing; lock routine sets and callback-unlock clears it; SDK pm.c.
- Local source views: `src/main/PMi_WaitBusy.c:9`, `src/main/PMi_WaitBusy.c:15`.
- Primary definitions: [pm.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c), [mutex.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/mutex.h), [pm.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/spi/ARM9/pm.h).

### data_02120a34 -> gPowerMutex

- Actual model: module=main, addr=0x02120a34, kind=bss, configured size=0.
- Role: BSS exact OSMutex PMi_Mutex at powerManagementState+28, extent18. PM_Init supplies it to OS_InitMutex; actual infinity-thread mutex includes wait queue,owner,count,intrusive mutex links; SDK pm.c.
- Local source views: `src/main/func_0200e0cc.c:19`, `src/main/func_0200e0cc.c:42`.
- Primary definitions: [pm.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c), [mutex.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/mutex.h), [pm.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/spi/ARM9/pm.h).

### data_02120a4c -> gPowerRegisterResults

- Actual model: module=main, addr=0x02120a4c, kind=bss, configured size=0.
- Role: BSS exact five eight-byte PMData16 records at powerManagementState+40, extent28 through0a74: u16 flag plus aligned u16* output buffer. PM_Init clears flags and FIFO callback writes buffer and sets flag; SDK pm.c.
- Local source views: `src/main/func_0200e0cc.c:18`, `src/main/func_0200e0cc.c:40`, `src/main/func_0200e170.c:23`, `src/main/func_0200e170.c:43`.
- Primary definitions: [pm.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c), [mutex.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/mutex.h), [pm.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/spi/ARM9/pm.h).

## Validation

`python3 tools/rename.py check build/research/names/naming-pass1/sdk_state_01_out.tsv`: 56 valid, 0 refused. Checked all completed/queued *out.tsv and *verified.tsv recursively in build/research/names, plus docs/research/names TSVs and current symbols/tools/renames; no old/final collisions. No proposed names contain addresses or numeric offset placeholders.

Final audit: 56 unique accepted old/final names; 14 unresolved rows; every TSV row has five columns. All accepted identifiers satisfy gCamelCase and actual model.kind BSS. Collision recheck remained empty. Reference SHA-256 manifest: sdk_state_01_reference/manifest.json. Upstream main commit at review: dae3b0e96624b8ad17300b82cc7b560057ca8131.

## SDK functions

# Additional SDK names: bounded pass 04

60 additional functions: 58 keep, 2 descriptive fix, 0 drop. rename.py check reports `60 valid, 0 refused`. Original/final names were checked against tools/renames.txt and every completed/in-progress out/verified TSV, including sound_extra_01, sdk_state_01 and game-state outputs: no overlap. No new globals are proposed, and no source/config/docs/git/build changes were made.

## Primary model and ABI details

- [interrupt.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/interrupt.h) explicitly assigns DMA callbacks indices 0-3 and timer callbacks indices 4-7. Each matched trampoline passes the corresponding constant to OSi_IrqCallback. DTCM relocations install timer trampolines at IRQ-table slots 3-6 and DMA trampolines at slots 8-11. The actual caller in `src/itcm/func_01ff8000.s` masks pending interrupts, derives the IRQ index, loads data_027e0000[index] and branches to that no-argument function pointer.
- SDK os_alloc.c defines Cell as prev, next, size. The matched tiny helper drafts name their first two words next and prev in the opposite semantic order. Naming follows the actual SDK layout and physical stores: func_02007f9c adds the front, and func_02007fb8 extracts a cell. Scoped names OsHeap_AddListFront/OsHeap_ExtractCell avoid generic SDK static labels.
- OS_AllocFromHeap consumes arena, heap and size, and its actual caller in func_0201eed8 supplies those three arguments. The matched C declaration has an unused fourth parameter named block; it has no accesses or ABI effect. The exact three-argument SDK contract is established from consumed registers, body and caller; the declaration is not changed by this proposal.
- SDK OSi_DoLockByWord returns the final try-lock result. The matched C omits an explicit return, but read-only disassembly of existing build/arm9.bin shows r0 retained from the final try-lock through return; the three-argument OS_LockByWord wrapper likewise forwards r0 unchanged.
- [OSArenaInfo](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/arena.h) contains nine lo pointers followed by nine hi pointers. The shared base 0x027ffda0 and hi offset 0x24 agree with the matched arena getters and existing setters.
- [OSContext](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/include/nitro/os/common/context.h) and SDK ARM9/SVC-stack branches establish saved CPSR, r0-r12, SP/LR, continuation PC, SVC SP and coprocessor state. Preserved assembly matches both register order and CP15 operations.
- OS_Init is compared with the complete ARM9 SDK initialization sequence, not inferred from a single neighboring function. OS_UnLockCartridge is the exact SDK compatibility spelling and direct branch alias, distinct from OS_UnlockCartridge.

## Per-function evidence

### func_0200645c → OS_WaitIrq

Clear-flag/IRQ-mask arguments clear the shared IRQ check bits when requested and sleep on the IRQ queue until the mask is signaled.

- Local body: `src/main/func_0200645c.c`.
- SDK implementation: [OS_WaitIrq](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqHandler.c#L300).
- Caller/control-hook installation: `src/main/func_02008ba8.c:6`: `func_0200645c(1, 1);`.

### func_0200655c → OSi_IrqDma0

No-argument IRQ trampoline invokes the verified SDK callback dispatcher with DMA0 callback index 0.

- Local body: `src/main/func_0200655c.c`.
- SDK implementation: [OSi_IrqDma0](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqTable.c#L118).
- Actual indirect IRQ caller: `src/itcm/func_01ff8000.s`; DTCM relocation 0x27e0020 installs this callback in data_027e0000.

### func_0200656c → OSi_IrqDma1

No-argument IRQ trampoline invokes the verified SDK callback dispatcher with DMA1 callback index 1.

- Local body: `src/main/func_0200656c.c`.
- SDK implementation: [OSi_IrqDma1](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqTable.c#L123).
- Actual indirect IRQ caller: `src/itcm/func_01ff8000.s`; DTCM relocation 0x27e0024 installs this callback in data_027e0000.

### func_0200657c → OSi_IrqDma2

No-argument IRQ trampoline invokes the verified SDK callback dispatcher with DMA2 callback index 2.

- Local body: `src/main/func_0200657c.c`.
- SDK implementation: [OSi_IrqDma2](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqTable.c#L128).
- Actual indirect IRQ caller: `src/itcm/func_01ff8000.s`; DTCM relocation 0x27e0028 installs this callback in data_027e0000.

### func_0200658c → OSi_IrqDma3

No-argument IRQ trampoline invokes the verified SDK callback dispatcher with DMA3 callback index 3.

- Local body: `src/main/func_0200658c.c`.
- SDK implementation: [OSi_IrqDma3](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqTable.c#L133).
- Actual indirect IRQ caller: `src/itcm/func_01ff8000.s`; DTCM relocation 0x27e002c installs this callback in data_027e0000.

### func_0200659c → OSi_IrqTimer0

No-argument IRQ trampoline invokes the verified SDK callback dispatcher with timer0 callback index 4.

- Local body: `src/main/func_0200659c.c`.
- SDK implementation: [OSi_IrqTimer0](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqTable.c#L138).
- Actual indirect IRQ caller: `src/itcm/func_01ff8000.s`; DTCM relocation 0x27e000c installs this callback in data_027e0000.

### func_020065ac → OSi_IrqTimer1

No-argument IRQ trampoline invokes the verified SDK callback dispatcher with timer1 callback index 5.

- Local body: `src/main/func_020065ac.c`.
- SDK implementation: [OSi_IrqTimer1](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqTable.c#L143).
- Actual indirect IRQ caller: `src/itcm/func_01ff8000.s`; DTCM relocation 0x27e0010 installs this callback in data_027e0000.

### func_020065bc → OSi_IrqTimer2

No-argument IRQ trampoline invokes the verified SDK callback dispatcher with timer2 callback index 6.

- Local body: `src/main/func_020065bc.c`.
- SDK implementation: [OSi_IrqTimer2](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqTable.c#L148).
- Actual indirect IRQ caller: `src/itcm/func_01ff8000.s`; DTCM relocation 0x27e0014 installs this callback in data_027e0000.

### func_020065cc → OSi_IrqTimer3

No-argument IRQ trampoline invokes the verified SDK callback dispatcher with timer3 callback index 7.

- Local body: `src/main/func_020065cc.c`.
- SDK implementation: [OSi_IrqTimer3](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_irqTable.c#L153).
- Actual indirect IRQ caller: `src/itcm/func_01ff8000.s`; DTCM relocation 0x27e0018 installs this callback in data_027e0000.

### func_020065dc → OS_InitIrqTable

No-argument initializer clears both words of the IRQ thread queue, matching the threaded ARM9 SDK implementation.

- Local body: `src/main/func_020065dc.c`.
- SDK implementation: [OS_InitIrqTable](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_interrupt.c#L5).
- Caller/control-hook installation: `src/main/func_02007bf4.c:26`: `func_020065dc();`.

### func_020067c4 → OS_SetIrqStackChecker

No-argument setup writes the SDK bottom/top sentinel values at the IRQ stack boundaries.

- Local body: `src/main/func_020067c4.c`.
- SDK implementation: [OS_SetIrqStackChecker](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_interrupt.c#L166).
- Caller/control-hook installation: `src/main/func_02007bf4.c:27`: `func_020067c4();`.

### func_020067f8 → OS_SetIrqStackWarningOffset

Offset argument is saved and writes the SDK warning sentinel at IRQ stack top plus offset when nonzero.

- Local body: `src/main/func_020067f8.c`.
- SDK implementation: [OS_SetIrqStackWarningOffset](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_interrupt.c#L172).
- Caller/control-hook installation: `src/main/func_0201d8b4.c:30`: `func_020067f8(0x40);`.

### func_02006834 → OS_InitLock

No-argument ARM9 initialization performs the initial shared-lock handshake, seeds lock-ID bitmaps and assigns cartridge/card buses to ARM7.

- Local body: `src/main/func_02006834.c`.
- SDK implementation: [OS_InitLock](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L45).
- Caller/control-hook installation: `src/main/func_02007bf4.c:24`: `func_02006834();`.

### func_02006900 → OSi_DoLockByWord

Lock-ID/word/control-callback/FIQ-mode arguments retry the atomic try-lock operation until it succeeds or reports an error.

- Local body: `src/main/func_02006900.c`.
- SDK implementation: [OSi_DoLockByWord](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L99).
- Caller/control-hook installation: `src/main/func_0200694c.c:7`: `return func_02006900(a, b, c, 0);`.

### func_0200694c → OS_LockByWord

Three-argument wrapper passes lock ID, lock word and control callback to the verified blocking core with FIQ-disable false.

- Local body: `src/main/func_0200694c.c`.
- SDK implementation: [OS_LockByWord](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L110).
- Caller/control-hook installation: `src/main/func_02006ac8.c:8`: `return func_0200694c(a, 0x27fffe0, func_02006b00);`.
- Caller/control-hook installation: `src/main/func_02006834.c:18`: `func_0200694c(0x7e, &abs_027ffff0, 0);`.
- Caller/control-hook installation: `src/main/func_02006834.c:29`: `func_0200694c(0x7f, &abs_027ffff0, 0);`.

### func_0200695c → OSi_DoUnlockByWord

Four-argument unlock core validates owner, clears ownership and lock flag, calls control hook and restores selected IRQ/FIQ state.

- Local body: `src/main/func_0200695c.c`.
- SDK implementation: [OSi_DoUnlockByWord](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L120).
- Caller/control-hook installation: `src/main/func_02006a4c.c:8`: `return func_0200695c(a, 0x27fffe8, func_02006ab0, 1);`.
- Caller/control-hook installation: `src/main/func_020069d0.c:7`: `return func_0200695c(a, b, c, 0);`.

### func_020069d0 → OS_UnlockByWord

Three-argument wrapper invokes the verified unlock core with FIQ-disable false.

- Local body: `src/main/func_020069d0.c`.
- SDK implementation: [OS_UnlockByWord](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L147).
- Caller/control-hook installation: `src/main/func_02006ae4.c:8`: `return func_020069d0(a, 0x27fffe0, func_02006b18);`.
- Caller/control-hook installation: `src/main/func_02006834.c:28`: `func_020069d0(0x7e, &abs_027ffff0, 0);`.

### func_020069e0 → OSi_DoTryLockByWord

Four-argument core atomically swaps lock flag, invokes control hook and installs owner ID only when acquired, restoring selected IRQ/FIQ state.

- Local body: `src/main/func_020069e0.c`.
- SDK implementation: [OSi_DoTryLockByWord](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L162).
- Caller/control-hook installation: `src/main/func_02006900.c:8`: `if (func_020069e0(a, b, c, d) <= 0) {`.
- Caller/control-hook installation: `src/main/func_02006900.c:13`: `} while (func_020069e0(a, b, c, d) > 0);`.
- Caller/control-hook installation: `src/main/func_02006a78.c:8`: `return func_020069e0(a, 0x27fffe8, func_02006a98, 1);`.

### func_02006a4c → OS_UnlockCartridge

One lock-ID argument unlocks the cartridge shared lock and hands the cartridge bus to ARM7 with IRQ/FIQ exclusion.

- Local body: `src/main/func_02006a4c.c`.
- SDK implementation: [OS_UnlockCartridge](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L213).
- Caller/control-hook installation: `src/main/func_02006a6c.c:7`: `return func_02006a4c(a);`.
- Caller/control-hook installation: `src/main/func_02006a6c.s:11`: `.word func_02006a4c`.

### func_02006a6c → OS_UnLockCartridge

One-argument assembly compatibility alias branches directly to verified OS_UnlockCartridge, exactly as SDK os_spinLock.c.

- Local body: `src/main/func_02006a6c.s`.
- SDK implementation: [OS_UnLockCartridge](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L227).
- Caller/control-hook installation: `src/main/func_02010ae8.c:7`: `func_02006a6c(a);`.

### func_02006a78 → OS_TryLockCartridge

One lock-ID argument tries the cartridge shared lock, assigning bus ownership to ARM9 with IRQ/FIQ exclusion.

- Local body: `src/main/func_02006a78.c`.
- SDK implementation: [OS_TryLockCartridge](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L233).
- Caller/control-hook installation: `src/main/func_02010a8c.c:13`: `if (func_02006a78(a) == 0) return;`.

### func_02006a98 → OSi_AllocateCartridgeBus

No-argument cartridge control hook clears EXMEMCNT cartridge-owner bit 0x80 to select ARM9.

- Local body: `src/main/func_02006a98.c`.
- SDK implementation: [OSi_AllocateCartridgeBus](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L248).
- Caller/control-hook installation: `src/main/func_02006a78.c:8`: `return func_020069e0(a, 0x27fffe8, func_02006a98, 1);`.

### func_02006ab0 → OSi_FreeCartridgeBus

No-argument cartridge control hook sets EXMEMCNT cartridge-owner bit 0x80 to select ARM7.

- Local body: `src/main/func_02006ab0.c`.
- SDK implementation: [OSi_FreeCartridgeBus](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L255).
- Caller/control-hook installation: `src/main/func_02006a4c.c:8`: `return func_0200695c(a, 0x27fffe8, func_02006ab0, 1);`.

### func_02006ac8 → OS_LockCard

One lock-ID argument locks the card shared lock using the card-bus allocation control callback.

- Local body: `src/main/func_02006ac8.c`.
- SDK implementation: [OS_LockCard](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L294).
- Caller/control-hook installation: `src/main/func_0200f5d8.c:6`: `func_02006ac8(a);`.

### func_02006ae4 → OS_UnlockCard

One lock-ID argument unlocks the card shared lock using the card-bus release control callback.

- Local body: `src/main/func_02006ae4.c`.
- SDK implementation: [OS_UnlockCard](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L305).
- Caller/control-hook installation: `src/main/func_0200f5f4.c:5`: `func_02006ae4();`.

### func_02006b00 → OSi_AllocateCardBus

No-argument card control hook clears EXMEMCNT card-owner bit 0x800 to select ARM9.

- Local body: `src/main/func_02006b00.c`.
- SDK implementation: [OSi_AllocateCardBus](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L331).
- Caller/control-hook installation: `src/main/func_02006ac8.c:8`: `return func_0200694c(a, 0x27fffe0, func_02006b00);`.

### func_02006b18 → OSi_FreeCardBus

No-argument card control hook sets EXMEMCNT card-owner bit 0x800 to select ARM7.

- Local body: `src/main/func_02006b18.c`.
- SDK implementation: [OSi_FreeCardBus](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L338).
- Caller/control-hook installation: `src/main/func_02006ae4.c:8`: `return func_020069d0(a, 0x27fffe0, func_02006b18);`.

### func_02006b30 → OS_ReadOwnerOfLockWord

One shared lock-word pointer returns the owner-ID halfword at offset 4, matching the SDK OSLockWord definition.

- Local body: `src/main/func_02006b30.c`.
- SDK implementation: [OS_ReadOwnerOfLockWord](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L345).
- Caller/control-hook installation: `src/main/func_02010a8c.c:11`: `s->f0 = func_02006b30((void *)0x27fffe8) & 0x40;`.

### func_0200762c → OS_InitContext

Context/entry-PC/stack-pointer assembly initializes CPSR/registers, ARM/Thumb state and aligned user/SVC stack pointers exactly as SDK os_context.c.

- Local body: `src/main/func_0200762c.s`.
- SDK implementation: [OS_InitContext](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_context.c#L10).
- Caller/control-hook installation: `src/main/OSi_ExitThread_ArgSpecified.c:19`: `func_0200762c(thread, OSi_ExitThread, data_0211e9a4.destructorStack);`.
- Caller/control-hook installation: `src/main/OS_CreateThread.c:56`: `func_0200762c(thread, entryFunc, (u8 *)((u32)stack - 4));`.

### func_020076b0 → OS_SaveContext

One context pointer saves ARM9 coprocessor state, CPSR, user/SVC registers and continuation PC, returning zero now and one on resume.

- Local body: `src/main/func_020076b0.s`.
- SDK implementation: [OS_SaveContext](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_context.c#L68).
- Caller/control-hook installation: `src/main/OSi_RescheduleThread.c:47`: `if (prev->state != 2 && func_020076b0(prev) != 0) {`.

### func_020076fc → OS_LoadContext

One context pointer restores coprocessor, saved status, user/SVC registers and exception-return PC exactly as SDK os_context.c.

- Local body: `src/main/func_020076fc.s`.
- SDK implementation: [OS_LoadContext](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_context.c#L96).
- Caller/control-hook installation: `src/main/OSi_ExitThread_ArgSpecified.c:23`: `func_020076fc(thread);`.
- Caller/control-hook installation: `src/main/OSi_RescheduleThread.c:57`: `func_020076fc(next);`.

### func_02007ad8 → DC_InvalidateAll

No-argument assembly issues the SDK CP15 whole-data-cache invalidation operation.

- Local body: `src/main/func_02007ad8.s`.
- SDK implementation: [DC_InvalidateAll](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_cache.c#L40).
- Caller/control-hook installation: `src/itcm/OSi_ReloadRomData.c:39`: `func_02007ad8();`.

### func_02007ae4 → DC_StoreAll

No-argument assembly walks all cache sets/indices and issues CP15 clean-by-index operations exactly as SDK os_cache.c.

- Local body: `src/main/func_02007ae4.s`.
- SDK implementation: [DC_StoreAll](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_cache.c#L47).
- Caller/control-hook installation: `src/itcm/OSi_ReloadRomData.c:38`: `func_02007ae4();`.

### func_02007bac → IC_InvalidateAll

No-argument assembly issues the SDK CP15 whole-instruction-cache invalidation operation.

- Local body: `src/main/func_02007bac.s`.
- SDK implementation: [IC_InvalidateAll](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_cache.c#L224).
- Caller/control-hook installation: `src/itcm/OSi_ReloadRomData.c:41`: `func_02007bac();`.
- Caller/control-hook installation: `src/main/func_0200ff74.c:59`: `func_02007bac();`.

### func_02007bb8 → IC_InvalidateRange

Address/size assembly aligns to cache lines and invalidates instruction-cache entries across the requested range.

- Local body: `src/main/func_02007bb8.s`.
- SDK implementation: [IC_InvalidateRange](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_cache.c#L231).
- Caller/control-hook installation: `src/main/func_0200c83c.c:20`: `func_02007bb8(a, c);`.
- Caller/control-hook installation: `src/main/func_0200ff74.c:57`: `func_02007bb8(r9, r5);`.

### func_02007bf4 → OS_Init

No-argument ARM9 initialization calls arena, PXI, lock, IRQ, exception, MI, alarms, threads, reset, cartridge, card and PM setup in SDK order.

- Local body: `src/main/func_02007bf4.c`.
- SDK implementation: [OS_Init](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_init.c#L29).
- Caller/control-hook installation: `src/main/func_0201d8b4.c:29`: `func_02007bf4();`.

### func_02007c3c → OS_InitArena

No-argument initializer populates high/low boundaries for ARM9 arenas once, leaving MAINEX disabled initially.

- Local body: `src/main/func_02007c3c.c`.
- SDK implementation: [OS_InitArena](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_arena.c#L74).
- Caller/control-hook installation: `src/main/func_02007bf4.c:22`: `func_02007c3c();`.

### func_02007d40 → OS_InitArenaEx

No-argument routine initializes MAINEX and configures protection regions 1/2 when extended arena is disabled or console memory is 4 MiB.

- Local body: `src/main/func_02007d40.c`.
- SDK implementation: [OS_InitArenaEx](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_arena.c#L110).
- Caller/control-hook installation: `src/main/func_02007bf4.c:25`: `func_02007d40();`.

### func_02007dac → OS_GetArenaHi

Arena-ID argument indexes the SDK shared arena high-bound array at 0x027ffdc4.

- Local body: `src/main/func_02007dac.c`.
- SDK implementation: [OS_GetArenaHi](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_arena.c#L151).
- Caller/control-hook installation: `src/main/func_0201eed8.c:36`: `u32 y = func_02007dac(a);`.
- Caller/control-hook installation: `src/main/func_0201eed8.c:43`: `y = func_02007dac(a);`.

### func_02007dc0 → OS_GetArenaLo

Arena-ID argument indexes the SDK shared arena low-bound array at 0x027ffda0.

- Local body: `src/main/func_02007dc0.c`.
- SDK implementation: [OS_GetArenaLo](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_arena.c#L161).
- Caller/control-hook installation: `src/main/func_0201eed8.c:35`: `u32 x = func_02007dc0(a);`.
- Caller/control-hook installation: `src/main/func_0201eed8.c:42`: `x = func_02007dc0(a);`.

### func_02007f88 → OS_DisableMainExArena

No-argument routine clears the extended-main-arena enable flag consumed by OS_InitArenaEx.

- Local body: `src/main/func_02007f88.c`.
- SDK implementation: [OS_DisableMainExArena](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_arena.c#L368).
- Caller/control-hook installation: `src/main/func_0201d8b4.c:28`: `func_02007f88();`.

### func_02007f9c → OsHeap_AddListFront

List/cell helper stores the old list as next and null as prev under the actual SDK Cell layout, then returns the new head.

- Local body: `src/main/func_02007f9c.c`.
- SDK implementation: [DLAddFront](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alloc.c#L120).
- Caller/control-hook installation: `src/main/func_02007fe0.c:64`: `h->used = func_02007f9c(h->used, b);`.

### func_02007fb8 → OsHeap_ExtractCell

List/cell helper repairs neighbors under the actual SDK Cell layout and returns the next cell only when extracting the head.

- Local body: `src/main/func_02007fb8.c`.
- SDK implementation: [DLExtract](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alloc.c#L143).
- Caller/control-hook installation: `src/main/func_02007fe0.c:48`: `h->free = func_02007fb8(h->free, b);`.

### func_02007fe0 → OS_AllocFromHeap

Arena/heap/size arguments search aligned free cells, split or extract a block, link it as allocated and return payload after the 32-byte header.

- Local body: `src/main/func_02007fe0.c`.
- SDK implementation: [OS_AllocFromHeap](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alloc.c#L223).
- Caller/control-hook installation: `src/main/func_0201eed8.c:50`: `e->a = func_02007fe0(a, tab[a], c);`.

### func_020080e8 → OS_SetCurrentHeap

Arena/heap arguments replace the current heap handle under interrupt exclusion and return its prior value.

- Local body: `src/main/func_020080e8.c`.
- SDK implementation: [OS_SetCurrentHeap](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alloc.c#L531).
- Caller/control-hook installation: `src/main/func_0201eed8.c:45`: `func_020080e8(a, tab[a]);`.

### func_02008118 → OS_InitAlloc

Arena/start/end/max-heaps arguments install heap descriptors, mark them unused and return the aligned arena payload start.

- Local body: `src/main/func_02008118.c`.
- SDK implementation: [OS_InitAlloc](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alloc.c#L553).
- Caller/control-hook installation: `src/main/func_0201eed8.c:37`: `u32 z = func_02008118(a, x, y, d);`.

### func_020081c0 → OS_CreateHeap

Arena/start/end arguments align bounds, reserve an unused descriptor and create one free cell spanning the heap.

- Local body: `src/main/func_020081c0.c`.
- SDK implementation: [OS_CreateHeap](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alloc.c#L604).
- Caller/control-hook installation: `src/main/func_0201eed8.c:44`: `tab[a] = func_020081c0(a, x, y);`.

### func_02008258 → OS_GetTotalFreeSize

Arena/heap arguments sum each free-cell payload size after subtracting the 32-byte SDK header.

- Local body: `src/main/func_02008258.c`.
- SDK implementation: [OS_GetTotalFreeSize](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_alloc.c#L995).
- Caller/control-hook installation: `src/main/func_0201eed8.c:48`: `c = func_02008258(a, tab[a]);`.

### func_020082bc → OS_GetDTCMAddress

No-argument assembly reads CP15 DTCM region base and masks its lower bits exactly as SDK os_tcm.c.

- Local body: `src/main/func_020082bc.s`.
- SDK implementation: [OS_GetDTCMAddress](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_tcm.c#L80).
- Caller/control-hook installation: `src/main/func_0200ff74.c:24`: `u32 dtcm = func_020082bc();`.

### func_020082d0 → OS_EnableProtectionUnit

No-argument assembly sets CP15 control protection-unit enable bit 0.

- Local body: `src/main/func_020082d0.s`.
- SDK implementation: [OS_EnableProtectionUnit](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_protectionUnit.c#L4).
- Caller/control-hook installation: `src/main/func_020084ac.s:25`: `bl func_020082d0`.

### func_020082e0 → OS_DisableProtectionUnit

No-argument assembly clears CP15 control protection-unit enable bit 0.

- Local body: `src/main/func_020082e0.s`.
- SDK implementation: [OS_DisableProtectionUnit](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_protectionUnit.c#L12).
- Caller/control-hook installation: `src/main/func_020084ac.s:34`: `bl func_020082e0`.

### func_020082f0 → OS_SetDPermissionsForProtectionRegion

Clear-mask/flags arguments update CP15 data access-permission register c5,c0,2 exactly as SDK os_protectionRegion.c.

- Local body: `src/main/func_020082f0.s`.
- SDK implementation: [OS_SetDPermissionsForProtectionRegion](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_protectionRegion.c#L63).
- Caller/control-hook installation: `src/main/func_02010b5c.c:11`: `func_020082f0(0xf000, a != 0 ? 0x1000 : 0x5000);`.

### func_02008304 → OS_SetProtectionRegion1

One region-encoding argument is written to CP15 protection region 1 register c6,c1,0.

- Local body: `src/main/func_02008304.s`.
- SDK implementation: [OS_SetProtectionRegion1](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_protectionRegion.c#L106).
- Caller/control-hook installation: `src/main/func_02007d40.c:22`: `func_02008304(0x200002b);`.

### func_0200830c → OS_SetProtectionRegion2

One region-encoding argument is written to CP15 protection region 2 register c6,c2,0.

- Local body: `src/main/func_0200830c.s`.
- SDK implementation: [OS_SetProtectionRegion2](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_protectionRegion.c#L112).
- Caller/control-hook installation: `src/main/func_02007d40.c:23`: `func_0200830c(0x23e0021);`.

### func_02008b18 → OS_EnableInterrupts

No-argument assembly clears CPSR IRQ-disable bit and returns its prior state exactly as SDK os_system.c.

- Local body: `src/main/func_02008b18.s`.
- SDK implementation: [OS_EnableInterrupts](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_system.c#L4).
- Caller/control-hook installation: `src/main/OSi_IdleThreadProc.c:8`: `func_02008b18();`.

### func_02008b58 → OS_DisableInterrupts_IrqAndFiq

No-argument assembly sets CPSR IRQ/FIQ-disable bits and returns their prior masked state.

- Local body: `src/main/func_02008b58.s`.
- SDK implementation: [OS_DisableInterrupts_IrqAndFiq](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_system.c#L41).
- Caller/control-hook installation: `src/main/func_0200695c.c:16`: `old = func_02008b58();`.
- Caller/control-hook installation: `src/main/func_020069e0.c:15`: `old = func_02008b58();`.

### func_02008b6c → OS_RestoreInterrupts_IrqAndFiq

One state argument replaces CPSR IRQ/FIQ-disable bits and returns their previous masked state.

- Local body: `src/main/func_02008b6c.s`.
- SDK implementation: [OS_RestoreInterrupts_IrqAndFiq](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_system.c#L50).
- Caller/control-hook installation: `src/main/func_0200695c.c:26`: `func_02008b6c(old);`.
- Caller/control-hook installation: `src/main/func_020069e0.c:27`: `func_02008b6c(old);`.

### func_02008b84 → OS_GetCpsrIrq

No-argument assembly returns CPSR IRQ-disable bit 0x80 exactly as SDK os_system.c.

- Local body: `src/main/func_02008b84.s`.
- SDK implementation: [OS_GetCpsrIrq](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_system.c#L60).
- Caller/control-hook installation: `src/main/PMi_WaitBusy.c:20`: `if (func_02008b84() == 0x80) {`.

### func_02008b90 → OS_GetProcMode

No-argument assembly returns CPSR processor mode bits 0x1f exactly as SDK os_system.c.

- Local body: `src/main/func_02008b90.s`.
- SDK implementation: [OS_GetProcMode](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_system.c#L67).
- Caller/control-hook installation: `src/main/OSi_RescheduleThread.c:38`: `if (data_0211e9a4.f26 != 0 || func_02008b90() == 0x12) {`.

### func_02008ba8 → OS_WaitVBlankIntr

No-argument routine performs the SDK brief BIOS wait then OS_WaitIrq with clear=true and VBlank mask 1.

- Local body: `src/main/func_02008ba8.c`.
- SDK implementation: [OS_WaitVBlankIntr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_system.c#L112).
- Caller/control-hook installation: `src/main/func_0201edbc.c:34`: `func_02008ba8();`.
- Caller/control-hook installation: `src/main/func_0201edbc.c:37`: `func_02008ba8();`.
- Caller/control-hook installation: `src/main/func_0201edbc.c:38`: `func_02008ba8();`.

## SDK alias correction (inspection of the interrupted snapshot)

# SDK pass04: cartridge unlock alias and case-fold audit

The failed move is caused by two genuine NitroSDK function spellings that differ only by letter case. The original proposal correctly identified both SDK symbols, but its validation omitted case-insensitive destination-path collision checking. In this checkout, OS_UnlockCartridge.c and OS_UnLockCartridge.c resolve to the same file (samefile is true).

## Verified distinct roles and signatures

| ROM address / original symbol | Exact SDK declaration | Verified role | Corrected final name |
| --- | --- | --- | --- |
| 0x02006a4c / func_02006a4c | s32 OS_UnlockCartridge(u16 lockID) | Actual implementation: OSi_DoUnlockByWord(lockID, cartridge lock at 0x027fffe8, OSi_FreeCartridgeBus, TRUE). It validates/releases the lock and returns the result, with IRQ and FIQ exclusion. | OS_UnlockCartridge |
| 0x02006a6c / func_02006a6c | asm s32 OS_UnLockCartridge(u16 lockID) | Separate 12-byte entry containing a literal load of OS_UnlockCartridge followed by bx. It forwards the one lock-ID argument in r0 and the returned status without alteration. | OS_UnlockCartridgeAlias |

The exact upstream mixed-case spelling is **OS_UnLockCartridge**. **OS_UnlockCartridgeAlias** is an intentionally descriptive, filesystem-distinct name for that entry, not a claim that the SDK used the Alias suffix. No unsupported historical/legacy distinction is inferred.

Primary implementation: [os_spinLock.c, OS_UnlockCartridge and OS_UnLockCartridge](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/os/src/os_spinLock.c#L213). The same source has analogous spelling aliases OS_UnlockByWord/OS_UnLockByWord and OS_UnlockCard/OS_UnLockCard. Pass04 proposes only the canonical Unlock spelling for those other two APIs, so it does not introduce those analogous pairs.

## Actual partially renamed source inspected

- Naming worktree src/main/OS_UnlockCartridge.c contains the implementation described above and declares one u32 argument in its matched C representation.
- Naming worktree src/main/func_02006a6c.c contains a one-u32-argument forwarding draft named OS_UnLockCartridge.
- Naming worktree src/main/func_02006a6c.s exports OS_UnLockCartridge and contains the exact literal-load/bx alias to OS_UnlockCartridge. This preserved assembly, rather than the forwarding draft alone, proves the separate entry and role.
- Naming worktree config/usa/arm9/symbols.txt maps OS_UnlockCartridge to 0x02006a4c, size 0x20, and OS_UnLockCartridge to 0x02006a6c, size 0xc.

The SDK signatures use u16 lockID; the existing matching C declarations use u32. Both entries have the same one-register ARM argument/return ABI. This naming correction does not change any declaration, source, instruction or relocation target.

## Corrected proposal and audit

Only the func_02006a6c row changes in sdk_extra_04_corrected_out.tsv: final name OS_UnlockCartridgeAlias, verdict fix, with the exact upstream spelling recorded in its reason. All other 59 rows are identical to the original input.

The full 60-row pass was audited by ASCII identifier case-folding against:

1. All final names within the pass.
2. Every current naming-worktree config/usa/arm9/**/symbols.txt symbol, accounting for its owning ROM address.
3. Every other accepted completed/queued out/verified TSV, comparing original symbol ownership as well as final spelling.
4. Existing naming-worktree source filenames, including .c, .s and .thumb.c targets.

The only distinct-owner case-fold collision is this cartridge pair. No analogous collision was found among the remaining proposed names. After projecting the single corrected alias name, there are zero internal, config, queued-output or target-path collisions.

The currently broken mixed-case alias also appears unchanged in landing7_verified.tsv and landing7_extra_verified.tsv; these are preserved failed inputs. The audit records them as known instances of this same collision. Current config still has the bad mixed-case alias, so it naturally conflicts with the canonical spelling until the correction is applied; the report distinguishes that transitional state from the collision-free corrected final projection.

No rename tool was run against the partially applied production state, and no production file, git state or original failed TSV was edited. This report is naming evidence, not a recovery mutation.

## Preserved input proof

Original sdk_extra_04_out.tsv SHA-256: `941633a53a090389d43027f1535e31c9675a9662014f081dfe87e7f7f1ab1983`.

Corrected sdk_extra_04_corrected_out.tsv SHA-256: `bfca12d7fc9bcdfc1eb429ceb2c01599e33def4caadd6098896020b60544d7af`.

Machine-readable details: sdk_extra_04_casefold_audit.json.

## Game global state

# Game mutable-state naming evidence

Read-only investigation; no source/config edits, builds, git mutations or ROM-byte extraction. Every accepted symbol is `kind:bss` in main `config/usa/arm9/symbols.txt`. Zero-initialized memory was not treated as extracted data.

Exoskeleton scan: known source files already expose named scene, map, event, heap and UI APIs. Assumed the address labels represented standalone objects; verification refuted this for scene parameters, message ids, heap counts/sizes/list heads/ids, and several UI controls. Accepted rows describe whole records or exact interior aliases. Confidence high for accepted ownership, lower for withheld tails/fields.

Each five-column output row includes its constructor/reset and consumer evidence. Source files are one function each at `src/main/<function>.c`; old function names remain accurate at this snapshot, though another agent may rename them later. All layout offsets are hex when prefixed0x or described hex. Bare textual `14hex` means0x14.

Verified pool model: `Pool_AllocEntry.c` declares `Pool {u8 *p[0x11];u32 n[0x11]}`. Entry stride0x14 with used bit at+0x10. Game graphics heap descriptors are five words base,size,freeList,usedList,id, stride0x14; `func_02086284` resets base/size and frees lists at+8/+c. These models are read before naming their instances.

Accepted record envelopes are source usage envelopes, not assumptions that every dsd label terminates a C object. Thus gHeapEntryPools covers0x0212f054..0x0212f0dc despite the interior count label0212f098; resource equivalent covers02132eb4..02132f3c despite count alias02132ef8. gMapControl is12 bytes and gEventScriptManagerControl is8; neither is named as merely its first pointer.

Completion checks are identity/extent/reference checks only. No compile check is appropriate because this task produces proposals without source edits. Unresolved candidates are recorded separately.

## Additional model checks

`Task_Create.c` third argument is stack size (`stk`): nonpositive means direct callback task, positive allocates coroutine context/header plus stack. Therefore the gSceneTable+4 alias is **gSceneTaskStackSizes**, not generic parameters. `func_0201f3a8.c` registers each scene with0 or0x2000.

`func_02113fd4.c` shows gResourceHeapArena second word is **remaining bytes**, decremented before returning base+remainingBytes. It is not immutable total arena size.

`func_020864ac.c` and `func_020865d0.c` confirm heap+8 holds free-region list and+c allocated-region list; pool entry allocation describes bookkeeping nodes, not client resource bytes.

`func_02008c78.c` terminates through OSi_DoResetSystem after stopping DMA, masking IRQs and updating reset parameter. Combined with held PAD mask0x30c and inhibition-mask helpers this establishes the four-byte soft-reset control owner without relying on nearby names.

`func_020a22e8.c` independently establishes four sub-background character heaps by adding offsets to G2S_GetBG0CharPtr..G2S_GetBG3CharPtr; `func_020a21fc.c` maps indices0..3 to transfer classes0x14..0x17.

`func_020d6cec.c` increments fog-effect count before effect initialization; `func_020d6f44.c` clears fog density/layer flags and decrements it. No rendering-enable semantics are assumed for the counter.

## Exclusions and verification

41 accepted symbols are unique, have unique proposed identifiers and are all still `kind:bss` in main. Searched all existing research TSVs (excluding inputs/unresolved) for accepted old symbols: no overlap. Existing `tools/renames.txt` and all completed/queued `*_out.tsv` were excluded before selection. sdk_state_01 and sound_extra_01 globals are not duplicated.

No assembly/scoped schema was modified. Unresolved records explicitly retain evidence for unknown tails and overlapping aliases; no zero-filled ROM interpretation was used. All assumptions affecting accepted names were resolved from models and consumers; remaining ownership/extent uncertainties are confined to unresolved rows.

## Sound leads

```tsv
symbol	status	role_or_gap	evidence	next_lead
func_0209cfb4	supported-over-cap	EventScript packed stream drain request	Calls EventAudio_IsStreamActive; when active invokes02020b00 and returns0x26; EventScript_UpdateTask status38 polls02020ae4 then02020b14.	Candidate EventScript_OpDrainStream; excluded solely by60-row cap.
data_02127778	withheld-channel-semantics	Second IMA decoder predictor/index record	020201e8 passes it for output workspace+0x2480;02020288 maps that to hardware channel1 ring+0x480.	Verify primary SND_SetupChannelPcm pan encoding before assigning left/right. Preserve whole8-byte record.
data_02127780	withheld-channel-semantics	First IMA decoder predictor/index record	020201e8 passes it for output workspace+0x2c80;02020288 maps that to hardware channel0 ring+0x1480.	Verify primary SND_SetupChannelPcm pan encoding before assigning left/right. Preserve whole8-byte record.
data_02127768	supported-over-cap	Loop snapshot for decoder record02127778	02020288 copies both predictor/index words when loop-start window is entered and restores them at loop end.	Name together with02127778 after channel identity settled.
data_02127770	supported-over-cap	Loop snapshot for decoder record02127780	02020288 copies both predictor/index words when loop-start window is entered and restores them at loop end.	Name together with02127780 after channel identity settled.
data_021277c0	header-role-known	Whole16-byte actual RIFF IMA file header	02020984 reads exactly0x10 bytes;02020b68 usesword+0xc for timer calculation;02020984 checksword+8==IMA-space.	Suitable gAudioStreamFileHeader after primary field interpretation; pointer021277d0 names the separate marker header.
data_021277d8	supported-over-cap	Loop end sample boundary	02020984 derives from selected marker index;02020288 tests boundary against decoded sample position and restores loop snapshot.	Candidate gAudioStreamLoopEndSample; independent field not generic stream duration.
data_021277dc	supported-over-cap	Loop start sample boundary	02020984 derives from selected marker index;02020288 snapshots decoder/offset state for containing sample window.	Candidate gAudioStreamLoopStartSample; preserve custom marker format.
data_021277e8	supported-over-cap	Alarm-toggled ring half index	020207b4 toggles modulo2;02020760 compares against last worker-serviced index before refilling.	Candidate gAudioStreamAlarmBufferIndex.
data_021277ec	supported-over-cap	Worker-serviced ring half index	02020760 refills the previous index then updates it from alarm index;02020fac waits until zero for pause boundary.	Candidate gAudioStreamRefillBufferIndex.
data_02127cf8	do-not-name-as-stack	Stack-top address also starts unrelated data symbol	02020818 passes address as0x400-byte thread stack top;02023118 passes address+4 to list removal for another subsystem.	Determine true symbol envelope; rename thread object only, not this stack-top label.
data_0212f27c	do-not-name-as-sound-owner	Overlapping broad draft type crosses other symbol boundaries	Common wrappers declare padding0x20 then4pointers, but table begins its own symbol0212f29c; separate symbols0212f280/28c/290 lie inside broad draft.	Keep common sound ownership limited to whole four-pointer symbol0212f29c.
master/pc.bin	resource-extraction-lead	Packed game resource store containing common SDAT files	NitroFNT identifies master/pc.bin and master/pc.idx; src0201fa3c decodes9-byte hashed directory metadata into offsets and lengths.	Decode pc.idx and path hash0201f590 to extract actual common SDAT; do not claim inspected SDAT payloads from literal paths alone.
```

## SDK state leads

```tsv
data	data_0211e940		unresolved	Exact OSi_IrqCallbackInfo[0].enable field alias at table+4, viewed with12-byte stride by OSi_IrqCallback; do not call it a contiguous flag array. Defer semantic strided-member alias naming.
data	data_0211e944		unresolved	Exact OSi_IrqCallbackInfo[0].arg field alias at table+8, viewed with12-byte stride by OSi_IrqCallback; not a separate argument array. Defer semantic alias naming.
data	data_0211e970		unresolved	Existing BSS label equals timerCallback[0].enable, four bytes after the verified timer-tail table alias. No source references in current C/s; inspect relocation consumers before proposing useful alias.
data	data_0211e974		unresolved	Existing BSS label equals timerCallback[0].arg, eight bytes after timer-tail table alias. No source references in current C/s; do not create a fake independent table.
data	data_0211fd80		unresolved	BSS alias is commandPool+0xd20 = &commandPool[140], in middle of256*24-byte pool. Its only source view writes +0xac8, which is actually commandPool[255].next at20848. No useful non-offset name for this arbitrary middle view; retain unresolved and prefer future scoped extern-view repair.
data	data_02120a50		unresolved	Exact PMData16[0].buffer at registerResults+4, read through stride8 array view in PM FIFO callback. Not a contiguous pointer table; avoid renaming whole grouped register records as only their first pointer.
data	data_02120a74		unresolved	RTC unit observed in init/read-time/FIFO decoder; grouped inited,lock,callback,output pointers,request kind,step,alarm callback,last result through0a9c. Need primary RTC implementation and complete extent/neighbor ownership verification; current SDK tree has no libraries/rtc/src/rtc.c at guessed path.
data	data_02120a78		unresolved	RTC waiting loop polls this lock alias and initializer clears base+4; defer until whole RTC record and primary declarations verified. Not a free-standing initialized flag.
data	data_02120ac0		unresolved	CARD common command-argument buffer. CARDi_InitCommon candidate clears/flushes0x60 bytes and installs in common.cmd; primary cardi_arg appears aligned32. Need inspect actual CARDiCommandArg declaration and all client uses before final name.
data	data_02120b20		unresolved	CARDiCommon candidate contains lock-owner,target/refcount,thread,flags,callbacks,transfer state; initializer agrees with SDK card_common.c and uses thread stack ending21140. Need actual private CARDiCommon definition and full extent including state through21140.
data	data_02121140		unresolved	CARD worker stack high alias: CreateThread receives21140 as high, size400; same address also used by ROM read transfer bookkeeping via a separate source view. Must prove actual grouped ownership/extent at shared boundary before naming; never assume this symbol itself is the stack.
data	data_02121160		unresolved	CARD ROM read state/cache candidate read by ReadRom and helper functions; extent looks220 bytes before pull-out unit21380. Need card_rom.c/private CARDiRomStatus declaration and determine whole record versus scratch buffer before assigning name.
data	data_02121380		unresolved	CARD pull-out unit with callback and occurred flag; exact SDK card_pullOut.c available. Check full local bodies and boundary21388 before naming whole grouped state.
data	data_02121388		unresolved	Cartridge-bus work state used by functions107fc,10904,10b5c; verify actual SDK CTRDG primary structure and ownership instead of borrowing adjacent card meanings.
```

## SDK function leads

```tsv
symbol	lead_only	observed_local_evidence	remaining_verification
func_020064d0	Default no-op IRQ handler candidate	Matched no-argument function is empty; DTCM IRQ table uses a default handler alongside verified DMA/timer trampolines.	Read all installing table entries and compare exact SDK OS_IrqDummy; a no-op body alone is insufficient.
func_02007740	Emulator detection predicate candidate	Matched body returns zero and the sound command support probe treats a nonzero value as emulator operation.	Verify production-build specialization of OS_IsRunOnEmulator and independent callers before accepting the label.
func_02007bd4	Wait for VCOUNT zero helper	Preserved assembly saves/disables IME, polls VCOUNT until zero, then restores IME.	Compare exact OSi_WaitVCount0 source and OS_Init invocation; omitted at 60 cap.
func_02008314	Exception initialization	Matched body validates an existing exception-vector address, installs fallback handlers when absent and clears a handler-enable field.	Read complete SDK exception initialization and actual model fields before applying exact API name.
func_02008384	Exception entry trampoline	Preserved assembly calls an existing handler when present, saves registers to a fixed stack and routes abort/undefined modes.	Compare complete primary exception entry implementation and vector installation ABI.
func_02008408	Exception save/display dispatcher	Preserved assembly preserves r0/lr and invokes two exception helpers.	Verify called helper identities from full exception pipeline rather than naming from this wrapper alone.
func_0200841c	Exception context capture	Preserved assembly saves exception/user registers, CPSR/SPSR and stack metadata into the exception work record.	Compare exact SDK context record and capture implementation, including processor-mode transitions.
func_020084ac	User exception callback bridge	Preserved assembly tests callback presence, switches mode/stack, toggles MPU around user callback and restores prior state.	Compare full primary exception-display/callback contract and work-record fields.
func_02008528	Timer reservation bit setter	One timer index sets its bit in a u16 bitmap used by verified alarm and timer-tick initialization.	Read SDK timer reservation helper and all ownership users before exact internal label.
func_02008544	Tick system initialization	No-argument body reserves timer0, clears 64-bit tick state, programs timer0 and installs an overflow callback.	Compare complete SDK OS_InitTick and timer reservation/callback ABI.
func_020085bc	Tick initialization flag getter	No-argument body returns the u16 tick-use flag set by the timer0 initializer.	Compare SDK OS_IsTickAvailable and independent consumers; beyond this pass cap.
func_020085cc	Timer0 tick-overflow callback	No-argument body increments the high tick count, optionally restarts timer0 and reinstalls its callback.	Compare exact SDK tick callback label and ignored callback argument ABI.
func_020089e0	Alarm queue timer arranger	No-argument body handles timer1 expiry, removes the first due alarm, invokes its callback and reinserts periodic alarms.	Compare full OSi_ArrangeTimer source/callers; earlier source comparison supports this lead, beyond cap.
func_02008ad0	VCOUNT alarm subsystem initialization	No-argument body initializes a state record and disables IRQ mask 4 after clearing queue/counter fields.	Read actual VAlarm record and complete SDK initializer to confirm exact label.
func_02008dd4	Leading-zero count helper	One u32 argument is processed by ARM CLZ then returned.	A descriptive count-leading-zeros name is supported; establish source/header label and callers before exact SDK spelling.
```

## Game state leads

```tsv
data_02128f94	SpriteResource shared configuration	02040630 writes word0; SpriteResource_LoadArchiveIndexes writes CG/SST index pointers+4/+8 consumed by SpriteResource_InitCache. Next BSS label+10hex but no fourth-word consumer found. Leave entire record until mode/unused-tail extent is established; do not name as only CG index.
data_0212f27c	Shared UI and sound resources group	UiColor_Get sees count+0 and color pointer+8;020a4d78 loads color/icon resources+8,+14,+18,+1c;020a4868 loads face index+c; Sound helpers access common players+20..2c (already separately queued0212f29c). Cannot safely name aggregate by its initial color count.
data_0212f280	UI layout handle alias	Within preceding resource group at+4; many scene constructors store UiLayout_Load and destructors release020a3924. Group extent/alias ownership needs explicit schema before accepted naming; not separate wireless-only/world-map-only ownership.
data_0212f28c	Second shared UI layout handle	Within0212f27c+10hex. EventScript_UpdateTask loads alternate layouts and02088994 releases; alias overlaps source views treating other fields as common-resource group. Avoid scene-specific label.
data_0212f034	Scene projection parameters	020a0810 writes u16+0;020a0800 writes s32+4/+8; Scene3D_SetupProjection forwards them to ov000_01ffd158. Sixteen-byte symbol interval but final word unknown; need target transform model to name meaningful fields/whole record.
data_021315e4	Map screen layer state pointer	020d5aa8 installs caller-owned98hex-byte state, initializes two slots+18/+28 and load-state+44; Scene3D_DrawScreenLayers draws each;020d5f44 releases texture/buffers and nulls pointer. BSS interval8 but only first word referenced; additional word/parent record needs resolution before whole-record proposal.
data_021316a4	Help window task slot	Reset,close and teardown clear standalone word and Task_Kill nonzero value; no nonzero writer found in direct references. Do not call an active task handle before locating ownership assignment.
data_021316a8	Help window current request	Typed6-byte {u16 contentId,s8 x,s8 y,u16 modeFlags} record assigned by020e1494/020e1708 and cleared by init/close; symbol intervalchex, unknown remaining bytes. Preserve request layout for future record audit.
data_021310b0	Battle unit table	Battle_GetUnitTable exposes buffer;020b8c0c inserts and020b8c48 removes across18 pointers; many property/filter consumers confirm units. Next symbol+4chex leaves4 bytes after18 pointers; no direct clear/constructor found. Withhold until trailing word and reset ownership are understood.
data_02126168	Scene stack depth candidate	Only0201f1f4 initializes1 alongside pointer0212618c to array0212616c. No push/pop use found, so stack/depth role remains unestablished.
data_0212616c	Scene state array candidate	0201f1f4 clears first8 bytes and writes scene at+4 through0212618c; bounding interval20hex. No other direct references establish full entry count or role.
data_0212618c	Scene state cursor candidate	0201f1f4 installs0212616c and accesses h4 as scene id; interval8 before nextsymbol. No evidence for pointer-only vs pointer+other-field record.
data_02132634	Item-info UI control	ItemInfo_RequestRefresh and many0210e*/02111* consumers indicate item information windows, but whole control record needs its own constructor/lifecycle audit; not safely a refresh flag.
data_02131bd4	Dual-screen battle sequence callback state	Full18hex-byte init020f9b68 stores unit-slot list+8,count+c,callback+10,arg+14;020f8d00 invokes callback every15 frames and020f8edc drives extended battle sequence. Exact game feature behind callback not established, so no vague transition-state name.
data_02131c3c	Dual-screen sound archive path buffer	020f9bec copies14-byte prefix and concatenates suffix before020421f4; interval40hex. Name would be based predominantly on string/path use and needs sound owner audit; sound agent owns nearby domain.
data_021299d4	Second text-object list head alias	Exact gTextObjectLists+4;0204be6c destroys nodes and decrements count+9. Distinction between primary/deferred/auxiliary object classes not verified; preserve as unnamed alias rather than invent deferred role.
```
