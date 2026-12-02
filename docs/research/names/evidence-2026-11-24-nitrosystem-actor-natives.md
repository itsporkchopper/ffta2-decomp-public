# NitroSystem, actor and battle-native naming evidence

Eleventh checkpoint: 120 verified symbol names and 214 scoped actor bindings.
Types, layout, declarations, expressions and control flow are preserved.
Ambiguous payloads, flags and actor categories remain unchanged.

## NitroSystem sound and remaining SDK APIs

# SDK expansion pass08 evidence

60 accepted proposals: **49 keep (exact primary SDK/NitroSystem function labels), 11 fix (10 descriptive private-function aliases and one descriptive complete global), 0 drop in the accepted output**. There are59 functions and one global. All59 function owners have exactly one registered source in delinks; `sdk_extra_08_registered_sources.json` identifies that source. No source, type, declaration, expression, layout or control flow was changed. Only research artifacts were written; no Git mutation, compiler or build was run.

## Global extent and consumer proof

`data_021193e0` -> `gFsOverlayDefaultDigestKey` is a descriptive project name for primary FS `static const u8 fsi_def_digest_key[64]`; it does not claim that upstream exported a global by this spelling. The whole interval[0x021193e0,0x02119420) is64 bytes, all equal to that complete initializer. The next configured symbol is exactly at0x02119420 and there are no configured interior labels. ROM SHA256 for those64 bytes is `3441621494866b99ee641cb1e4b45f92f9cf53a68e68192cff1f967e90513a72`.

At ROM0x0211b9a4, the configured key pointer is0x021193e0 and the following length is64. Actual `src/main/FSi_CompareDigest.c:18` copies that pointer/length into a64-byte local buffer; line19 passes the copied key and its length to the five-argument digest operation before comparing all20 digest bytes. Primary `fs_overlay.c:52-53` initializes its key pointer/length from the same complete default initializer; lines221-222 perform the same copy/HMAC call. Thus both whole-object extent and actual overlay-authentication role are established, rather than inferred from an interior reference. `sdk_extra_08_globals.json` preserves the numeric proof. The separate pointer/length statics at0x0211b9a4 are deliberately not named as one owned record.

## ABI and actual models

Primary snapshots, URLs and SHA256 are in `sdk_extra_08_reference/manifest.json`; all42 successful snapshots were rehashed. `sdk_extra_08_primary_definitions.json` records each exact primary spelling, definition line, signature and actual callers. The source mapping table below is an index into the complete local snapshots, not evidence from address adjacency.

**Registered assembly:** `func_0200996c.s` is the actual selected RL8 decompressor. ROMr0 is source andr1 is destination; the size is the header shifted right8. Literal runs use low7bits+1 and replicated runs low7bits+3. Both paths use SWPB to write bytes, exactly matching primary `MI_UncompressRL8(const void *,void *)`, rather than an RL16 decoder. Actual `func_0201f850.c:82,101` supplies compressed source then output buffer. Raw ROM instructions are retained in `sdk_extra_08_abi_disassembly.txt`.

**Master-volume wrapper:** `func_0201b2b4.c` declares no used arguments, but the ROM is a literal-load/BX tail call to address0x02009d04 (`SND_SetMasterVolume`) without touchingr0. Real callers `src/ov010/TitleOverlayRuntime.c:908` and `func_0209c73c.c:33` supply one volume value. Primary `NNS_SndSetMasterVolume(int volume)` has that exact forwarding behavior with assertions removed. The draft's empty parameter list is not taken as the actual API contract.

**Sequence prepare forwarding:** `func_0201b844.c` exposes only its used sequence-player argument. The ROM savesr0, loads its playerNo byte into r0, and calls `SND_PrepareSeq` while preserving incomingr1/r2/r3 unchanged. Primary `NNSi_SndPlayerStartSeq(seqPlayer,seqDataBase,seqDataOffset,bank)` does exactly this, then configures the player's allocatable channels, initializes flags/fader, stores the command tag and marks prepare/play. Actual `func_0201d080.c:34` and `func_0201d17c.c:26` pass all four arguments. The four-register ABI is established directly; no parameters or types were altered.

**Callbacks and placeholder returns:** `NnsSound_BeginSleep` and `NnsSound_EndSleep` are descriptive aliases for primary static `BeginSleep(void *)` and `EndSleep(void *)`. Their argument is unused in both primary bodies; actual `func_0201b1fc.c` registers the two callbacks in pre-sleep and post-sleep lists respectively. The first suspends capture, stops timers, flushes and waits; the second tail-calls capture wake handling. `NnsSeqPlayer_DisposeHeap` is primary static `PlayerHeapDisposeCallback(void *,u32,u32,u32)` with the last three arguments unused. Primary heap.c:93,173 invokes that four-word callback, and actual `func_0201b3c4.c:25` installs the target in the sound-heap allocation. The draft's one used parameter is consistent with this actual callback ABI. `NNS_SndPlayerStopSeq` has a word-return draft around a void tail call; actual callers ignore any result, matching primary void semantics. No return type is changed or meaningful return value invented.

**Sequence-player model:** primary player.h defines handle0, owner4, heap8, playerLink0xc, priorityLink0x14, fader0x1c, status/start/pause/prepare0x2c..0x2f, commandTag0x30, seqType0x34, seqNo0x38, archiveIndex0x3a, playerNo0x3c, priority0x3d, signed volume0x3e, initial volume0x40 and external volume0x41; total stride0x44. The player record has playerList0, heapList0xc, playableSeqCount0x18, allocation mask0x1c, volume0x20; stride0x24. The local helpers and setters operate at exactly those offsets with those uses. Offset aliases `data_0212423c`/`data_02124240` are player-field array views, not proposed independent globals. Private player-heap records are20 bytes (link8, heap handle8, sequence owner0xc, player number0x10), matching allocation size and disposal uses.

`InsertPlayerList` and `InsertPrioList` stop before the first strictly greater priority: both lists are **ascending**, so their first element is the lowest-priority eviction candidate. `AllocSeqPlayer` first takes a free slot, otherwise compares the requested priority to that first active entry, force-stops it if eligible, removes the resulting free entry and inserts by priority. `ForceStopSeq` mutes an already fading sequence, sends stop, and releases state; it does not flush or wait. `InitPlayer` initializes playback flags, sequence type, volume and fader; handle/heap links are managed by other functions. These distinctions are reflected in the final reasons.

**Fader/capture models:** primary fader.h defines four int words: origin,target,counter,frame. The five selected routines match every read/write and the signed interpolation expression, including target return when counter>=frame. CaptureParam's full definition is read from capture.c:15-36, including active/type, buffers/length, current buffer, play/capture masks, signed alarm number and fader/fade/volume. Init, reverb update, begin-sleep and end-sleep match those actual fields and call arguments. No aggregate is named globally from a subset view.

**GX models and release specialization:** primary GX routines and register macros match actual register addresses, prior-mask return values and the signed-brightness direction encoding. BG and OBJ selectors update their respective gGXState fields and exact bank switches, then restore LCDC ownership. Clear-image selection uses gGXState.clrImg (halfword index6), bank A/B or C/D texture slots2/3 and DISP3DCNT bit0x4000. `GX_EndLoadClearImage.c:13` restores the saved clear-image selection through this target. It is not the ordinary texture-bank selector. Debug assertions/exclusivity checks in primary compile away in the final-ROM implementation, explaining their absence locally.

**PM signatures and SDK-version limits:** the six selected routines have the exact primary argument order: SendSleepStart(trigger,keyIntrData); ForceToPowerOffAsync(callback,arg); GoSleepMode(trigger,logic,keyPattern); SetLCDPower internal(power,led,skip,isSync); SetLCDPower public(power); GetLCDPower(). The local word-sized placeholders and primary u16 inputs retain the same one-word ARM argument slots, with trigger/key packing masks or actual small enum values. Internal LCD control matches the seven-frame guard, optional sync/async LED update, power bit and off-time tracking. This older ROM lacks the extra amplifier calls present in the cached newer primary `PMi_SetLCDPower`; the newer primary sleep routine also optionally enables the tick timer IRQ, whereas this ROM selects FIFO IRQ directly. The complete shared request sequence, four-argument contract and actual public/sleep callers establish API identity; no newer amplifier or IRQ behavior is attributed to the ROM. `PM_GoSleepMode` also matches card/cartridge wake filtering, display/backlight save, VBlank sequencing, halt, conditional power-off and callback restoration. All version differences are explicitly retained as differences, not silently imported behavior.

## Primary definitions and real callers

| Original | Final name | Primary implementation | Actual caller or registration | Behavior proof |
|---|---|---|---|---|
| `data_021193e0` | `gFsOverlayDefaultDigestKey` | [sdk_fs_overlay.c:30](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c#L30) (`fsi_def_digest_key`) | `FSi_CompareDigest.c:18-19` through configured ROM key pointer | Whole 64-byte fsi_def_digest_key initializer matches ROM; configured pointer/length and FSi_CompareDigest establish overlay HMAC-key use. |
| `func_0200e238` | `PMi_SendSleepStart` | [sdk_pm.c:179](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L179) (`PMi_SendSleepStart`) | `src/main/func_0200e63c.c:91` | Primary two-u16 sleep handshake matches lock, PM sync, LCD-off and two-word trigger/key packet. |
| `func_0200e4e0` | `PM_ForceToPowerOffAsync` | [sdk_pm.c:441](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L441) (`PM_ForceToPowerOffAsync`) | `src/main/PM_ForceToPowerOff.c:10` | Primary callback/argument power-off wrapper matches LCD/backlight recovery and utility command 14. |
| `func_0200e63c` | `PM_GoSleepMode` | [sdk_pm.c:603](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L603) (`PM_GoSleepMode`) | `src/main/func_02113d8c.c:10` | Primary trigger/logic/keyPattern sleep routine matches IRQ/display save, trigger filtering, halt and restoration. |
| `func_0200e86c` | `PMi_SetLCDPower` | [sdk_pm.c:707](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L707) (`PMi_SetLCDPower`) | `src/main/func_0200e238.c:25`; `src/main/func_0200e940.c:10` | Primary four-argument LCD switch matches frame guard, synchronous/asynchronous LED and amplifier control. |
| `func_0200e940` | `PM_SetLCDPower` | [sdk_pm.c:747](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L747) (`PM_SetLCDPower`) | `src/main/func_0200e4e0.c:22`; `src/main/func_0200e4e0.c:25` | One-argument public LCD wrapper normalizes power then delegates with LED_NONE, false skip and true sync. |
| `func_0200e960` | `PM_GetLCDPower` | [sdk_pm.c:756](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L756) (`PM_GetLCDPower`) | `src/main/func_0200e4e0.c:14`; `src/main/func_0200e63c.c:73` | No-argument LCD query returns POWCNT LCD bit as the primary power enum. |
| `func_0200334c` | `GX_Init` | [sdk_gx.c:20](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/gx/src/gx.c#L20) (`GX_Init`) | `src/main/func_0201d8b4.c:37` | Primary GX initializer matches power setup, VRAM lock initialization, register clears and affine identity. |
| `func_02003498` | `GX_HBlankIntr` | [sdk_gx.c:103](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/gx/src/gx.c#L103) (`GX_HBlankIntr`) | `src/main/func_0204a874.c:18`; `src/main/func_0204a874.c:28` | Primary enable argument updates DISPSTAT HBlank IRQ bit and returns its previous mask. |
| `func_020034cc` | `GX_VBlankIntr` | [sdk_gx.c:116](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/gx/src/gx.c#L116) (`GX_VBlankIntr`) | `src/main/func_0201d8b4.c:46` | Primary enable argument updates DISPSTAT VBlank IRQ bit and returns its previous mask. |
| `func_02003500` | `GX_DispOff` | [sdk_gx.c:137](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/gx/src/gx.c#L137) (`GX_DispOff`) | `src/main/SoftReset_Update.c:35`; `src/main/func_0201d8b4.c:38` | Primary no-argument display-off saves display mode and clears display mode bits. |
| `func_0200353c` | `GX_DispOn` | [sdk_gx.c:147](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/gx/src/gx.c#L147) (`GX_DispOn`) | `src/main/func_0201d968.c:9` | Primary no-argument display-on restores saved mode or graphics display mode. |
| `func_02003608` | `GXx_SetMasterBrightness_` | [sdk_gx.c:194](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/gx/src/gx.c#L194) (`GXx_SetMasterBrightness_`) | `src/ov010/TitleOverlayRuntime.c:909`; `src/main/func_0209c73c.c:34` | Primary register-pointer and signed-brightness helper writes positive or negative brightness mode and magnitude. |
| `func_02003748` | `GX_SetBankForBG` | [sdk_gx_vramcnt.c:693](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L693) (`GX_SetBankForBG`) | `src/main/func_020210b4.c:47`; `src/main/func_020210b4.c:118` | Primary BG bank selector matches BG ownership field, bank register switch and LCDC restoration. |
| `func_020039d8` | `GX_SetBankForOBJ` | [sdk_gx_vramcnt.c:757](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L757) (`GX_SetBankForOBJ`) | `src/main/func_020210b4.c:48`; `src/main/func_020210b4.c:119` | Primary OBJ bank selector matches OBJ ownership field, bank register switch and LCDC restoration. |
| `func_02003f94` | `GX_SetBankForClearImage` | [sdk_gx_vramcnt.c:912](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L912) (`GX_SetBankForClearImage`) | `src/main/GX_EndLoadClearImage.c:13` | Primary clear-image selector matches clrImg field, texture slots 2/3, DISP3DCNT clear-image bit and LCDC restoration. |
| `func_0200996c` | `MI_UncompressRL8` | [sdk_mi_uncompress.c:407](https://github.com/ntrtwl/NitroSDK/blob/main/libraries/mi/src/mi_uncompress.c#L407) (`MI_UncompressRL8`) | `src/main/func_0201f850.c:82`; `src/main/func_0201f850.c:101` | Registered assembly matches primary src/dest RL8 decoder including SWPB byte writes and literal/run lengths. |
| `func_0201b1fc` | `NNS_SndInit` | [nns_snd_main.c:31](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/main.c#L31) (`NNS_SndInit`) | `src/main/SndPlayer_InitSystem.c:33` | Primary no-argument NNS sound initializer matches one-time setup, resource/player/capture init and sleep callbacks. |
| `func_0201b284` | `NNS_SndMain` | [nns_snd_main.c:55](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/main.c#L55) (`NNS_SndMain`) | `src/main/SndPlayer_UpdateSystem.c:56` | Primary sound main loop matches player/capture/stream updates and nonblocking command flush. |
| `func_0201b2b4` | `NNS_SndSetMasterVolume` | [nns_snd_main.c:69](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/main.c#L69) (`NNS_SndSetMasterVolume`) | `src/ov010/TitleOverlayRuntime.c:908`; `src/main/func_0209c73c.c:33` | Literal-load/BX wrapper forwards incoming r0 unchanged to SND_SetMasterVolume, matching primary volume argument. |
| `func_0201b304` | `NNS_SndUnlockChannel` | [nns_snd_resource_mgr.c:22](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/resource_mgr.c#L22) (`NNS_SndUnlockChannel`) | `src/main/func_0201bbf4.c:7`; `src/main/func_0201be3c.c:31` | Primary channel-mask release sends SND_UnlockChannel then clears the corresponding allocation bits. |
| `func_0201b334` | `NNS_SndUnlockCapture` | [nns_snd_resource_mgr.c:42](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/resource_mgr.c#L42) (`NNS_SndUnlockCapture`) | `src/main/func_0201be3c.c:30` | Primary capture-mask release clears capture allocation bits. |
| `func_0201b350` | `NNS_SndFreeAlarm` | [nns_snd_resource_mgr.c:63](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/resource_mgr.c#L63) (`NNS_SndFreeAlarm`) | `src/main/func_0201bd6c.c:8`; `src/main/func_0201be3c.c:32` | Primary alarm-number release clears the corresponding allocation bitmap bit. |
| `func_0201b370` | `NNSi_SndInitResourceMgr` | [nns_snd_resource_mgr.c:71](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/resource_mgr.c#L71) (`NNSi_SndInitResourceMgr`) | `src/main/func_0201b1fc.c:41` | Primary no-argument resource initializer clears channel, capture and alarm bitmaps. |
| `func_0201b38c` | `NNS_SndPlayerSetPlayableSeqCount` | [nns_snd_player.c:40](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L40) (`NNS_SndPlayerSetPlayableSeqCount`) | `src/main/func_0201cef0.c:23` | Primary player/count setter stores playable sequence limit at player-record offset 24. |
| `func_0201b3ac` | `NNS_SndPlayerSetAllocatableChannel` | [nns_snd_player.c:48](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L48) (`NNS_SndPlayerSetAllocatableChannel`) | `src/main/func_0201cef0.c:24` | Primary player/channel-mask setter stores allocatable channel bits at offset 28. |
| `func_0201b3c4` | `NNS_SndPlayerCreateHeap` | [nns_snd_player.c:56](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L56) (`NNS_SndPlayerCreateHeap`) | `src/main/func_0201cef0.c:27` | Primary player/heap/size API allocates callback record, creates sound heap and appends it to player heap list. |
| `func_0201b458` | `NNS_SndPlayerStopSeq` | [nns_snd_player.c:89](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L89) (`NNS_SndPlayerStopSeq`) | `src/main/SndPlayer_FadeOutAndStop.c:31`; `src/main/SndPlayer_Stop.c:31` | Primary handle/fadeFrames API tail-delegates its sequence player to the internal stop routine. |
| `func_0201b468` | `NNS_SndPlayerStopSeqByPlayerNo` | [nns_snd_player.c:95](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L95) (`NNS_SndPlayerStopSeqByPlayerNo`) | `src/main/SndPlayer_StopOwnedSequences.c:33` | Primary player-number/fadeFrames API scans all 16 sequence players and stops active sequences owned by that player. |
| `func_0201b4c4` | `NNS_SndHandleInit` | [nns_snd_player.c:209](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L209) (`NNS_SndHandleInit`) | `src/main/SndPlayer_LoadFileEntry.c:68`; `src/main/SndPlayer_FinishArchiveLoad.c:42` | Primary handle initializer clears its sequence-player pointer. |
| `func_0201b4d0` | `NNS_SndHandleReleaseSeq` | [nns_snd_player.c:215](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L215) (`NNS_SndHandleReleaseSeq`) | `src/main/SndPlayer_UnloadArchive.c:40`; `src/main/func_0201b7a0.c:30` | Primary handle release clears both handle-to-player and player-to-handle links. |
| `func_0201b4f0` | `NNS_SndPlayerSetVolume` | [nns_snd_player.c:279](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L279) (`NNS_SndPlayerSetVolume`) | `src/main/SndPlayer_UpdateSystem.c:49`; `src/main/SndPlayer_Start.c:39` | Primary handle/volume setter writes sequence-player extVolume byte at offset 65. |
| `func_0201b504` | `NNS_SndPlayerSetInitialVolume` | [nns_snd_player.c:289](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L289) (`NNS_SndPlayerSetInitialVolume`) | `src/main/func_0201d17c.c:27`; `src/main/func_0201d080.c:35` | Primary handle/volume setter writes sequence-player initVolume byte at offset 64. |
| `func_0201b518` | `NNS_SndPlayerSetChannelPriority` | [nns_snd_player.c:321](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L321) (`NNS_SndPlayerSetChannelPriority`) | `src/main/func_0201d17c.c:28`; `src/main/func_0201d080.c:36` | Primary handle/priority API sends SND_SetPlayerChannelPriority for the handle player number. |
| `func_0201b538` | `NNS_SndPlayerSetSeqNo` | [nns_snd_player.c:452](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L452) (`NNS_SndPlayerSetSeqNo`) | `src/main/func_0201d080.c:37` | Primary handle/seqNo setter selects sequence type and stores the sequence number. |
| `func_0201b55c` | `NNS_SndPlayerSetSeqArcNo` | [nns_snd_player.c:463](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L463) (`NNS_SndPlayerSetSeqArcNo`) | `src/main/func_0201d17c.c:29` | Primary handle/archive/index setter selects archive type and stores both identifiers. |
| `func_0201b588` | `NNSi_SndPlayerInit` | [nns_snd_player.c:614](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L614) (`NNSi_SndPlayerInit`) | `src/main/func_0201b1fc.c:43` | Primary initializer matches 16 sequence players, 32 player records and global free/priority lists. |
| `func_0201b63c` | `NNSi_SndPlayerMain` | [nns_snd_player.c:639](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L639) (`NNSi_SndPlayerMain`) | `src/main/func_0201b284.c:13` | Primary main update matches driver status, command readiness, fader/volume calculation and completed-player release. |
| `func_0201b7a0` | `NNSi_SndPlayerAllocSeqPlayer` | [nns_snd_player.c:694](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L694) (`NNSi_SndPlayerAllocSeqPlayer`) | `src/main/func_0201d17c.c:18`; `src/main/func_0201d080.c:21` | Primary handle/playerNo/priority allocator matches playable-limit eviction, sequence-slot allocation and list/handle linkage. |
| `func_0201b844` | `NNSi_SndPlayerStartSeq` | [nns_snd_player.c:735](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L735) (`NNSi_SndPlayerStartSeq`) | `src/main/func_0201d17c.c:26`; `src/main/func_0201d080.c:34` | Primary seqPlayer/base/offset/bank prepare routine matches state writes; assembly preserves incoming r1-r3 into SND_PrepareSeq. |
| `func_0201b894` | `NNSi_SndPlayerStopSeq` | [nns_snd_player.c:766](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L766) (`NNSi_SndPlayerStopSeq`) | `src/main/func_0201b468.c:27`; `src/main/func_0201b458.c:7` | Primary seqPlayer/fadeFrames stop routine matches immediate stop versus bounded-priority volume fade. |
| `func_0201b934` | `NnsSeqPlayer_InitState` | [nns_snd_player.c:814](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L814) (`InitPlayer`) | `src/main/func_0201b844.c:32` | Descriptive alias for primary static InitPlayer; initializes fader, playback flags, sequence type and volume state. |
| `func_0201b97c` | `NnsSeqPlayer_InsertPlayerList` | [nns_snd_player.c:833](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L833) (`InsertPlayerList`) | `src/main/func_0201b7a0.c:46`; `src/main/func_0201bb94.c:17` | Descriptive alias for primary static InsertPlayerList; inserts ascending priority into owning player list. |
| `func_0201b9cc` | `NnsSeqPlayer_InsertPriorityList` | [nns_snd_player.c:845](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L845) (`InsertPrioList`) | `src/main/func_0201bb94.c:19`; `src/main/func_0201ba58.c:19` | Descriptive alias for primary static InsertPrioList; inserts ascending priority into global sequence priority list. |
| `func_0201ba20` | `NnsSeqPlayer_ForceStopSequence` | [nns_snd_player.c:855](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L855) (`ForceStopSeq`) | `src/main/func_0201b894.c:19`; `src/main/func_0201b7a0.c:40` | Descriptive alias for primary static ForceStopSeq; mutes an already-fading sequence, stops its driver player and releases its state. |
| `func_0201ba58` | `NnsSeqPlayer_AllocateByPriority` | [nns_snd_player.c:864](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L864) (`AllocSeqPlayer`) | `src/main/func_0201b7a0.c:42` | Descriptive alias for primary static AllocSeqPlayer; takes free slot or evicts lowest eligible priority sequence. |
| `func_0201bac0` | `NnsSeqPlayer_ReleaseState` | [nns_snd_player.c:888](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L888) (`ShutdownPlayer`) | `src/main/func_0201ba20.c:12`; `src/main/func_0201b63c.c:55` | Descriptive alias for primary static ShutdownPlayer; unlinks active lists, returns heap, releases handle and frees slot. |
| `func_0201bb44` | `NnsSeqPlayer_DisposeHeap` | [nns_snd_player.c:917](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L917) (`PlayerHeapDisposeCallback`) | `src/main/func_0201b3c4.c:25` | Descriptive alias for primary static PlayerHeapDisposeCallback; detaches disposed heap from active player or owner heap list. |
| `func_0201bb94` | `NnsSeqPlayer_SetPriority` | [nns_snd_player.c:934](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/player.c#L934) (`SetPlayerPriority`) | `src/main/func_0201b894.c:23` | Descriptive alias for primary static SetPlayerPriority; reorders player and priority lists around priority update. |
| `func_0201d578` | `NNSi_SndFaderInit` | [nns_snd_fader.c:4](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/fader.c#L4) (`NNSi_SndFaderInit`) | `src/main/func_0201b934.c:30` | Primary fader initializer clears origin, target, counter and frame. |
| `func_0201d590` | `NNSi_SndFaderSet` | [nns_snd_fader.c:12](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/fader.c#L12) (`NNSi_SndFaderSet`) | `src/main/func_0201b894.c:22`; `src/main/func_0201b934.c:31` | Primary fader/target/frame setter captures current value then installs target/frame and resets counter. |
| `func_0201d5b8` | `NNSi_SndFaderGet` | [nns_snd_fader.c:23](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/fader.c#L23) (`NNSi_SndFaderGet`) | `src/main/func_0201d240.c:65`; `src/main/func_0201bdb4.c:21` | Primary fader getter returns target after completion or signed linear interpolation before completion. |
| `func_0201d5ec` | `NNSi_SndFaderUpdate` | [nns_snd_fader.c:40](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/fader.c#L40) (`NNSi_SndFaderUpdate`) | `src/main/func_0201d240.c:63`; `src/main/func_0201bdb4.c:16` | Primary fader update increments counter only while below frame count. |
| `func_0201d604` | `NNSi_SndFaderIsFinished` | [nns_snd_fader.c:49](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/fader.c#L49) (`NNSi_SndFaderIsFinished`) | `src/main/func_0201d240.c:75`; `src/main/func_0201bdb4.c:17` | Primary fader completion query compares counter against frame count. |
| `func_0201bd9c` | `NNSi_SndCaptureInit` | [nns_snd_capture.c:259](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/capture.c#L259) (`NNSi_SndCaptureInit`) | `src/main/func_0201b1fc.c:42` | Primary capture initializer clears thread-created and capture-active flags. |
| `func_0201bdb4` | `NNSi_SndCaptureMain` | [nns_snd_capture.c:265](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/capture.c#L265) (`NNSi_SndCaptureMain`) | `src/main/func_0201b284.c:14` | Primary capture update handles reverb fader completion and changes channel volume only when needed. |
| `func_0201bf2c` | `NNSi_SndCaptureBeginSleep` | [nns_snd_capture.c:510](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/capture.c#L510) (`NNSi_SndCaptureBeginSleep`) | `src/main/func_0201b2c0.c:12` | Primary capture sleep entry stops active timers, flushes commands and waits for their tag. |
| `func_0201bf8c` | `NNSi_SndCaptureEndSleep` | [nns_snd_capture.c:531](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/capture.c#L531) (`NNSi_SndCaptureEndSleep`) | `src/main/func_0201b2f8.c:7` | Primary capture wake routine clears current buffer, zeroes/flushes both buffers and restarts timers. |
| `func_0201b2c0` | `NnsSound_BeginSleep` | [nns_snd_main.c:171](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/main.c#L171) (`BeginSleep`) | `src/main/func_0201b1fc.c:35` | Descriptive alias for primary static BeginSleep callback; suspends capture, stops timers, flushes and waits for command processing. |
| `func_0201b2f8` | `NnsSound_EndSleep` | [nns_snd_main.c:184](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/main.c#L184) (`EndSleep`) | `src/main/func_0201b1fc.c:37` | Descriptive alias for primary static EndSleep callback; registered in post-sleep list and tail-delegates capture wake handling. |

## Freshness, exclusions and portability

`sdk_extra_08_historical_decisions.json` is empty: no row duplicates or reverses a canonical decision, including the prior dropped decisions. No strengthened-evidence resolution requires special record handling.

The latest `sdk_extra_08_exclusion_audit.json` examines 3813 accepted keep/fix rows across all other TSV artifacts and the current naming registry. It includes `script_extra_06_out.tsv`; there are no old-name or final-name conflicts. `sdk_extra_08_path_audit.json` records the59 source moves, every current owner SHA256, no source/object casefold collisions, and no conflicts against accepted future destination paths. C draft/assembly ownership is evaluated by the rename tool's actual source-plan implementation. Each owner has one registered C/.s selected source; the RL decoder uses assembly.

The initial and final owner hashes agree. `python3 -B tools/rename.py check /ABS/sdk_extra_08_out.tsv` in the naming tree reports **60 valid,0 refused**. The finalization script rechecks5-column shape,60 unique symbols/names, registry/canonical/queue exclusions, exact primary snapshot hashes, registered owners and source/object paths without writing production files. This establishes reviewability and name safety; the integrator's full original-ROM SHA1 gate remains the binary-preservation proof after application.

## Concrete unresolved leads

`sdk_extra_08_unresolved.tsv` preserves leads rather than padding this batch. `func_02003348` is compatible with an empty static-table `FX_Init`, but an empty body plus startup placement does not uniquely establish identity, so it is omitted from the accepted output. The two-word digest configuration is not assumed to be a grouped global. The1792-byte configured interval at `data_021189e8` may contain more than one primary table, so it is not named from one decibel-table consumer. The remaining FND/heap/capture/sequence-info and startup/runtime leads retain specific missing checks for the next pass.

## Actor/render helpers and battle natives

# Script, actor and render helpers discovery pass06

60 supported names: 58 functions and two globals. The five-column output is `script_extra_06_out.tsv`, all descriptive `fix` decisions. No production source, configuration, documentation or registry was edited; no Git mutation, compiler or build was run. Research artifacts are confined to build. Snapshots were taken after the parent announced that checkpoint10's pending120 global renames were applied and stable; these owners do not overlap the pending actor scoped patch for Script05 owners.

## Evidence and assumptions

`script_extra_06_scan.md` records the initial known facts and assumptions. Acceptance required real bodies, callers and models rather than address proximity.

- **Confirmed:** physical actor/sprite getters and setters share the exact fields read by the established renderer and projection routines. The embedded sprite instance is0x54 bytes, starting at actor+0x1c; its world and projected positions remain separate.
- **Confirmed:** all14 accepted battle native callbacks occur in the actual115-entry table. Every callback word in all115 records matches its configured relocation and a function address. The selected packed event command independently occurs in the packed descriptor table. The four palette callbacks likewise match their original words and relocations. `script_extra_06_dispatch.json` and the validation file preserve these records.
- **Refuted:** matched C declarations are complete ABI descriptions. Attach/detach preserve incoming r1 into the actual list operation; the actor constructor preserves manager/unit in r0/r1 for its initial lookup; a native getter forwards the newly found actor in r0 despite no written C call argument. The battle dispatcher preserves the result on either its found or fallback path despite a void draft declaration. Original ARM evidence is saved in `script_extra_06_disasm.txt`.
- **Confirmed:** texture helpers supply the width/height fields in real draw parameters and their forwarding entries are literal-load/BX thunks. Their unusual0x201 case is retained rather than normalized to a conventional dimension.
- **Confirmed:**60 distinct old/new identifiers have no current registry or accepted-queue overlap; no previously dropped canonical decision is superseded. The full projected source/object namespace has no casefold collision. The production preflight reports `60 valid, 0 refused`.
- **Unresolved and excluded:** unit status flags, slope/cell formats, linked-actor gameplay categories and silent native intent. Generic lifecycle and projection operations can be established without assigning those categories.

`script_extra_06_validation.json` records the output digest, original ARM9 digest,33 other accepted output tables,58 planned source moves, all60 symbol/config/address records and164 frozen source/caller/dependency hashes. Exact bytes are under `script_extra_06_sources/`; caller references are in `script_extra_06_callers.json`. Parent owns application, independent semantic review, matching checks and the full original-ROM gate.

## Actor world position and sprite-instance ownership

Accepted: `0205da24` UnitActor_GetWorldPosition; `0205d928` CopyRenderInstance; `0206df80` CopyRenderInstanceByUnit; `0206d78c` GetRenderInstanceByUnit; `0205d96c` GetEffectiveRenderPosition; `0205d870` SetPositionSource; `0206df54` SetPositionSourceByUnit, all in UnitActor.

GetWorldPosition copies the actor's three signed world coordinates at+0x30/+0x32/+0x34. Existing UnitActor_GetTilePosition derives tile coordinates from their horizontal components, while UnitActor_GetWorldPositionByUnit forwards to this exact getter. These are not the projected coordinates at+0x3c/+0x3e/+0x40.

CopyRenderInstance copies0x54 bytes from actor+0x1c to its output, then resets the copied next/previous/count links and points its self field at the new instance. The actor constructor initializes exactly this embedded instance and sets that self field; SpriteAnim_Draw consumes the same instance layout. The by-unit copy and getter resolve the actual battle actor and respectively copy or return that embedded record.

The optional actor+0x70 pointer is a source for position queries. GetEffectiveRenderPosition reads its projected coordinates when nonzero, otherwise the embedded instance's projected coordinates. Existing UnitActor_GetEffectiveTilePosition independently reads its world coordinates when nonzero, otherwise the actor's world position. Thus the accepted setter says PositionSource, not replacement of the actor's drawable animation. Concrete proxy users0207d2a4/0207d230 copy an instance, install it as that source and later clear the source before freeing the proxy.

Accepted: `02059654` UnitActor_IsVisible and `0206d828` IsVisibleByUnit. The predicate reads the exact bit written by UnitActor_SetVisible in the embedded instance flags; SpriteAnim_Draw tests that same visibility gate. The by-unit form returns false when there is no actor.

Accepted: `0206dfec` UnitActor_SetDepthOffsetByUnit and packed `0209e0b8` EventScript_OpSetUnitDepthOffset. The stored halfword is actor+0x5c, equivalently sprite instance+0x40. SpriteAnim_Draw uses it in layerDepthOffset and SpriteAnimLayer_Draw passes that value shifted left7 into the Z translation. The opcode resolves the unit and passes its signed command byte. No screen-pixel unit or unknown actor status is inferred.

## Actor pool, construction, release and RNG

Accepted: `02057dcc` UnitActor_FindFree; `020597e8` GetOrCreate; `02059a0c` GetOrCreateDefault; `0205cddc` Release; `0205ef2c` ReleasePaletteBuffer; `0205e950` NextRandomU16.

FindFree scans18 records of0xf8 bytes and tests their unit key, which UnitActor_GetUnit reads and the destructor clears with the rest of the record. It does not reserve the slot itself. GetOrCreate first performs the actual manager/unit lookup and returns that actor when found. Otherwise it initializes a free pool record: unit key, actor RNG, neutral color/alpha, embedded sprite instance, associated resources, world position and initial animation. Original ARM preserves manager r0/unit r1 into the initial lookup although the C declaration/call only writes one argument. Its default wrapper selects state animation with0xff, obtains the unit saved facing and passes the original0x104 flags.

Generic GetOrCreate is narrower than a guessed actor category: its conditional allocation of five linked instances remains conditional on the existing opaque predicate. No giant-unit, selected-unit, shadow or weapon-family name is proposed. The prior Script05 unresolved constructor lead is advanced here through the complete lookup/pool/destructor protocol, not by naming that unknown category. This is not a previously dropped canonical decision.

Release unlinks the actor, releases the linked sprite resources and the existing conditional group allocations, kills its owned task, releases its owned auxiliary/palette buffers and clears the full0xf8-byte pool record. It does not free the pool record itself. ReleasePaletteBuffer frees only the work palette buffer, clears that pointer and resets its associated byte; it does not free or erase the source palette/size.

NextRandomU16 updates the actor seed using its stored multiplier/addend and returns the high16 bits. The constructor independently installs the tick-plus-shared-RNG seed, multiplier0x5d588b65 and addend0x269ec3 at the corresponding fields. No distribution or cryptographic claim is made.

## Sprite instances, position cache and draw ordering

Accepted list operations: `02040640` SpriteAnim_AttachInstance and `02040658` DetachInstance. SpriteAnim_Draw and the default position updater traverse the animation list at+0x150. Actual ARM reads that list head into r0 without changing incoming r1, calls List_Append/List_Remove and writes back the result. Two-argument callers in02058bd8 independently pass animation and instance, proving the missing C argument.

Accepted scalar operations: `02040670` SpriteInstance_SetScale; `0204067c` SetAlpha; `0204068c` SetWorldPosition; `0204069c` SetColor; `020406a4` UpdateFlags. Each writes the exact instance field read by SpriteAnim_Draw or its projection updater. Alpha caps the unsigned input at31. UpdateFlags computes `(old & ~mask) | value`, without inventing semantics for the arbitrary mask or falsely restricting value to the mask.

`020406bc` SpriteInstance_InitForProjection clears0x54 bytes, installs visible/neutral-color/full-alpha/unit-scale defaults and initializes previous-world-position cache at+0x1a/+0x1c/+0x1e to-1. This differs from the already-named generic initializer and forces the normal first projection update for a default world position. Its actual constructor caller creates linked instances and then attaches/synchronizes them through the known actor manager.

Accepted position operations: `0203fd2c` SpriteInstance_UpdateProjectedPosition; `0204000c` SpriteAnim_UpdateInstancePositions; `0204007c` DispatchPositionUpdate; `0204037c` CompareProjectedDepth.

The individual updater compares current and previous world coordinates plus the source resource ID, optionally invokes its instance callback, projects to the screen vector, updates depth handling and stores the new cache. The complex terrain helpers retain their original flags/behavior and remain anonymous; accepting the update's overall projection role does not classify those cell formats. The default vector projector02092058 independently performs the already-established isometric sums/differences. The list updater invokes the individual updater for every attached instance; the dispatcher uses that default or the supplied custom callback.

CompareProjectedDepth is the actual comparator passed to MATH_QSort by SpriteAnim_DrawAll. It orders using the first instance's projected Z, then the horizontal world-position sum and the original pointer tie-break. It mutates the first instance's depth on a world-position tie case; this non-pure behavior is explicitly preserved, not rewritten as a conventional comparator.

## Weighted gray, pulse tint and palette callbacks

Accepted: `02048134` Color_GetWeightedGrayLevel; `0204839c` Color_PulseTint; `02048528` Palette_PulseTint; `020487c4` Palette_TintByGrayLevel.

The weighted gray helper uses exact fixed-point coefficients0x4c8/0x963/0x1d5 for the three channels and retains its original rounding/clamp expression. No gamma, standardized luminance, colorimetry or weighted-average equivalence to the separate mean-gray helper is claimed.

PulseTint uses the actual gFrameCounter accessor, the source mean-gray level as a phase shift, modulo30 and the original sine/cosine table. Independent table samples at quarter turns are `(0,4096)`, `(4096,0)`, `(0,-4096)` and `(-4096,0)`. The resulting sine-derived amplitude modulates the supplied tint's channels. Palette_PulseTint maps that operation across the span. TintByGrayLevel instead scales its tint by the source weighted gray level and blends toward that colored-gray target. No gameplay or ailment meaning is assigned to preset tint wrappers.

Accepted callbacks: `0205a620` Color_AddChannels; `0205a5d4` SubtractChannels; `0205a57c` MultiplyChannels; `0205a508` TintGrayChannels; global `02119c98` gPaletteColorTransforms.

The exact four-pointer ROM table is add, subtract, multiply, gray-tint, matching all four configured relocations and its16-byte extent. UnitActor_BlendPalette indexes it by mode and invokes it on three channels. Add/subtract use the established clamp; multiply shifts by5, so its divisor is32, not a silently normalized31. Gray-tint computes the existing mean-gray helper from the original channels and scales the supplied tint by that level. Names describe these arithmetic effects, not unproved mode labels.

## Cached animation layer visibility

Accepted: `0205e698` UnitActor_SetCachedAnimationLayerVisible and `0205e754` SetAnimationLayerVisible.

The base helper finds cached instances using the supplied resource/animation key, indexes the chosen layer and clears bit4 for visible or sets it for hidden. SpriteAnimLayer_Draw begins by returning immediately for that exact layer flag. The higher-level helper resolves the two existing resource variants through02062378 and applies the same operation to both. Neither variant's gameplay category is invented. The actual resource/animation key matches SpriteAnim_Create's packed key; no structure layout is inferred from a database or address alone.

## Texture dimension codes and forwarding entries

Accepted: `02047600` Texture_GetWidthCode; `020476b4` GetHeightCode; `0203f6f0` GetWidthCodeThunk; `0203f6fc` GetHeightCodeThunk.

SpriteFrame_DrawTransformed passes the quad width and height separately to these helpers and stores their results in its width/height code fields. The actual quad draw packet puts those fields at bits20/23 of the texture-image parameter; direct hardware writers corroborate this layout. The helpers retain their exact switches, including the unusual literal0x201 mapping to6 and default0. They are not silently changed to accept0x200.

Both forwarding entries are actual12-byte literal-load/BX thunks to the corresponding code helper. Original instructions preserve incoming r0 and the resulting r0; the void/no-argument matched C drafts do not describe that ABI completely.

## Battle script table and dispatcher

Accepted: `020da5b8` BattleScript_DispatchNative and global `0211abe0` gBattleScriptNativeTable.

Actual battle program binders install this callback for named battle mburst/spa, cride/cride-off and abt script resources. The dispatcher calls ScriptVm_DispatchNativeFunction with the literal table and count115, then delegates unmatched IDs to020ee244. Every one of the115 original ID/callback pairs was independently decoded and checked against a function address and its pointer relocation. The next data symbol at0x0211af78 agrees with115*8 bytes.

Original ARM preserves positive/completed statuses in r0 through a conditional return; on negative lookup status it restores VM/id arguments, calls the fallback and returns its result unchanged. This is a native callback dispatcher despite the void C declaration. It is distinct from packed EventScript command descriptors, the default28 builtins and BattleCalc_DispatchNative.

## Fourteen direct native operations

The14 accepted `BattleScriptNative_` callbacks are:

- `020d7e30` SetUnitActorVisible.
- `020d7e74` PlayUnitActorAnimation, including yielding until its actor queue is empty.
- `020d7efc` GetUnitActorAnimationAndDirection, through two decoded output pointers.
- `020d7f60` SetUnitActorAnimationLooping, through the established manager-aware setter.
- `020d7fb8` SetUnitActorAnimationPaused, through the established manager-aware setter.
- `020d8010` SetUnitActorRotation.
- `020d805c` SetUnitActorScale, converting its two float inputs to fixed-point with the source's signed-half rounding.
- `020d8144` SetUnitActorPivot.
- `020d81a4` GetUnitActorDirection, to typed VM integer result+0x208.
- `020d81e8` SetUnitActorDirection, retaining the current animation and yielding until the existing operation succeeds.
- `020d83f8` GetDirectionDelta, writing the literal two-component deltas for directions0..3 and zeros for an unrecognized direction.
- `020d8518` QueueUnitActorStateAnimation, using the previously-established state-animation service.
- `020d7cc4` GetUnitActorAlpha, reading the exact byte used by the existing getter/setter and renderer.
- `020d7d08` SetUnitActorAlpha.

Each actual ID/table index, callback word, relocation and argument-format string is in `script_extra_06_dispatch.json`. The formats were read from original ARM9 bytes; scales use `%d%f%f`, while other integer/pointer words use the `%d` forms shown by their real code. The actual ITCM ScriptVm_ReadArguments copies those words from the typed value stack into the supplied variables.

Original ARM020d7f30 preserves the actor returned by lookup in r4 and leaves it in r0 for the argument-omitting animation-ID call; it then restores that pointer for the direction query and stores both results through the decoded pointers. The callback names describe the proven actor services and output effects, not guessed unit properties or native ID numbers. Existing null preconditions, numeric flags and mutation behavior are unchanged.

## Completion

All accepted names are descriptive game-code names grounded in real sources, consumers and original dispatch/ABI evidence. Initial ABI-completeness assumptions were refuted and corrected before naming; no unidentified unit flags, slopes or special actor categories were promoted. Previously unresolved generic constructor ownership was established by lookup/pool/release evidence without labeling its category branch. No prior canonical drop was superseded. Confidence is high for the selected effects; remaining leads are in `script_extra_06_unresolved.tsv`. This is research readiness, not a claim that parent application, independent review or full-ROM gating has occurred.

## SDK leads

```tsv
func	func_02003348	FX_Init	drop	Empty static-table FX initializer is compatible, but empty body and startup placement alone do not uniquely establish API identity.
func	func_0201b8e0	NNSi_SndPlayerAllocHeap	drop	Concrete primary implementation and matched body lead retained beyond this sixty-row cap; final caller and collision audit deferred.
func	func_0201be3c	NNSi_SndCaptureStop	drop	Primary implementation and matched body lead retained beyond cap; final ABI and caller audit deferred.
func	func_0201d538	NNSi_SndSeqArcGetSeqInfo	drop	Getter is sequence-archive information lookup, not fader initialization; full final audit deferred beyond cap.
func	func_0201a7a0	NNS_FndInsertListObject	drop	Player priority helpers consume this list insertion routine; retrieve and compare primary FND list implementation before accepting.
func	func_02000970	MIi_UncompressBackward	drop	Registered startup decompression assembly available; primary CRT implementation and full ABI comparison deferred.
data	data_021189e8		drop	Configured interval spans 1792 bytes and may combine a 256-byte decibel table with adjacent pitch data; no whole-object ownership established.
data	data_0211b9a4		drop	Two words hold default digest-key pointer and length, but primary declares two separate statics; no grouped-record ownership claimed.
func	func_0200d1ec	DGT_Hash2CalcHmac	drop	FS caller establishes digest behavior and five-word ABI, but full primary library implementation comparison remains incomplete.
```

## Script leads

```tsv
symbol	evidence_gap_or_supported_followup	next_lead
func_0206d710	Combines a unit-producing service with actor creation, but the unit source/template/clone semantics remain unproved.	Read02066eb0,02066f08 and actual unit model ownership before naming the factory.
func_0206d758	Sets an actor callback pointer through02066f54, but callback message/lifetime semantics need a complete caller audit.	Read actor callback invocation and payload schema; do not label a setter solely from pointer offset.
func_0205dac0	Annotates movement path records using opaque locomotion/resource flags and terrain-cell formats.	Audit02090384,020428e0 and movement descriptors rather than naming its numeric movement types.
func_02092234	Terrain-surface height and slope flags remain unresolved from previous passes.	Use actual cell/resource definitions and writers for the full height family.
func_02065d94	Predicate controls allocation of five linked actor instances, but its gameplay category is not established.	Read actual unit data field definitions and program/resource consumers; do not infer giant or selected unit.
func_020489bc	Preset tint wrapper has a known fixed RGB5 value but no established game-purpose name.	Find meaningful caller/resource context before naming a status or effect category.
func_020489dc	Another preset colorization wrapper; the literal alone is insufficient evidence of gameplay meaning.	Trace palette mode selection and concrete rendered effects.
func_020489fc	Another fixed-color tint wrapper with unproved domain semantics.	Pair actual palette selector writers with resource/UI consumers.
func_02048a1c	Another fixed-color tint wrapper, omitted rather than giving a guessed ailment label.	Resolve mode/resource ownership before choosing a distinct name.
func_0205d878	Stores a unit-linked byte in a companion record; parent/carrier/rider semantics are not established.	Read actual unit property2 and companion member0x21 writers and consumers together.
func_0205d8f0	Stores the parallel unit-linked byte at companion+0x22; domain role remains unproved.	Audit both linked-unit fields without assuming mounts or shared actors.
func_0205e9f4	Tests a five-halfword array in the actor instance, but its ID family and lifetime remain unknown.	Trace array population and SpriteAnim piece-depth/resource consumers before assigning a category.
func_020d7d50	Supported native actor-color getter, omitted only by the60-row cap.	Confirm original native table/format like the accepted alpha getter before proposing the next row.
func_020d7d94	Supported native actor-color setter, omitted at cap.	Pair the established color setter and the original native table entry.
func_020d7de0	Supported native actor-visible predicate with a null-actor fallback, omitted at cap.	Pair UnitActor_IsVisible and the original native table/format.
func_02092058	Supported vector-form isometric world projection, omitted at cap.	Name with its scalar equivalent while preserving both input/output interfaces and signed shifts.
func_020d84cc	Native returns terrain-surface height but its underlying slope/cell contract remains unresolved.	Resolve0209235c and actual terrain data before promoting the native meaning.
```
