# Digest, SDK and item-rendering naming evidence

Thirteenth checkpoint: 97 verified symbol names and 196 scoped SDK bindings.
Types, layout, declaration order, expressions and control flow are preserved.
Original native-format quirks and guards remain unchanged.

## Digest objects, SDK functions and complete globals

# SDK expansion pass10 evidence

40 established names: **13 keep (exact primary SDK/NitroSystem labels), 27 fix (21 descriptive private-function aliases and six descriptive whole globals), 0 drop in the accepted output**. There are34 function owners and six globals. The count is deliberately below60; unresolved stubs and mixed data intervals are retained separately. No production source, config, tools or docs were edited; no Git mutation, compiler or build was run.

## Digest routines: named primary objects and every relocation

The original SDK repository includes its own compiled digest library: [libdgt.a](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/dgt/prebuilt/libdgt.a). It is stored as `sdk_extra_10_reference/sdk_dgt_libdgt.a`, with URL/SHA256 in the manifest. Extracted archive members are checked against the original archive payload on every audit run. This is primary named object implementation evidence, not merely recognition of SHA-1 constants.

`sdk_extra_10_dgt_audit.py` parses the actual ARM ELF sections, symbols and RELA records, compares original ROM bytes and validates all relocation targets. The audit reports **zero differences outside relocations for all six functions; every one of12 relocation targets resolves correctly**. No relocation is simply ignored without checking its target.

| Original | Primary member/symbol | ROM code bytes | Proof |
|---|---|---:|---|
| func_0200ce4c | hash2.o / DGT_Hash2Reset |80| Entire code and literal pool identical; no relocations. |
| func_0200ce9c | hash2.o / DGT_Hash2SetSource |340| Four PC24 branches resolve to MI_CpuCopy8; one ABS32 literal resolves to the exact primary message-block function-pointer object. |
| func_0200cff0 | hash2.o / DGT_Hash2GetDigest |508| PC24 resolves to MIi_CpuClear32 and ABS32 to the same block-processor pointer; all remaining bytes equal. |
| func_0200d1ec | hash2.o / DGT_Hash2CalcHmac |148| PC24 resolves to HmacCalc; four ABS32 values resolve to the exact28-byte descriptor initializer and the reset/update/final functions. |
| func_0200d280 | hmac.o / HmacCalc |440| Entire six-argument implementation is byte-identical, with no relocations. Descriptive project alias Dgt_ComputeHmac is used for this private generic helper. |
| func_0200d44c | sha1s-arm4cw.o / DGTi_hash2_arm4_small |640| Entire registered assembly code is identical, and its20-byte pre-entry literal pool also matches. |

**Assembly envelope:** the primary small-SHA1 symbol has section offset0x14, section size0x294 and a symbol size field0x294. That size field includes the20-byte prefix rather than describing640 bytes from the entry. This investigation does not read past the section or pretend that field is a640-byte symbol size. It compares entry0x14 through section end (640 bytes) to the actual registered ROM function, and independently verifies **the entire660-byte primary text section**, including20 pre-entry bytes, against ROM0x0200d438..0x0200d6cc. The original code loads those preceding constants PC-relatively. The registered `.s`, not its unregistered C draft, is authoritative. Both source files may be renamed, explaining35 planned source moves for34 function owners.

**Public contracts:** primary `sdk_dgt_dgt.h` declares reset(context), update(context,source,unsigned-long length), final(context,digest) and HMAC(digest,source,int length,key,int keyLength). The unsafe ARM context is104 bytes: five state words, low/high bit lengths, buffered-byte count,64-byte buffer and two dummy words. The actual reset initializes the first32 bytes exactly as the named object; update/final use the corresponding fields. The HMAC wrapper allocates that context,20-byte intermediate digest and28-byte generic descriptor; all four function/template relocations validate. The actual `FSi_CompareDigest.c:19` call supplies output,overlay data,length,key,key length in that order. Widths are target ARM32; host unsigned-long size is not used to infer the ABI.

The generic six-argument helper takes output,message,message length,key,key length,descriptor. Its28-byte descriptor contains digest length,block length,context,digest scratch,reset,update,final. The complete primary object matches long-key hashing,0x36/0x5c pads and inner/outer digest processing. `Dgt_ComputeHmac` is explicitly descriptive; it is not claimed as an exported SDK spelling. The internal assembly processor uses context/source/byte length, updates five state words and consumes64-byte blocks, matching its actual function-pointer callers and primary named implementation.

**Rejected pointer ownership:** `data_0211b9b0` is not accepted. `sdk_extra_10_rejected_pointer_audit.json` verifies its entire52-byte configured interval against primary hash2.o `.data` section6, including all nine relocated pointers and every target's content. It consists of a4-byte block-processor pointer and three independent16-byte test arrays (`DGTi_Hash2ResultArray`, `DGTi_Hash2SampleArray`, `DGTi_Hash2RepeatCount`). A name for just the first pointer would misrepresent the complete configured interval. Likewise `data_02119420` spans84 bytes, while the proven HMAC call uses only the first28-byte descriptor; it is not named as one whole record.

## Foundation and sound implementation/model checks

**Expansion heap internals:** all six private helpers match primary expheap.c and the established36-byte common header,20-byte expansion header and16-byte block header. Region extraction subtracts the stored7-bit alignment and includes header plus blockSize. Initialization writes EXPH, default allocation mode/group, one complete free block and an empty used list. Allocation splits leading/trailing fragments only when they can hold a16-byte header plus minimum4-byte payload, clears the consumed span when requested, and records direction,padding and group in the new used block. Head and tail searches use opposite iteration/alignment directions and the actual first-fit/smallest-block feature bit. Recycling merges physically adjacent free blocks on each side and reinserts a correctly initialized free header. Actual public allocation/free callers pass common-header+0x24 to helpers expecting the expansion-header view.

The primary private splitter takes NNSiFndExpHeapHead *pEHHead, consistent with its expansion-header fields. Actual callers pass common heap base+0x24, matching that primary contract and the local expansion-header view. Only a descriptive private helper name is proposed; existing types and views remain untouched.

**Low-level streams:** primary stream.h defines the92-byte NNSSndStrm: link0, pre/post sleep callback records8/0x14, format0x20, active/start flags0x24, volume0x3c, alarm0x40, channel mask0x44, channel count0x48 and channel numbers0x4c. Free-channel, start, stop and volume APIs match those exact fields and complete bodies. Force-stop additionally removes sleep callbacks and synchronizes driver commands before releasing the alarm/list state. The private descriptive aliases distinguish these helpers from public API functions. Per-channel volume combines with stream volume before the driver's packed volume/shift calculation.

**Single-wave data:** primary SNDWaveArc is60 bytes before its offset table. Table-only loading keeps original file offsets in a second table after the first waveCount words. LoadSingleWave uses those original offsets, derives the last wave's end from fileHeader.fileSize, allocates callback-owned storage plus32 reserved bytes, reads exactly that file span, stores cache range and installs its resident pointer. The four-word callback receives allocation,size,waveArc,waveNo and clears only a still-matching installed address before invalidating the byte range. The separate table callback clears matching archive FAT residency and destroys wave-archive links without invalidating fictitious loaded waveform bytes.

Primary SNDInstData has PCM type1 and a parameter wave pair (sample index,archive slot); LoadSingleWaves traverses actual bank instrument entries and loads only PCM samples with the requested archive slot. **Structure return ABI:** primary SND_GetFirstInstDataPos returns an8-byte position. At ROM0x0201ce30 the caller passes its stack output address inr0 and preserves incoming bank inr1 through that call; it then copies both result words and traverses via SND_GetNextInstData. Thus the one-pointer draft declaration does not erase the bank argument or change the actual SDK structure-return contract. Raw instructions are in `sdk_extra_10_abi_disassembly.txt`.

**Sequence startup:** primary player setup iterates32 player definitions, configures playable count/channel mask and creates exactly each requested number of heaps. The two public start wrappers match their two- and six-argument signatures and all null/default checks. Private StartSeq has six arguments; StartSeqArc has eight, with info/resident archive and sequence numbers passed in the original stack order. Both allocate a sequence player, obtain its player heap, load required bank/waves, release the player on failure, start from the correct baseOffset/entry offset and install volume/channel priority and sequence identity. No extra public wrapper is invented for the private implementations.

**Archive stream players:** primary sndarc_stream.c defines the complete372-byte record, including its92-byte stream,72-byte FSFile,64-byte file info,16-byte fader, six ADPCM states, playback flags/counters, channel-reference count, callbacks, handle and file/memory function pointers. SDK_THREAD_INFINITY supplies the8-byte thread queue used in the72-byte FSFile; file.h and thread.h snapshots establish that model. The local record views agree at fader0xe8, playback flags0x110, finishCounter0x114, prepareFlag0x118, allocation count0x120, handle0x14c, volume0x15c, close function0x168 and cancel function0x170.

Main visits four records, starts prepared streams, applies the fader/initial/external-volume decibel sum and force-stops completed/faded players. The private helpers match handle release; both-worker mutex acquisition/cancel/stop/shutdown; channel reference counting; closing input and removing queued commands; and IRQ-protected recycling of matching command nodes. Primary warnings/debug assertions vanish in the final build; no warning or additional behavior is attributed to the ROM. No types, bitfields, declarations or logic are changed.

## Complete globals and aliases

All six data names are descriptive gCamelCase aliases for primary static objects, not claims of exported SDK spelling. `sdk_extra_10_globals.json` records ARM32 model sizes/offsets and every configured boundary. There are **no interior configured aliases** in any accepted extent, and the next configured symbol exactly equals each model endpoint.

| Original | Proposed alias | Complete extent | Ownership evidence |
|---|---|---|---|
| data_02124d70 | gNnsCurrentSoundArchive |[0x02124d70,0x02124d74),4 bytes| Primary static sCurrent; initializer and set/get-current APIs read/write this pointer. |
| data_02124d74 | gNnsWaveArchiveHeaderScratch |[0x02124d74,0x02124db0),60 bytes| Primary static SNDWaveArc waveArcHeader; actual loader reads exactly0x3c bytes and uses waveCount at0x38. |
| data_02123dcc | gNnsSequenceFreeList |[0x02123dcc,0x02123dd8),12 bytes| Complete NNSFndList sFreeList; player init populates it, allocator removes entries and release returns entries. |
| data_02123dd8 | gNnsSequencePriorityList |[0x02123dd8,0x02123de4),12 bytes| Complete NNSFndList sPrioList; insertion orders ascending priority, allocation takes lowest-priority candidate. |
| data_02123de4 | gNnsSequencePlayers |[0x02123de4,0x02124224),1088 bytes| Complete primary sSeqPlayer[16],68-byte stride; actual init/stop-by-owner loops traverse all16 records. |
| data_0212544c | gNnsArchiveStreamPlayers |[0x0212544c,0x02125a1c),1488 bytes| Complete primary sStrmPlayer[4],372-byte stride; actual main loop advances all four complete records and consumes modeled state/callbacks. |

The scratch loader's draft spells the scratch address as `data_02124d70 + 4`, an address crossing from the preceding pointer label. This does **not** make the pointer own the scratch record: the separate configured symbol0x02124d74, exact60-byte read, primary static object and model establish its independent ownership. Both globals retain their existing declaration types; only identifiers are proposed.

## Primary definition and real caller index

Primary sources, headers, named objects and SHA256 are recorded in `sdk_extra_10_reference/manifest.json`. The index below refers to their complete locally preserved implementations. `sdk_extra_10_primary_definitions.json` and `sdk_extra_10_callers.json` retain actual caller/registration snippets. Digest binary entries refer to their named archive member/symbol and the object audit rather than fabricating source definition lines.

| Original | Final name | Primary implementation or object | Actual caller/consumer | Proof |
|---|---|---|---|---|
| `func_0200ce4c` | `DGT_Hash2Reset` | [hash2.o / DGT_Hash2Reset](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/dgt/prebuilt/libdgt.a) | `src/main/func_0200d1ec.c:23` | Primary named object and all 80 ROM bytes match the one-context SHA-1 reset API and header signature. |
| `func_0200ce9c` | `DGT_Hash2SetSource` | [hash2.o / DGT_Hash2SetSource](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/dgt/prebuilt/libdgt.a) | `src/main/func_0200d1ec.c:24` | Primary named 340-byte object matches every nonrelocation byte and all five resolved relocations; context/source/length ABI matches header. |
| `func_0200cff0` | `DGT_Hash2GetDigest` | [hash2.o / DGT_Hash2GetDigest](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/dgt/prebuilt/libdgt.a) | `src/main/func_0200d1ec.c:25` | Primary named 508-byte object matches every nonrelocation byte and both target relocations; context then output ABI matches header. |
| `func_0200d1ec` | `DGT_Hash2CalcHmac` | [hash2.o / DGT_Hash2CalcHmac](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/dgt/prebuilt/libdgt.a) | `src/main/FSi_CompareDigest.c:19` | Primary named 148-byte object matches with all five relocations resolved, proving digest/source/length/key/keyLength argument order. |
| `func_0200d280` | `Dgt_ComputeHmac` | [hmac.o / HmacCalc](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/dgt/prebuilt/libdgt.a) | `src/main/func_0200d1ec.c:26` | Descriptive alias for primary HmacCalc; entire 440-byte six-argument digest descriptor implementation equals ROM. |
| `func_0200d44c` | `DGTi_hash2_arm4_small` | [sha1s-arm4cw.o / DGTi_hash2_arm4_small](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/dgt/prebuilt/libdgt.a) | Indirect call via primary block-processor pointer | Primary assembly symbol code from offset 20 to section end matches all 640 ROM bytes; actual callback takes context/source/byteLength. |
| `func_0201a9cc` | `ExpHeap_GetAllocationRegion` | [nns_fnd_expheap.c:128](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/expheap.c#L128) | `src/main/NNS_FndFreeToExpHeap.c:17`; `src/main/func_0201aaf0.c:57` | Primary static block-region helper subtracts stored alignment padding and includes the complete header plus payload. |
| `func_0201aa7c` | `ExpHeap_Init` | [nns_fnd_expheap.c:202](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/expheap.c#L202) | `src/main/NNS_FndCreateExpHeapEx.c:13` | Primary static start/end/options initializer installs EXPH header and initializes one free block, empty used list and default group/mode. |
| `func_0201aaf0` | `ExpHeap_AllocateUsedBlock` | [nns_fnd_expheap.c:236](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/expheap.c#L236) | `src/main/func_0201ac70.c:50`; `src/main/func_0201ad24.c:52` | Primary static five-argument splitter preserves viable free fragments, clears consumed memory and records direction/padding/group in a used block. |
| `func_0201ac70` | `ExpHeap_AllocateHead` | [nns_fnd_expheap.c:280](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/expheap.c#L280) | `src/main/NNS_FndAllocFromExpHeapEx.c:13` | Primary static heap/size/alignment search walks free blocks forward using first-fit or smallest-block mode and upward alignment. |
| `func_0201ad24` | `ExpHeap_AllocateTail` | [nns_fnd_expheap.c:320](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/expheap.c#L320) | `src/main/NNS_FndAllocFromExpHeapEx.c:15` | Primary static heap/size/alignment search walks backward using first-fit or smallest-block mode and downward placement. |
| `func_0201add4` | `ExpHeap_RecycleRegion` | [nns_fnd_expheap.c:360](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/expheap.c#L360) | `src/main/NNS_FndFreeToExpHeap.c:19` | Primary static heap-region recycler merges adjacent free blocks and reinserts a complete free header in address order. |
| `func_0201bbf4` | `NNS_SndStrmFreeChannel` | [nns_snd_stream.c:71](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/stream.c#L71) | `src/main/func_0201d478.c:35` | Primary stream channel release unlocks its channel mask then clears mask and channel count. |
| `func_0201bc1c` | `NNS_SndStrmStart` | [nns_snd_stream.c:171](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/stream.c#L171) | `src/main/func_0201d240.c:56` | Primary stream start sends channel/alarm timer masks and installs sleep callbacks exactly once. |
| `func_0201bc70` | `NNS_SndStrmStop` | [nns_snd_stream.c:190](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/stream.c#L190) | `src/main/func_0201d37c.c:43` | Primary stream stop delegates force-stop only when the stream is active. |
| `func_0201bc8c` | `NNS_SndStrmSetVolume` | [nns_snd_stream.c:199](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/stream.c#L199) | `src/main/func_0201d240.c:69` | Primary stream/volume setter combines stream and per-channel decibels then programs packed hardware volume/shift. |
| `func_0201bcf8` | `NnsStream_ForceStop` | [nns_snd_stream.c:255](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/stream.c#L255) | `src/main/func_0201bc70.c:7` | Descriptive alias for primary static ForceStopStrm; stops timers, removes sleep callbacks, synchronizes commands and releases stream state. |
| `func_0201bd6c` | `NnsStream_ReleaseState` | [nns_snd_stream.c:282](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/stream.c#L282) | `src/main/func_0201bcf8.c:22` | Descriptive alias for primary static ShutdownStrm; frees alarm, unlinks the stream and clears its active flag. |
| `func_0201cd00` | `NnsSndArc_DisposeWaveArchiveTable` | [nns_snd_sndarc_loader.c:481](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_loader.c#L481) | `src/main/NnsSndArc_LoadWaveArchiveTable.c:41` | Primary four-argument table disposal clears matching archive memory and destroys wave links without treating offsets as loaded wave bytes. |
| `func_0201cd20` | `NnsSndArc_DisposeSingleWave` | [nns_snd_sndarc_loader.c:493](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_loader.c#L493) | `src/main/func_0201cd68.c:28` | Primary four-argument single-wave callback clears only a matching wave address and invalidates its disposed byte range. |
| `func_0201cd68` | `NnsSndArc_LoadSingleWave` | [nns_snd_sndarc_loader.c:505](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_loader.c#L505) | `src/main/func_0201ce30.c:23` | Primary archive/wave/file/heap loader computes length from saved offsets or file size, allocates callback-owned memory and installs its address. |
| `func_0201ce30` | `NnsSndArc_LoadInstrumentWaves` | [nns_snd_sndarc_loader.c:553](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_loader.c#L553) | `src/main/NNSi_SndArcLoadBank.c:48` | Primary five-argument bank traversal loads only PCM waves whose instrument wave-archive slot matches the requested slot. |
| `func_0201cef0` | `NNS_SndArcPlayerSetup` | [nns_snd_sndarc_player.c:11](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_player.c#L11) | `src/main/SndPlayer_FinishArchiveLoad.c:41` | Primary heap-based setup configures all 32 player records and creates each requested count of player heaps. |
| `func_0201cf8c` | `NNS_SndArcPlayerStartSeq` | [nns_snd_sndarc_player.c:40](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_player.c#L40) | `src/main/SndPlayer_Start.c:35` | Primary handle/sequence wrapper resolves sequence info and delegates its default player, bank and priority. |
| `func_0201cfd4` | `NNS_SndArcPlayerStartSeqArcEx` | [nns_snd_sndarc_player.c:107](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_player.c#L107) | `src/main/SndPlayer_Start.c:37` | Primary six-argument archive sequence wrapper validates the resident entry and substitutes defaults only for negative player/bank/priority values. |
| `func_0201d080` | `NnsSndArc_StartSequence` | [nns_snd_sndarc_player.c:136](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_player.c#L136) | `src/main/func_0201cf8c.c:14` | Descriptive alias for primary private six-argument StartSeq; allocates player/heap, loads bank and sequence, rolls back failures and starts playback. |
| `func_0201d17c` | `NnsSndArc_StartArchiveSequence` | [nns_snd_sndarc_player.c:180](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_player.c#L180) | `src/main/func_0201cfd4.c:35` | Descriptive alias for primary private eight-argument StartSeqArc; loads the selected bank and starts a resident archive entry at its relative sequence offset. |
| `func_0201d240` | `NNSi_SndArcStrmMain` | [nns_snd_sndarc_stream.c:591](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_stream.c#L591) | `src/main/NNS_SndMain.c:15` | Primary no-argument update visits four stream players, handles prepare/finish state, mixes fader volume and stops completed fades. |
| `func_0201d350` | `NnsArcStream_ReleasePlayer` | [nns_snd_sndarc_stream.c:711](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_stream.c#L711) | `src/main/func_0201d414.c:46` | Primary static player release clears both handle links and active/start/play flags. |
| `func_0201d37c` | `NnsArcStream_ForceStop` | [nns_snd_sndarc_stream.c:850](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_stream.c#L850) | `src/main/func_0201d240.c:52`; `src/main/func_0201d240.c:76` | Primary static stream-player stop locks both worker mutexes, stops playback, cancels active input and shuts down state. |
| `func_0201d414` | `NnsArcStream_ShutdownPlayer` | [nns_snd_sndarc_stream.c:871](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_stream.c#L871) | `src/main/func_0201d37c.c:48` | Primary static active-player shutdown releases channels, closes input, removes both worker command lists and frees player state. |
| `func_0201d478` | `NnsArcStream_ReleaseChannels` | [nns_snd_sndarc_stream.c:902](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_stream.c#L902) | `src/main/func_0201d414.c:39` | Primary static channel release decrements allocation reference count and frees stream channels only when it reaches zero. |
| `func_0201d49c` | `NnsArcStream_RemovePlayerCommands` | [nns_snd_sndarc_stream.c:934](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_stream.c#L934) | `src/main/func_0201d414.c:41`; `src/main/func_0201d414.c:44` | Primary static command-list/player filter removes and recycles only matching player commands under IRQ lock. |
| `func_0201d50c` | `NnsArcStream_ReleaseCommand` | [nns_snd_sndarc_stream.c:991](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_stream.c#L991) | `src/main/func_0201d49c.c:42` | Primary static command recycling appends a complete command node to the free list under IRQ lock. |
| `data_02124d70` | `gNnsCurrentSoundArchive` | [nns_snd_sndarc.c:38](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc.c#L38) | `src/main/NNS_SndArcGetCurrent.c:5`; `src/main/NNS_SndArcInitOnMemory.c:30` | Complete four-byte primary current archive pointer is exactly bounded by the next scratch record and read/written by current-archive APIs. |
| `data_02124d74` | `gNnsWaveArchiveHeaderScratch` | [nns_snd_sndarc_loader.c:375](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_loader.c#L375) | `src/main/NnsSndArc_LoadWaveArchiveTable.c:31` | Complete sixty-byte primary SNDWaveArc scratch header is filled by an exact sixty-byte read and ends at the next configured symbol. |
| `data_02123dcc` | `gNnsSequenceFreeList` | [nns_snd_player.c:21](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L21) | `src/main/NnsSeqPlayer_AllocateByPriority.c:11`; `src/main/NnsSeqPlayer_AllocateByPriority.c:17` | Complete twelve-byte primary free-sequence list has exact configured bounds and receives initialized or released sequence players. |
| `data_02123dd8` | `gNnsSequencePriorityList` | [nns_snd_player.c:20](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L20) | `src/main/NNSi_SndPlayerMain.c:43`; `src/main/NNSi_SndPlayerMain.c:48` | Complete twelve-byte primary ascending-priority list has exact bounds and supplies priority-based eviction candidates. |
| `data_02123de4` | `gNnsSequencePlayers` | [nns_snd_player.c:18](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L18) | `src/main/NNS_SndPlayerStopSeqByPlayerNo.c:24`; `src/main/NNSi_SndPlayerInit.c:33` | Whole sixteen-element primary sequence-player array has 68-byte stride and exact 1088-byte configured extent with no interior aliases. |
| `data_0212544c` | `gNnsArchiveStreamPlayers` | [nns_snd_sndarc_stream.c:131](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_stream.c#L131) | `src/main/func_0201d240.c:45` | Whole four-element primary archive-stream-player array has 372-byte stride and exact 1488-byte extent with no interior aliases. |

## Exclusions, freshness and portability

The canonical decision lookup is empty: no accepted row duplicates or reverses an earlier decision, including previously dropped rows. Therefore **no strengthened-evidence prior-drop resolution** requires record reconciliation, despite these digest routines having been carried as unresolved research leads.

The latest exclusion audit examines 4264 accepted keep/fix rows plus the current naming registry. It includes Script08's57 accepted rows. There are no old-symbol/final-name conflicts and no source/object casefold conflicts against current or accepted future paths. `rename.py check` reports **40 valid,0 refused**. The source-plan audit records35 moves for34 owners because the assembly processor has both registered .s and unregistered C draft; the same-owner object path is permitted. Each owner has exactly one registered source.

Owner source hashes remain unchanged through the final audit. All30 successful primary snapshot hashes pass, including the SDK archive, and its extracted members are checked against the original bytes. The finalization and DGT audit scripts perform read-only checks against production files and write only these research artifacts. The integrator's original-ROM SHA1 gate after application remains the binary-preservation proof.

## Remaining unresolved leads

`sdk_extra_10_unresolved.tsv` explicitly retains empty stubs and mixed data intervals. No empty initializer is accepted from boot position. The52-byte pointer/test-array group,84-byte descriptor-template group, oversized root-list interval, player-array trailing gap and combined math tables remain unaccepted as whole globals. These are specific ownership gaps rather than names padded to reach a quota.

## Drop-item and item-icon rendering services

# Script08: drop-item and item-icon render services

57 proven identifiers: 53 functions and four globals, all descriptive `fix` rows in `script_extra_08_out.tsv`. Production was read-only: no source/config/registry/docs edits, Git mutations, compiler invocations or builds. Parent owns application, semantic review and the original-ROM gate. Snapshot baseline is the parent's stable checkpoint12 final107 global names plus actor120 scoped bindings.

## Evidence audit

`script_extra_08_scan.md` records the initial assumptions. The resource families are established by actual loader paths, not neighboring addresses or guessed effects. Original ROM strings independently decode as `battle/na_bin_dropitem.bin`, `menu/icon_rom/itemicon00.bhd`, `itemicon01.bhd`, `itemicon02.bhd`, `itemicon%02d.pak` and `itemicon.plt`. Source loaders use precisely those named symbols. Direct frame/quad drawing establishes each field's physical effect.

`script_extra_08_validation.json` preserves original ARM9/output digests, all symbol/config addresses, 207 frozen source/caller/dependency hashes, 53 proposed source moves, 37 other accepted queues, whole-global ownership/alias evidence, five original task-callback literal references, 13 original native-format strings/literal references, all 115 battle-native ID/pointer records and the 16 selected native entries. Every callback word matches its configured relocation and a function address. `script_extra_08_disasm.txt` contains original ARM disassembly for all 53 selected functions plus key ABI dependencies. All source references are in `script_extra_08_callers.json`; exact frozen bytes are under `script_extra_08_sources/`.

No old/final identifier overlaps the current registry or accepted queues. No previously dropped canonical decision is superseded. Full projected source/object paths have no casefold collision. The initial preflight was 56 valid/0 refused; the final 57-row result adds the proven active-instance-list predicate. No opaque terrain flag, unit category or status meaning is renamed.

## Drop-item renderer: lifecycle, loading and instance ownership

- 021031b8 `DropItemRenderer_Init` clears the full 0xf0-byte embedded renderer, updates the existing battle counter and creates its loader task. Four instance slots occupy 4*0x38=0xe0 bytes; the remaining fields are frame runtime +0xe0, draw-task handle +0xe4, active-list head +0xe8 and monotonic key counter +0xec. No meaning is assigned to the shared battle counter.
- 02103064 `DropItemRenderer_LoadTask` reads the actual drop-item frame path with the supplied task/wait context and heap-tail allocator. Failed read installs runtime=-1 and returns. Successful loading obtains runtime size, allocates/initializes its SpriteFrame runtime, allocates texture/palette destinations, retries texture/palette upload submission and yields until the graphics transfer queue no longer contains each transfer. It frees the source file, yields once, stores the runtime, creates the actual draw task and binds its renderer argument.
- Original ARM at 02103084 retains the file pointer in both r7 and r0 before calling SpriteFrame_GetRuntimeSize at 02103094. The C draft omits that argument. The returned size flows directly into Mem_AllocHeap5 despite that call's no-argument declaration. Runtime initialization at 021030c0..d0 explicitly forwards runtime/file/texture/palette in r0/r1/r2/r3. Names do not alter these drafts or types.
- 02103248 `DropItemRenderer_IsLoadFinished` tests runtime!=0. The -1 failure sentinel deliberately counts as finished; the name makes no success/readiness claim. 0210325c `DropItemRenderer_WaitForLoad` repeatedly invokes the supplied +0x0c wait callback with argument 1 until this predicate succeeds.
- 02103204 `DropItemRenderer_Destroy` kills the recorded draw task, passes the runtime to SpriteFrame_FreeRuntime under the original condition and decrements the existing battle counter. The original ARM compares handle against -1 and, only on equality, against zero before its conditional skip. Those tests cannot both be equal, matching the C draft's unusual `h==-1 && h==0` conjunction. This is preserved, not replaced by a conventional valid-handle guard or guessed failure fix.
- 02103290 `DropItemRenderer_FindFreeInstance` scans exactly four 0x38-byte slots and returns one with reference count +8 equal to zero. It does not reserve it. 021032c4 `DropItemRenderer_CreateInstance` clears the chosen record, increments/assigns the renderer's monotonic key, increments the record reference count and prepends it to the active list.
- 02103318 `DropItemRenderer_ReleaseInstance` decrements its reference count. At zero/nonpositive it unlinks the instance, sets the count to zero and kills/clears its optional animation-task handle at +0x30. 02103368 `DropItemRenderer_HasInstances` is exactly active-list-head!=0; real owners wait for it to become false before destruction.

These are pooled instances of the loaded drop-item frame. The names do not imply a gameplay item ID is stored in each drawable record: the +0x0c key here is generated by the renderer, unlike the icon resource key below.

## Drop-item drawing and bounce task

02102f6c `DropItemRenderer_DrawTask` walks the active instance list. Current world XYZ is at +0x10/+0x12/+0x14; the cached triplet is +0x16/+0x18/+0x1a; projected XYZ is +0x1c/+0x1e/+0x20. When current/cached differ it copies the cache, calls the vector world projector and applies the existing depth adjustment. It then calls SpriteFrame_DrawTransformed on frame zero using the instance scale words +0x24/+0x28, alpha byte +0x2e and depth-offset halfword +0x2c. That established frame drawer independently uses these values as scale, polygon alpha and depth translation. Initial zero-cache behavior is retained.

0210337c `DropItemRenderer_RunBounceTask` builds three IEEE-float control points from the initial world coordinates divided by 100. X/Z are constant; the middle height is base+0.64 and endpoint heights equal the initial height. It traverses t from 0 toward 2 in original 0.1 steps using Curve_EvaluatePointF32, writes XYZ back after multiplying by 100, updates scale and alpha with the original formulas, plays the existing battle sound 0x25, waits 0x28 ticks after the motion, then fades alpha by two per yielded step until zero. It clears its task handle and releases the instance. The name describes the observed rise/return/fade motion, not an unproved item/reward/status category. All original constants and truncation stay intact.

0210364c `DropItemRenderer_SpawnBounceAtTile` obtains a pooled instance, initializes world position through the existing tile-position sampler, creates the bounce task and binds instance/task/renderer ownership. Concrete caller 020817a0 obtains the two arguments using Unit_GetTilePosition immediately before the call; the sampler itself calls Map_TileToWorldPosition. This proves tile coordinates without classifying its unresolved slope bits or height flags. Allocation failure returns zero; success returns one.

Native IDs 0x74c..0x752 are exactly the seven selected drop-item callbacks:

- 020d8dac `BattleScriptNative_InitDropItemRenderer` initializes the embedded script-context renderer at +0x128 and waits for load completion.
- 020d8dd0 DestroyDropItemRenderer destroys that embedded renderer.
- 020d8de8 CreateDropItemInstance creates a pooled instance and writes the returned pointer to VM+0x208.
- 020d8e08 ReleaseDropItemInstance decodes the pointer and releases it.
- 020d8e3c SetDropItemWorldPosition writes the three current-world halfwords; it does not project immediately or invalidate the cache separately.
- 020d8e98 SetDropItemAlpha writes the draw alpha byte without adding a clamp.
- 020d8ecc SetDropItemScale interprets two raw argument words as floats, scales by 4096, adds/subtracts 0.5 according to sign and converts to s32 coefficients at +0x24/+0x28.

**Format quirk preserved:** SetDropItemScale uses original format `%d%d%d`, not `%d%f%f`. ScriptVm_ReadArguments copies raw 32-bit stack words identically for d and f. Original ARM at 020d8eec feeds the second word directly into float comparison; the pool at 020d8f8c is 0x45800000 (4096.0), followed by float multiply/add/subtract/conversion. Thus its computational scale domain is proven F32 input words to 12-fraction-bit integer coefficients despite the original d format characters. No format/type correction is proposed.

## Item-icon renderer cache and lifecycle

The icon renderer's 0x118-byte record contains eight 0x20-byte cache entries up to +0x100, pending-resource head +0x100, loaded-resource head +0x104, drawable-instance head +0x108, palette allocation +0x10c and draw/load task handles +0x110/+0x114. This model follows all initializer, pool, loader, draw and destructor accesses.

- 02103b54 `ItemIconRenderer_Init` clears the record, sets palette=-1 and creates/binds its actual load/draw tasks.
- 021036b0 `ItemIconRenderer_LoadTask` loads the actual item-icon palette, waits for file completion, allocates/uploads 0x60 palette bytes and frees the CPU palette-load slot. It then drains pending keyed icon requests: select/load the icon PAK bank, wait, allocate 0x80 texture bytes, copy the requested icon and obtain its packed palette index, select the corresponding 0x20-byte palette span, submit/wait for texture upload and release CPU bank/temp storage. Only after the transfer does it move each request from pending to loaded. Existing failure handling, shared battle counters and texture-format defaults stay unchanged.
- 02103c1c `ItemIconRenderer_FindFreeResource` scans exactly eight 0x20-byte cache records for reference count zero. 02103c4c `ItemIconRenderer_RetainResource` increments an existing pending/loaded key's reference count or, for nonzero key and available slot, initializes the key/reference/default fields and appends it to pending. Return is success/failure; it does not immediately return an instance pointer.
- 02103cf4 `ItemIconRenderer_ReleaseResource` decrements a pending reference without unlinking it; for loaded keys it decrements and, on final reference, removes the record and frees its texture allocation unless that handle is -1. These asymmetric paths remain exact.
- 02103d6c `ItemIconRenderer_AreLoadsComplete` requires palette!=-1 and pending head==0. It does not check unrelated render/task state.
- 02103bb8 `ItemIconRenderer_Destroy` releases loaded references until the list is empty, kills existing loader/draw tasks and releases the palette allocation unless -1. It leaves inline cache storage with its owner.
- 020d7330 `ItemIconRenderer_DestroyOwned` frees every heap-owned drawable instance, invokes the renderer destructor and frees the renderer allocation. Script cleanup 020da6a4 calls this same owned destructor.

## Icon instances, draw model and natives

02103d94 `ItemIconInstance_Init` clears a full 0x38-byte instance, installs its icon key/reference, x/y scales=4096, alpha=31 and visible flag=1. 02103de0 `ItemIconRenderer_AddInstance` and 02103df8 RemoveInstance mutate the +0x108 drawable list. Original ARM loads the head into r0 without changing incoming r1, calls List_Prepend/List_Remove and writes back the result. The matched one-argument C declarations/calls omit this forwarded instance parameter; actual callers supply both arguments. This pass changes identifiers only.

02103e10 `ItemIconInstance_UpdateProjectedPosition` compares current world triplet +0x1c/+0x1e/+0x20 with cached +0x16/+0x18/+0x1a. On change it projects into +0x10/+0x12/+0x14, applies the existing depth adjustment, then updates the cache. This differs from the drop-item record, whose current/projected triplets are reversed. The distinction comes from actual consumers rather than layout proximity.

02103b04 `ItemIconRenderer_DrawTask` traverses drawable instances, resolves their low-16-bit icon key in the loaded-resource list, updates projection and invokes 021038b8 `ItemIconRenderer_DrawInstance`. The latter guards visibility/zero alpha, applies x/y screen offsets +0x22/+0x24 and vertex-depth offset +0x26, builds the draw transform with scale +0x30/+0x34 and rotation +0x2c, and draws a centered 16x16 textured quad with the cached texture/palette addresses. Original vertical offset +8, mirroring flags, white colors and texture-format switch are retained. No unused flag is assigned a gameplay meaning.

The nine selected item-icon callbacks occupy actual native IDs 0x75a..0x762:

- 020d936c `BattleScriptNative_SetItemIconRendererEnabled`: nonzero input lazily allocates/inits the script-owned renderer and waits for loads; zero input waits for loads then destroys/frees it and clears the owner pointer.
- 020d9420 CreateItemIconInstance: retain requested resource, wait for completion, allocate/init/link a 0x38-byte instance and return its pointer through VM+0x208.
- 020d94bc SetItemIconScale: actual format `%d%f%f`; round float x/y times 4096 into +0x30/+0x34.
- 020d9580 SetItemIconWorldPosition: writes +0x1c/+0x1e/+0x20 current-world coordinates.
- 020d95dc SetItemIconAlpha: writes the +0x28 draw alpha byte; no extra clamp.
- 020d9610 SetItemIconRotation: stores the input truncated to u16 at +0x2c. The consumer's exact angle-index domain is proved below.
- 020d964c DestroyItemIconInstance: unlink and free only the instance allocation. It does not release/decrement the resource cache entry here; resource ownership is retained until renderer teardown.
- 020d9688 SetItemIconDepthOffset: writes +0x26, added to projected vertex Z.
- 020d96bc SetItemIconScreenOffset: writes +0x22/+0x24, added to projected screen X/Y in the actual draw call.

All abbreviated names in these two native lists retain the BattleScriptNative_ prefix in the output.

## Item-icon CPU resource API and complete globals

020a4ebc `ItemIcon_GetBankIndex` selects the high-byte bank, clamped to 2, preserving its original unsigned shifts and otherwise unreachable negative branch. The three actual BHD/PAK resource banks prove what the selector indexes.

020a4ed4 `ItemIcon_StartBankLoad` formats the bank PAK path, starts an allocated asynchronous read and records its file handle, matching BHD metadata pointer, data pointer and owned flag. 020a4f64 `ItemIcon_StartBankRead` reads the same bank into a supplied buffer and sets the borrowed flag. Both return immediately if that slot already has a handle or data. The second function's original ARM calls FileEntry_GetSize immediately after FileEntry_Open while r0 still holds the handle, despite the no-argument C draft; it then explicitly passes handle/buffer/size to FileEntry_StartRead. No prototype is changed.

020a512c `ItemIcon_StartPaletteLoad` performs the corresponding allocated asynchronous read for itemicon.plt. 020a5268 `ItemIcon_GetPaletteData` returns load-slot index3's data pointer. 020a5178 `ItemIcon_PollLoads` scans all five 16-byte slots, closes/clears completed handles and returns false as soon as an outstanding read is incomplete. This is a polling mutator, not a pure readiness test.

020a51d4 `ItemIcon_CopyTextureAndGetPaletteIndex` checks that the selected bank has no active load and has both metadata/data. It reduces the icon index by repeated u16 subtraction of 0x100, reads a packed nibble at header[4+index/2], selects low/high nibble by parity, masks to two palette-index bits and optionally copies exactly 0x80 texture bytes into the supplied buffer. The source texture address is bankData+index*128. Actual UI callers pass the returned value to UiImage_SetPaletteIndex; the 3D icon loader uses it to select paletteBase+index*0x20. Null output still queries palette index. All failure paths keep their original zero result.

020a506c `ItemIcon_StartTextureRead` opens the matching bank in slot4, obtains the same palette-index metadata and queues a 128-byte file subread at offset index*128 directly into the supplied buffer via existing 0201ff84. Its actual helper writes file entry destination/offset/size and enqueues state2. It returns palette index immediately; it does not wait for completion.

020a5000 `ItemIcon_UnloadSlot` closes an active handle, frees the data pointer only for an owned allocation, clears borrowed data without freeing it and clears metadata/flags. The name covers bank/palette slots used by real callers rather than assuming only the first three banks.

The four accepted BSS globals have full code-proven extents and intentional aliases:

| Address | Name | Proven extent/ownership |
| --- | --- | --- |
| 0212f290 | gItemIconBankHeaders | Three 4-byte BHD pointers. Loader 020a4d78 writes shared-context offsets +0x14/+0x18/+0x1c using actual BHD00/01/02 paths; 020a4e18 replaces handles with loaded buffers. Named gCommonSoundPlayers begins immediately after these 12 bytes. Only this exact subarray is named; the mixed shared-context base stays anonymous. |
| 0212f2cc | gItemIconLoadSlots | Five 16-byte load records, proved by the original polling loop and slot arithmetic. The whole 80-byte extent ends at configured 0212f31c. |
| 0212f2fc | gItemIconPaletteLoadSlot | Complete 16-byte slot alias at base+3*16, with its own direct loader reference; GetPaletteData accesses the same record through base[3]. |
| 0212f30c | gItemIconTextureReadSlot | Complete 16-byte alias at base+4*16, whose handle belongs to single-texture reads and is polled through base[4]. |

The intermediate alias symbols deliberately do not truncate the parent five-slot array to its next-symbol distance. These are BSS records, so no initialized ROM data values are claimed. Existing declaration shapes, offsets and aliases stay unchanged.

## Projection, draw transform and units

02092058 `Map_ProjectWorldPositionVector` computes the same three isometric coordinates as the named scalar Map_ProjectWorldPosition: (X-Z)>>1 plus 0x200; ((X+Z)>>2)-(height>>1) plus 0x100; and X+Z plus 0x80. It writes all three halfwords in the original order without nullable component outputs. Input/output alias behavior is preserved, not rewritten as a supposedly equivalent temporary-vector implementation. Both renderer families call this exact vector projector.

0203c3dc `Sprite_ApplyDrawTransform` applies screen X/Y translation, table-based Z rotation and X/Y scale to the geometry matrix; its written Z argument is unused and the translation Z is literally zero. It writes a fixed Z scale 0x80000. When an output pointer is present it sets up the original matrix modes, obtains the clip matrix, copies it into the supplied 4x3 output, restores the saved matrix through existing 0203c118/G3_LoadMtx44 and returns to the original mode. When output is zero it applies the transform in place. This generic operation name covers both actual callers; no SDK alias is assigned.

Rotation uses **65536 angle units per full turn**, not degrees or radians: original ARM keeps the angle as u16, optionally negates it as 65536-angle for the two original mirror flags, shifts right by four and reads the corresponding sine/cosine pair. Original table quarter-turn pairs at indices 0/1024/2048/3072 are (0,4096)/(4096,0)/(0,-4096)/(-4096,0). Thus a quarter-turn input 0x4000 selects pair1024. This is distinct from Script07's literal360 conversion in quaternion interpolation; it does not silently reuse that domain.

The scale native pools contain IEEE 4096.0, and their output coefficients feed the hardware scale register directly; neutral instance initialization uses integer 0x1000. These independently establish 12 fractional bits for scale. The bounce trajectory uses IEEE-float points and explicit world/100 and world*100 conversions; no fixed-point assumption is imported into that curve.

## Excluded leads

`script_extra_08_unresolved.tsv` retains native selectors, unit flags, terrain slope formats and unknown actor categories. The mixed shared context at 0212f27c remains anonymous rather than calling it an icon-only global. Known helper behavior can be named without claiming the unsupported categories or repairing apparent original quirks. The pass stops at 57 proven rows.

## Post-snapshot sdk_locals_03 reconciliation

After parent applied sdk_locals_03 (196 bindings across 30 earlier SDK owners against baseline 9ddf5747), all 207 frozen Script08 source/dependency files still match their original snapshots byte-for-byte. None of the 30 scoped owners overlaps either a Script08 candidate owner or a frozen dependency. Every current scoped source matches its manifest proposed SHA256, confirming the patch is applied rather than absent. Consequently there are zero changed dependencies requiring token reconstruction. The reconciliation checks manifest base/proposed hashes and exact recorded token edits for any changed dependency; that set is empty here. `script_extra_08_post_sdk_locals_03.json` records the complete check and the 30 applied proposed hashes. Original snapshots and the output TSV SHA256 remain unchanged; production was read-only.

## SDK leads

```tsv
func	func_02003348	FX_Init	drop	Empty implementation and boot position still do not uniquely establish API identity.
func	func_02000b98		drop	Empty stub has no independently established API contract; no initializer label accepted from location.
func	func_02000b9c		drop	Empty stub has no independently established API contract; no initializer label accepted from location.
func	func_0201a688		drop	Empty runtime stub remains unidentified independently of neighboring constructor processing.
data	data_0211b9b0		drop	Whole52-byte interval is primary block-processor pointer plus three separate16-byte test arrays; a pointer-only name would misstate ownership.
data	data_02119420		drop	Configured84-byte interval spans three primary28-byte HMAC descriptor templates; only first template use is established, so no whole-record name is accepted.
data	data_0212199c		drop	Primary root heap list is12 bytes but configured interval is36 bytes; trailing ownership remains unresolved.
data	data_02124224		drop	Primary32-element player array is1152 bytes but next configured symbol is four bytes later; padding or neighboring ownership must be established before whole-extent naming.
data	data_021189e8		drop	Configured1792-byte range includes a proven decibel-table consumer but may span other tables; full byte/model partition still required.
data	data_02123dc0		drop	Twelve-byte resource bitmap group corresponds to three separate primary scalars, so no single owned-record name is inferred.
```

## Script leads

```tsv
symbol	evidence_gap_or_supported_followup	next_lead
func_020d84cc	Returns terrain sampler result but underlying cell/slope encoding is still unproved.	Resolve0209235c/02092234 with original terrain/resource definitions.
func_02092234	Tile/world conversion role is known; specific surface flag0x40 and height byte semantics remain opaque.	Keep flag/type expressions unchanged and audit actual terrain records before assigning a specific height algorithm name.
func_0208fb5c	Applied as projected-depth adjustment, but terrain-related branch semantics are not fully established.	Trace actual cell/model consumers; generic renderer names do not classify this helper.
func_020d9760	Changes opaque actor flag0x40.	Read all writers/consumers before naming a unit status or physical mode.
func_020d97c0	Another actor mode wrapper lacks a proved game meaning.	Resolve0205967c and actual flags without offset-number names.
func_020d8990	Context bit4 predicate purpose is still unproved.	Trace all context producers and concrete script consumers.
func_020d89ac	Context bit5 predicate purpose is still unproved.	Audit independently from neighboring bit.
func_020d88d4	Returned child-context field has no established unit/action role.	Read complete producer/schema before naming.
func_020d9c88	Second child-context getter lacks ownership semantics.	Trace field+0x28 writers and real resource consumers.
func_020d90a4	Native projects coordinates into discarded locals.	Need actual observable contract; do not label intended query behavior.
func_020d7a9c	Waited battle field+0x3dd0 has no established subsystem role.	Trace owner allocation/update/destruction before naming completion state.
func_020d8570	Task/counter lifecycle is known but event/timer intent remains unresolved.	Audit020d7318/data_02131634 and scheduler consumers.
func_020d98e4	Owns a callback record whose visual domain is not yet established.	Read020d75b0 plus record creation/teardown and draw effects.
func_020d9ba0	Camera targeting uses an unproved selected-record ordering and source.	Resolve020d76f0 and point-list model before naming target category.
func_020da514	Installs callback setting a particular projected-depth value; broader semantic role remains unknown.	Audit020da504 and actual callback consumers without guessing layers.
func_02065d94	Gameplay predicate for five linked actor instances remains unproved.	Use actual unit/resource definitions rather than giant/selected/shadow guesses.
data_0212f27c	Mixed shared context includes UI colors,face index,icon headers and common sound players.	Retain anonymous base unless whole-context ownership can be meaningfully established; accepted subarray names cover only proved regions.
func_020a4d78	Loads UI colors and three icon headers together; broader common-resource lifecycle was outside this pass.	Pair actual callers and asynchronous completion before naming the whole mixed-resource startup.
func_020a4e18	Replaces common color/icon load handles with buffers and closes handles; caller readiness protocol not yet established.	Trace original callsites and preserve heap-size-derived color-count quirk.
```
