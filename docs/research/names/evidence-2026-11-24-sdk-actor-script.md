# SDK and actor script naming evidence

Tenth checkpoint: 120 verified symbol names and 149 scoped script bindings.
Types, layout, declaration order, expressions and control flow are preserved.
Unknown flags, slopes, mixed-unit fields and ambiguous views remain unchanged.

## SDK functions and complete global objects

# SDK expansion pass07 evidence

60 proposals: **56 keep (exact primary SDK function labels), 4 fix (descriptive whole-global names), 0 drop**. The accepted globals are one complete constant table and three complete SDK records. No type/layout/expression/control-flow or production-file changes were made; investigation writes only build artifacts. No Git mutation, compiler or build was run.

## Whole-global proof and aliases

All four globals use the project gCamelCase convention and are explicitly descriptive aliases for primary SDK objects, not claims of original SDK spelling. `sdk_extra_07_globals.json` records exact address intervals and every configured label inside them.

- `data_021190e8` -> `gSndVolumeTable`, interval[0x021190e8,0x021193bc), **724 bytes**. The next configured symbol is `gFsDefaultCommandHandlers` at the exact endpoint; no configured interior aliases exist. The primary `static const u8 VolumeTable[SND_VOLUME_TABLE_SIZE]` has724 entries because `SND_VOLUME_DB_MIN=-723`, max0. All724 initializer bytes equal the original ROM interval; SHA256 is `23f9a4739634a8efaf331affbd056dc0584e315fa26d31541a107529b3224660`. Actual sole consumer `SND_CalcChannelVolume.c:11` clamps decibels to[-723,0], indexes `value+723`, and combines the byte with the hardware shift selected at-240/-120/-60. This establishes the table extent and meaning independently of a reference to an arbitrary interior byte. Review09 separately confirmed the bytes; this pass performed its own comparison.
- `data_02121160` -> `gCardRomState`, interval[0x02121160,0x02121380), **544 bytes**. Primary `CARDRomStat` is accessor pointer, control word, cached-page pointer, five dummy words, and512-byte page cache starting at0x20. The next configured symbol exactly bounds the record; no configured interior labels exist. Actual consumers select the accessor, store control, track cached page and read/write the cache exactly as the primary model. A simplified draft aggregate starting at `data_02121140` reaches the accessor at+0x20; this spans neighboring source labels and is not evidence that the earlier scalar owns this record. The proposed name applies to the independently established complete record at0x02121160.
- `data_021213c0` -> `gCtrdgHeaderBuffer`, interval[0x021213c0,0x02121480), **192 bytes**. Primary `CTRDGHeader` has that complete size and primary `headerBuf` owns it. Local initialization DMA-copies cartridge bytes0x80..0xc0, reads module/maker/game fields, copies the156-byte Nintendo logo and sends this exact buffer to ARM7. `data_021213c4` is an **interior alias at+4**, the header Nintendo-logo member; its156-byte copy ends at header+0xa0. It is explicitly retained as an interior label, not counted as another independent global. The next whole object begins at0x02121480.
- `data_02121480` -> `gCtrdgTaskThreadWork`, interval[0x02121480,0x02121568), **232 bytes**. Primary static `CTRDGTaskList` has type `CTRDGiTaskWork`: actual thread storage0xc0, list pointer at0xc0 and36-byte end-task record at0xc4. The initializer clears that exact end task and creates the thread using the base object. Endpoint0xe8 is exactly the next configured symbol. No configured interior aliases exist. The separate pointer at0x02121568 is not part of this object.

## Primary function definitions and real callers

Primary C/header snapshots and SHA256/URLs are recorded in `sdk_extra_07_reference/manifest.json`. RTC and SPI type headers have distinct snapshot filenames (`rtc_type.h` and `type.h`) so their common upstream basename cannot overwrite evidence. The primary implementation and actual matched C or registered assembly were read for every row. The local file is `src/main/OLD.c`, with registered `.s` authoritative for the three assembly functions listed below. `sdk_extra_07_callers.json` records actual caller/registration snippets; base hashes are in the path audit.

| Original | Final name | Primary definition / declaration | Actual caller or owner | Body / extent proof |
|---|---|---|---|---|
| `data_021190e8` | `gSndVolumeTable` | [snd_util.c:128](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_util.c#L128) | `src/main/SND_CalcChannelVolume.c:11` | Descriptive global: 724-byte primary VolumeTable equals ROM, bounded exactly by next symbol and consumed by clamped decibel-to-volume converter. |
| `data_02121160` | `gCardRomState` | [card_rom.c:6](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L6) | `src/main/CARDi_ReadRom.c:17`; `src/main/CARDi_SetCardDma.c:11` | Descriptive global: Complete544-byte CARDRomStat holds accessor/control/cache page and512-byte cache; next symbol bounds it exactly. |
| `data_021213c0` | `gCtrdgHeaderBuffer` | [ctrdg_proc.c:62](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_proc.c#L62) | `src/main/CTRDGi_InitModuleInfo.c:46`; `src/main/CTRDGi_InitModuleInfo.c:47` | Descriptive global: Complete192-byte CTRDGHeader buffer matches DMA/header-copy ownership; data_021213c4 is its Nintendo-logo interior alias. |
| `data_02121480` | `gCtrdgTaskThreadWork` | [ctrdg_proc.c:50](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_proc.c#L50) | `src/main/CTRDG_Init.c:28` | Descriptive global: Complete232-byte CTRDGiTaskWork contains192-byte thread, task-list pointer and36-byte end-task record, ending at next symbol. |
| `func_0200c654` | `FSi_WriteDummyCallback` | [fs_rom.c:29](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c#L29) | `src/main/FSi_InitRom.c:49`; `src/main/FSi_InitRom.c:56` | Four-argument write callback ignores inputs and returns failure; actual ROM/empty archive registration selects this writer. |
| `func_0200c65c` | `FSi_RomArchiveProc` | [fs_rom.c:39](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c#L39) | `src/main/FSi_InitRom.c:52` | File/command procedure locks CARD on activate9, unlocks on idle10 and rejects write1, matching primary command enum. |
| `func_0200c6c8` | `FSi_ReadDummyCallback` | [fs_rom.c:58](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c#L58) | `src/main/FSi_InitRom.c:49` | Four-argument dummy read callback ignores inputs and fails; used specifically for empty archive reads. |
| `func_0200c6d0` | `FSi_EmptyArchiveProc` | [fs_rom.c:67](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c#L67) | `src/main/FSi_InitRom.c:48` | Two-argument empty-archive procedure ignores inputs and returns unsupported for every command. |
| `func_0200c820` | `FSi_GetOverlayBinarySize` | [fs_overlay.c:59](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c#L59) | `src/main/FS_LoadOverlayFile.c:33`; `src/main/FS_StartOverlay.c:28` | One overlay-info pointer chooses compressed24-bit length when COMP flag set, otherwise RAM image size. |
| `func_0200c83c` | `FS_ClearOverlayImage` | [fs_overlay.c:66](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c#L66) | `src/main/FS_LoadOverlayFile.c:34`; `src/main/func_02041cb4.c:36` | One overlay-info pointer invalidates total image/BSS cache range and clears only the BSS tail. |
| `func_0200c878` | `FS_GetOverlayFileID` | [fs_overlay.c:79](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c#L79) | `src/main/func_0200c8a0.c:54`; `src/main/FS_LoadOverlayFile.c:29` | Returns the two-word file ID composed of ROM archive and overlay header file_id; SDK structure-return ABI retained. |
| `func_0200c8a0` | `FSi_LoadOverlayInfoCore` | [fs_overlay.c:89](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c#L89) | `src/main/FS_LoadOverlayInfo.c:64` | Eight arguments select processor overlay table, read32-byte overlay header and resolve its backing file offset/length. |
| `func_0200cb24` | `FSi_CompareDigest` | [fs_overlay.c:214](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c#L214) | `src/main/FS_StartOverlay.c:36` | Three arguments compute20-byte HMAC digest with configured64-byte key and compare digest words exactly as SDK. |
| `func_0200ccac` | `FS_EndOverlay` | [fs_overlay.c:284](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_overlay.c#L284) | `src/main/FS_StopOverlay.c:7` | Repeatedly detaches matching static destructors from the global chain under IRQ lock and invokes them outside the lock. |
| `func_0200f918` | `CARDi_RequestStreamCommandCore` | [card_backup.c:13](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_backup.c#L13) | `src/main/func_0200faf0.c:30`; `src/main/func_0200faf0.c:34` | One common-state pointer chunks cached backup send/receive/verify requests, handles cancel and completes task/callback. |
| `func_0200faf0` | `CARDi_RequestStreamCommand` | [card_backup.c:132](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_backup.c#L132) | `src/main/func_0210d16c.c:21`; `src/main/func_0210d03c.c:24` | Nine arguments set backup source/destination/length/callback/argument/async/request/retry/mode and run or queue the stream worker. |
| `func_02010f9c` | `CTRDGi_TaskThread` | [ctrdg_task.c:52](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_task.c#L52) | `src/main/CTRDGi_InitTaskThread.c:19` | One work pointer drives cartridge worker: copies36-byte request, executes task/result/callback, clears busy and exits when stopped. |
| `func_0200d6cc` | `CP_SaveContext` | [cp_context.c:9](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/cp/src/cp_context.c#L9) | `src/itcm/func_01ff8068.s:121`; `src/main/OS_SaveContext.s:27` | Registered assembly saves divider numerator/denominator, sqrt operand and masked mode bits into CPContext. |
| `func_0200d70c` | `CPi_RestoreContext` | [cp_context.c:28](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/cp/src/cp_context.c#L28) | `src/itcm/func_01ff8068.s:123`; `src/main/OS_LoadContext.s:25` | Registered assembly restores CPContext operands and modes without the public wrapper divide-wait step. |
| `func_0200d748` | `TPi_TpCallback` | [tp.c:117](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/tp.c#L117) | `src/main/func_0200d9c8.c:40` | Three-argument touch PXI callback processes sampling data/ring index, command flags and result/error callbacks. |
| `func_0200d9c8` | `TP_Init` | [tp.c:200](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/tp.c#L200) | `src/main/Touch_Init.c:18` | Idempotent touch initialization clears state and installs touch-tag6 callback after ARM7 readiness. |
| `func_0200da40` | `TP_GetUserInfo` | [tp.c:226](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/tp.c#L226) | `src/main/Touch_Init.c:19` | One calibration output pointer converts NVRAM touch calibration pairs and clears invalid values, returning TRUE as primary API. |
| `func_0200dad4` | `TP_SetCalibrateParam` | [tp.c:267](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/tp.c#L267) | `src/main/Touch_Init.c:22` | One calibration pointer updates offsets/scales and hardware-divider inverses, or disables calibration for NULL. |
| `func_0200dbfc` | `TP_RequestSamplingAsync` | [tp.c:317](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/tp.c#L317) | `src/main/Touch_Update.c:16` | Zero-argument sampling request sends touch command0 and updates busy/error flags with PXI-busy callback handling. |
| `func_0200dc90` | `TP_WaitRawResult` | [tp.c:338](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/tp.c#L338) | `src/main/Touch_Update.c:17` | One touch-data output waits for sampling command, checks error bit and copies the raw point. |
| `func_0200dce0` | `TP_CalcCalibrateParam` | [tp.c:522](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/tp.c#L522) | `src/main/func_0200da40.c:25` | Output plus eight u16 calibration coordinates validate ranges and use two hardware divisions to derive offsets/scales. |
| `func_0200decc` | `TP_GetCalibratedPoint` | [tp.c:595](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/tp.c#L595) | `src/main/Touch_Update.c:18` | Display/raw touch-data pointers preserve touch/validity and convert/clamp coordinates using installed calibration. |
| `func_0200dff0` | `TP_WaitBusy` | [tp.c:671](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/tp.c#L671) | `src/main/func_0200dc90.c:17` | One command-bit mask spins until all selected touch request bits clear. |
| `func_0200e008` | `PMi_Lock` | [pm.c:62](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L62) | `src/main/func_0200e2cc.c:15`; `src/main/func_0200e238.c:16` | Zero-argument PM lock disables interrupts, refuses an active request and atomically marks the request lock. |
| `func_0200e08c` | `PMi_CallCallbackAndUnlock` | [pm.c:95](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L95) | `src/main/func_0200e170.c:32`; `src/main/func_0200e170.c:55` | One result clears PM request lock, detaches callback and invokes it with stored callback argument. |
| `func_0200e0cc` | `PM_Init` | [pm.c:113](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L113) | `src/main/OS_Init.c:36` | Idempotently initializes PM-tag8 receiver, five register reply slots, mutex and LCD-off VBlank counter. |
| `func_0200e170` | `PMi_CommonCallback` | [pm.c:140](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L140) | `src/main/func_0200e0cc.c:38` | Three-argument PM PXI callback decodes register/sync/sleep/blink replies and invokes result completion. |
| `func_0200e2cc` | `PM_SendUtilityCommandAsync` | [pm.c:208](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L208) | `src/main/func_0200e3c0.c:25`; `src/main/func_0200e4e0.c:28` | Utility number/callback/argument acquire PM lock and emit the two-word utility request with command0x63. |
| `func_0200e32c` | `PMi_ReadRegisterAsync` | [pm.c:240](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L240) | `src/main/func_0200e398.c:10` | Register/buffer/callback/argument set PM register result destination and issue read command0x65. |
| `func_0200e398` | `PMi_ReadRegister` | [pm.c:259](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L259) | `src/main/func_0200e5b4.c:8` | Register/buffer synchronous wrapper supplies result callback, waits for PM lock clear and returns completion result. |
| `func_0200e3c0` | `PMi_SetLEDAsync` | [pm.c:302](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L302) | `src/main/func_0200e86c.c:25`; `src/main/func_0200e86c.c:37` | LED mode/callback/argument map ON/high-blink/low-blink to utility commands1/2/3 and reject invalid modes. |
| `func_0200e414` | `PMi_SetLED` | [pm.c:323](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L323) | `src/main/func_0200e86c.c:23`; `src/main/func_0200e86c.c:35` | One LED mode invokes async helper with stack result callback then waits and returns result. |
| `func_0200e43c` | `PM_SetBackLightAsync` | [pm.c:336](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L336) | `src/main/func_0200e4b8.c:10` | Target/switch/callback/argument select exact top/bottom/all backlight utility commands and issue PM request. |
| `func_0200e4b8` | `PM_SetBackLight` | [pm.c:366](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L366) | `src/main/func_0200e4e0.c:17`; `src/main/func_0200e4e0.c:20` | Two-argument target/switch wrapper waits for asynchronous backlight completion and returns result. |
| `func_0200e58c` | `PM_ForceToPowerOff` | [pm.c:465](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L465) | `src/main/CARD_TerminateForPulledOut.c:15`; `src/main/CARD_TerminateForPulledOut.c:19` | Zero-argument synchronous wrapper invokes power-off async callback, waits on success and returns completion result. |
| `func_0200e5b4` | `PM_GetBackLight` | [pm.c:523](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L523) | `src/main/func_0200e4e0.c:15`; `src/main/func_0200e63c.c:74` | Two optional output pointers receive top/bottom backlight bits after synchronous PM control-register read. |
| `func_0200e97c` | `PMi_PrependList` | [pm.c:825](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L825) | `src/main/func_0200ea64.c:8` | Callback-list-head/node arguments link a PM sleep callback at the front. |
| `func_0200e990` | `PMi_AppendList` | [pm.c:835](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L835) | `src/main/func_0200ea4c.c:8`; `src/main/func_0200ea7c.c:5` | Callback-list-head/node arguments append a PM sleep callback, handling the empty list. |
| `func_0200e9dc` | `PMi_DeleteList` | [pm.c:855](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L855) | `src/main/func_0200eaac.c:5`; `src/main/func_0200ea94.c:5` | Callback-list-head/node arguments unlink exactly the matching PM sleep callback. |
| `func_0200ea24` | `PMi_ExecuteList` | [pm.c:880](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L880) | `src/main/func_0200e63c.c:52`; `src/main/func_0200e63c.c:117` | One list head invokes every PM sleep callback with its stored argument. |
| `func_0200ea4c` | `PM_AppendPreSleepCallback` | [pm.c:888](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L888) | `src/main/func_02113d2c.c:13` | One callback node appends to the established pre-sleep callback list. |
| `func_0200ea64` | `PM_PrependPreSleepCallback` | [pm.c:893](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L893) | `src/main/func_0201bc1c.c:10`; `src/main/func_0201b1fc.c:39` | One callback node prepends to the established pre-sleep callback list. |
| `func_0200ea7c` | `PM_AppendPostSleepCallback` | [pm.c:898](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L898) | `src/main/func_0201bc1c.c:11`; `src/main/func_02113d2c.c:16` | One callback node appends to the established post-sleep callback list; physical return value is unused. |
| `func_0200ea94` | `PM_DeletePreSleepCallback` | [pm.c:908](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L908) | `src/main/func_0201bcf8.c:15` | One callback node is removed from the established pre-sleep callback list. |
| `func_0200eaac` | `PM_DeletePostSleepCallback` | [pm.c:913](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/spi/src/pm.c#L913) | `src/main/func_0201bcf8.c:16` | One callback node is removed from the established post-sleep callback list. |
| `func_0200eac4` | `RTC_Init` | [external.c:58](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/rtc/src/external.c#L58) | `src/ov013/func_ov013_02136b54.c:12` | Idempotent ARM9 RTC initialization clears work and installs RTC-tag5 callback after ARM7 readiness. |
| `func_0200eb30` | `RTC_GetTimeAsync` | [external.c:118](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/rtc/src/external.c#L118) | `src/main/func_0200eba4.c:8` | Time/callback/argument lock RTC work, select GET_TIME sequence and request raw time asynchronously. |
| `func_0200eba4` | `RTC_GetTime` | [external.c:148](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/rtc/src/external.c#L148) | `src/ov013/func_ov013_02136b54.c:13` | One time output pointer starts async time read with common-result callback then waits for completion. |
| `func_0200ebdc` | `RtcCommonCallback` | [external.c:637](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/rtc/src/external.c#L637) | `src/main/func_0200eac4.c:19` | Three-argument RTC PXI callback handles decoded time/date/alarm replies, status write continuation and completion results. |
| `func_0200f19c` | `RtcGetResultCallback` | [external.c:999](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/rtc/src/external.c#L999) | `src/main/func_0200eba4.c:8` | Result callback stores common RTC result; its unused second callback argument is absent in the draft. |
| `func_0200f1ac` | `RtcWaitBusy` | [external.c:1032](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/rtc/src/external.c#L1032) | `src/main/func_0200eba4.c:10` | Registered assembly waits while RTC work lock equals ON, exactly matching primary no-argument wait helper. |
| `func_0200f1c4` | `RTCi_ReadRawTimeAsync` | [internal.c:36](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/rtc/src/internal.c#L36) | `src/main/func_0200eb30.c:20` | Zero-argument helper sends primary READ_TIME command0x12 to the RTC command sender. |
| `func_0200f1d4` | `RTCi_WriteRawStatus2Async` | [internal.c:91](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/rtc/src/internal.c#L91) | `src/main/func_0200ebdc.c:94`; `src/main/func_0200ebdc.c:102` | Zero-argument helper sends primary WRITE_STATUS2 command0x27 to the RTC command sender. |
| `func_0200f1e4` | `RtcSendPxiCommand` | [internal.c:116](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/rtc/src/internal.c#L116) | `src/main/func_0200f1d4.c:4`; `src/main/func_0200f1c4.c:4` | One command shifts/masks into RTC-tag5 PXI word and returns whether the FIFO send succeeded. |
| `func_0200f20c` | `RTC_GetDayOfWeek` | [convert.c:140](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/rtc/src/convert.c#L140) | `src/main/func_0200ebdc.c:41`; `src/main/func_0200ebdc.c:56` | One RTC date pointer computes the primary2000-based Gregorian weekday expression using month/year adjustment. |

## ABI and model checks

**Registered assembly:** `func_0200d6cc.s` is the exact primary `CP_SaveContext(CPContext *)` sequence: transfers divider numerator/denominator, sqrt operand and two masked modes. `func_0200d70c.s` is **CPi_RestoreContext(const CPContext *)**. The public `CP_RestoreContext` header wrapper additionally waits for division completion; that extra behavior is absent in this function, so the internal spelling is required. `OS_SaveContext.s`, `OS_LoadContext.s` and the ITCM scheduler call these two helpers through their original literal targets. Their stale C drafts are not used to choose the implementation/ABI.

`func_0200f1ac.s` exactly matches no-argument `RtcWaitBusy`: loads `rtcWork.lock`, loops while it equals ON1 and returns. The address alias `data_02120a78` is the lock at the initialized RTC work-group base+4. The primary registered assembly, not the similar C loop, establishes identity. Raw-ROM instructions for all three assembly routines are preserved in `sdk_extra_07_abi_disassembly.txt`.

**FS callbacks:** the two constant-failure C drafts and constant-unsupported draft have no used parameters. Their identities are established by the actual `FSi_InitRom` registrations and primary `archive.h` callback types: read/write callbacks each receive archive, buffer, position, length; archive procedures receive file,command. In normal mode the writer is `FSi_WriteDummyCallback`; in multiboot/empty mode `FSi_ReadDummyCallback` is installed in the read slot and `FSi_EmptyArchiveProc` in the procedure slot. Thus identical tiny return bodies are not used to guess names. The real ROM procedure handles activate9/idle10/write1 with the exact success/unsupported/unknown results defined in the primary enum.

**Overlay records:** primary `overlay.h` defines the32-byte header,24-bit compressed length/8-bit flags, processor target and backing-file offset/length. Binary-size selection, cache invalidation/BSS clearing, and the eight-argument info reader match those roles. `FS_GetOverlayFileID` returns primary two-word `FSFileID`; raw ROM0x0200c878 uses hidden output r0 and overlay-info r1, storing ROM archive then header file_id. The draft already models a two-word structure return. The BSS clearer has pointer-cast placeholder arithmetic for the numeric total size; the resulting register arguments match total cache length and BSS-only fill length. No declaration or arithmetic is changed.

`FSi_CompareDigest` matches primary output/source/length/key/key-length HMAC call setup and comparison of all20 digest bytes. `mw_dtor.h` defines the three-word next/destructor/object chain used by `FS_EndOverlay`; the latter detaches nodes whose object or applicable destructor falls in the overlay region, invokes outside the IRQ lock and repeats for newly registered destructors. This is complete destructor-drain behavior, not merely a generic list unlink.

**Backup stream:** `CARDi_RequestStreamCommand` has exactly nine one-word arguments: source,destination,length,callback,argument,async,request,retry,mode. Actual save callers pass nine in that order, including receive mode0 and send+verify mode2. The worker chunks data through the256-byte backup cache, uses sector size for erase requests, honors cancel, handles mode-specific cache/copy/request behavior, then clears task flags/wakes/invokes callback. The primary snapshot is a newer SDK variant with an additional subsector branch; this older ROM omits that feature. The complete shared algorithm and unchanged nine-argument contract establish these exact identities; no newer specification field offsets or branches are imported.

**Cartridge task:** primary `ctrdg_task.h` defines the36-byte task record and thread work. The actual worker receives the same work pointer passed as the thread argument by `CTRDGi_InitTaskThread`, copies the pending record, stores task return in result, clears the global busy flag, invokes the callback and exits when the global work pointer is cleared. It does not take an inferred no-argument thread signature.

**Touch:** primary `tp.h`, `tp.c` and `userInfo_ts_200.h` establish TPData (four u16 fields), four s16 calibration values, two NVRAM calibration coordinate sets, scale shifts8/2 and inverse calculations. The nine-argument calibration function takes one output pointer and eight u16 coordinates; its draft Boolean result and primary u32 result both return0/1 in r0. The callback receives tag,data,error from the real PXI dispatcher and processes command0/1/2/16 plus result mappings from SPI enums. `TP_GetUserInfo` unusually returns TRUE even when it zeros invalid calibration; that exact primary behavior is present and explicitly not interpreted as an error-return API. Actual `Touch_Init`/`Touch_Update` exercise initialization, calibration setup, sampling/wait and calibrated conversion.

**Power management:** `pm.c`, `pm.h`, `pm_common.h` and SPI `type.h` define request lock/callback, five register slots, backlight/LED enums, utility command values and callback-node model. The chosen functions match these models and complete bodies. In particular LED status1/3/2 maps to utility1/2/3; top/bottom/all backlight commands are6/7,4/5,8/9; top/bottom output bits are3/2. The synchronous wrappers provide `PMi_DummyCallback` with a stack result and wait only after successful request submission.

The PM append/delete post-sleep wrappers have word-return placeholders in some drafts, while the primary APIs are void. Actual game callers ignore the register residue; original tail calls delegate to the void list helper. No semantic result is assigned to them, and no return type is changed. Node-pointer and callback-argument values use the same one-register ARM representation despite u32/void* placeholder differences. Primary read-register address is u16 versus word-sized draft, and all actual register callers use the small defined register indices.

**RTC:** only primary ARM9 `external.c` initialization is selected; the unrelated ARM7 `control.c` initialization has a different priority argument. ARM9 work layout/sequence enum, `rtc_type.h` raw clock/date/alarm bitfields, FIFO command definitions and actual callback were compared. `RTC_GetTimeAsync` takes time,callback,argument; `RTC_GetTime` is its synchronous one-output wrapper. Primary `RtcGetResultCallback(RTCResult,void*)` ignores its second parameter, so the draft only has the used first result; actual callback invocation still supplies two words. The no-argument send helpers use exactly READ_TIME0x12 and WRITE_STATUS2 0x27, and the generic sender uses RTC tag5, command shift8 and mask0x7f00. `RTC_GetDayOfWeek` matches the full2000-based expression and is called when decoding dates.

## Freshness, collision and preservation audit

`sdk_extra_07_historical_decisions.json` is empty: no accepted proposal reverses or duplicates any canonical accepted/dropped decision, including the58 previously dropped rows. No strengthened-evidence reversal needs record reconciliation.

`sdk_extra_07_exclusion_audit.json` records a scan of all other accepted keep/fix TSV rows, including current Script05/combined/verified queues, plus the naming-tree registry: 3573 accepted rows examined, no old-symbol or final-name conflicts. The final handoff refresh checks the latest queue state again.

Current-tree validator reports **60 valid,0 refused**. Independent `sdk_extra_07_path_audit.json` records59 source/sidecar moves (three same-owner stale C drafts accompany registered assembly) and56 distinct object paths. There are zero existing/queued casefold source or distinct-owner object conflicts. Global names pass the same identifier/token/symbol collision checks; they introduce no new file paths. Every planned source base SHA256 is captured and rechecked at handoff.

All primary snapshot hashes were checked after fetching. The37 successful source/header snapshots preserve provenance; failed optional URL lookups in the manifest are not used as evidence. `sdk_extra_07_unresolved.tsv` has12 explicit lead-only drop rows with empty final names. It includes a separately byte-verified64-byte default overlay digest key as a next-pass lead; that is not a61st accepted row. The Nintendo-logo interior alias is marked as ownership work, not an independent global.

## Completion

Initial assumptions about primary identity, physical argument order, assembly ownership, global extents/aliases, record models and symbol freshness are resolved by the cited current bodies, caller/registration evidence, primary implementation/header snapshots, ROM bytes and read-only validation. No unsupported name is accepted, no production implementation is altered, and all previous output proposals are preserved.

## Actor,appearance and event helpers

# Script and actor discovery pass05

60 supported names: 59 functions and one global. All rows in `script_extra_05_out.tsv` are descriptive `fix` decisions. This is read-only naming research: no production edits, Git mutations, compiler calls or builds were performed. The source is frozen after parent notification that main/naming at3c6d1144 is stable; the separate scoped patch under preparation for prior Script04 owners does not overlap any of these owners.

## Evidence protocol

Initial known facts and assumptions are in `script_extra_05_scan.md`. Each accepted source body, its concrete callers and the relevant producer/consumer or getter/setter definition were read. Scope did not follow address proximity alone.

- **Confirmed:** actor command constructors and the complete consumer agree on the chosen queue roles. No numeric-command placeholder name is proposed.
- **Confirmed:** actual ROM bytes at0x0211a188 are the direction permutation `{0,2,3,1}`. Both configured pointer relocations refer to that address, and the next data symbol is at+4, agreeing with the table extent. Only facing-cycle consumers use it here.
- **Confirmed:** all five selected packed handlers occur in the original descriptor table at0x0211a33c, with callback words matching their configured relocations. `script_extra_05_dispatch.json` records their indices, lengths and pointer addresses.
- **Refuted:** a complete argument list cannot be inferred from matched C extern declarations. Original ARM02094e98/02094ea4 forward the incoming unit r0 into the color/alpha getters despite zero written C call arguments. The palette blend wrapper explicitly rearranges color, weight and mode into r1/r2/r3 after actor lookup. The complete instruction evidence is in `script_extra_05_disasm.txt`.
- **Refuted:** the manager's special actor should not be labeled a UI selection merely because one pointer receives special handling. Construction associates it with five linked animation records and copied world transforms. Accepted names describe that concrete animation group and do not infer a selected unit, giant unit, shadow, weapon or gameplay category.
- **Confirmed:** all60 old/new names are distinct, current anonymous symbols exist, no accepted queue/registry overlap exists, no prior dropped decision is being superseded, and projected source/object paths have no case-insensitive collision. Fresh `rename.py check` reports `60 valid, 0 refused`.
- **Unresolved:** unrelated unit flags, special actor categories, duplicate API historical intent and opaque queued operations remain leads. They are not needed to establish the accepted effects.

`script_extra_05_validation.json` freezes the output digest, original ARM9 digest, all60 config/address/kind records,31 other accepted output tables,59 source moves and hashes of157 selected source/caller/dependency snapshots. The bytes are under `script_extra_05_sources/`; `script_extra_05_callers.json` preserves concrete source references. Parent owns application, later independent review, matching tests and the full original-ROM gate.

## Direction cycle, command pool and processor

Accepted: `0206de14` Direction_WrapCycleIndex, `0206de38` Direction_FindCycleIndex and `0211a188` gDirectionCycle.

WrapCycleIndex repeatedly brings a signed integer into0..3. FindCycleIndex rejects invalid starting indices/facings, traverses the exact four-entry permutation in the supplied direction and returns the corresponding unwrapped index. The only concrete turn caller uses steps+1 and-1, compares the two traversal lengths and maps normalized indices through the table. This distinguishes a cycle index from the facing code itself, without assigning unproved compass labels.

Accepted: `02063ddc` UnitActor_FindFreeCommand, `02064388` UnitActor_PrependCommand and `02064524` UnitActor_ProcessCommandQueue.

FindFreeCommand scans144 records at stride0x20 in the actor manager and tests the activity bit in each command's flags. It returns the first available record and does not mark it active. Existing UnitActor_EnqueueCommand and the newly named prepend helper both obtain such a record, mark it active and insert it into actor+0xc4 through List_Append or List_Prepend respectively. Neither is renamed as an allocator that might guarantee a successful result.

The complete processor switch was read. Kind0 applies an animation and facing;1 waits for animation pause/completion;5 decrements its delay;6 starts a task with the stored callback/context;7 leaves the queue waiting for that task;9 delays then invokes the established Sound_PlayBattleEffect;10 pauses/resumes another known task handle;11 invokes UnitActor_SetPaletteUpdatesEnabled;15 advances a palette-color effect. Other arms and their numeric fields are retained without guessed status names. Completed records are removed from the actor queue, their activity flags cleared and processing continues from the new head.

`0205a4c4` UnitActor_IsWaitingForTask is specifically the `head != NULL && head.kind == 7` predicate. All located kind7 constructors first queue an asynchronous kind6 task. Workers use this predicate before consuming their own wait marker; the general processor returns at that marker. The accepted name describes this producer/consumer protocol rather than a magic command number.

## Animation command construction and state queries

Accepted constructors: `02059abc` UnitActor_QueueAnimationCommand, `02059b60` QueueAnimationWait, `02059b28` QueueAllAnimationWaits and `02059be4` QueueAnimation.

QueueAnimationCommand calls the supplied append/prepend callback and initializes kind0, animation ID, facing and unchanged flags. QueueAnimationWait chooses append/prepend and writes the kind1 animation-wait record. QueueAllAnimationWaits walks the actual actor list and invokes the same constructor with append mode. The higher-level QueueAnimation uses these established insertion operations and a separate kind2 follow-up constructor, arranging order correctly for append versus prepend. It remains the same operation already exposed by UnitActor_QueueAnimationByUnit. The precise higher-level meaning of kind2's resource follow-up is not guessed; its private constructor remains a lead.

Accepted queries: `020591ac` UnitActor_IsAnimationLooping, `020591cc` IsAnimationPaused, `020591ec` IsAnimationFinished and `02059280` GetAnimationId.

The first three call the existing SpriteAnim predicates on the actor's current animation. A missing animation returns false for looping and true for paused/finished, exactly as the source states. GetAnimationId reads the halfword at animation+0x14a; SpriteAnim_Create stores its animation ID there, and SpriteAnim_GetLayerResourceIds independently exposes it as animationId. No unknown record member is renamed merely from its offset.

Accepted looping/pause setters: `02059618` UnitActor_SetAnimationLooping; `020595a8` UnitActorManager_SetAnimationGroupLooping; `02059578` UnitActorManager_SetAnimationLooping; `02059484` UnitActorManager_SetAnimationGroupPaused; `02059454` UnitActorManager_SetAnimationPaused.

The actor loop setter toggles exactly0x400, which SpriteAnim_IsLooping reads. GroupLooping applies it to the manager's main actor animation and five linked animations. GroupPaused calls the established pause setters for the same objects. The two per-actor manager dispatchers choose the group path when the supplied actor is that main actor and otherwise use the individual setter. Construction020597e8 allocates the five-instance records and pointer array; synchronization02058e9c copies their owner's world position, scale, alpha and color into them. This proves related animation records, not their unestablished gameplay category. Other manager animation flags0x4000000/0x8000000 remain unnamed.

## Sound command construction

Accepted: `02059cdc` UnitActor_QueueSoundEffect and `0206e248` UnitActor_QueueSoundEffectByUnit.

The constructor writes kind9 with effect ID at command+0x16 and delay at+0x14. Original ARM instructions independently show the incoming r2/r3 copied into those two halfwords after obtaining the command record. The processor decrements the delay, then passes the effect ID to Sound_PlayBattleEffect. The by-unit wrapper resolves the actor through the actual battle actor manager and invokes this constructor with both values unchanged.

The byte-identical operation at0206e3c8 remains an explicit duplicate-entry follow-up, not an invented semantically different service.

## Color, alpha and palette predicates

Accepted: `0205e994` UnitActor_GetColor; `0206d88c` GetColorByUnit; `0206d8c0` SetColorByUnit; `0206d7fc` GetAlphaByUnit; `0205e930` SetAlphaLocked; `0205ec1c` ArePaletteUpdatesEnabled, all in UnitActor.

GetColor reads the same RGB5 halfword written by UnitActor_SetColor; when that setter's color lock is active, it returns neutral white0x7fff. The by-unit getter uses the same neutral fallback for a missing actor, while the setter forwards to the existing setter. GetAlphaByUnit reads the exact alpha byte written by UnitActor_SetAlpha and returns0 for a missing actor.

SetAlphaLocked is accepted because its bit is directly the guard in UnitActor_SetAlpha: setting it makes later alpha writes no-ops, clearing it allows writes. The fade-out worker intentionally clears the lock around its own write and restores it between yields. This is a proven write interlock, not a guessed unit-status bit. ArePaletteUpdatesEnabled is exactly the predicate whose inverse bit is manipulated by UnitActor_SetPaletteUpdatesEnabled and mirrored into the existing SpriteAnim palette API.

`0206dd28` UnitActor_SetAlphaFactorByUnit writes a separate actor byte, guarded by the original control bit. The renderer02065780 reads this factor either alone for two existing modes or multiplied with primary alpha and divided by31. The accepted name says factor rather than equating it with the already-established primary alpha field. The controlling mode bits are not newly named.

## Fade task lifecycle

Accepted: `0205b9cc` UnitActor_QueueFade, `0205b74c` UnitActor_RunFadeOutTask and `0205b848` UnitActor_RunFadeInTask.

QueueFade creates a kind6 command with one of these exact callbacks and an8-byte actor/count context, followed by its kind7 wait marker. The general processor creates the callback's task and passes that context. FadeOut reduces the fixed-point alpha through yields, clears alpha and visibility, releases the marker and frees the context. FadeIn makes the actor visible, increases alpha through its original condition/loop, installs full alpha, resumes animation, releases the marker and frees the context. The existing by-unit QueueFade API calls this constructor.

No interpolation behavior was normalized: notably FadeIn's existing condition compares its shifted accumulator against0x1f, not0x1f000. These names describe the worker's actual target and effects; they do not promise corrected interpolation for every starting alpha.

## Palette buffers and upload binding

Accepted: `0205ebac` UnitActor_GetSourcePalette, `0205ee10` PreparePaletteBuffer, `0205eef0` PollPaletteReady, `0205eca8` BindPaletteOverride, `0205e924` BindPaletteOverrideThunk, `0203dc10` SpriteAnim_InvalidatePaletteUploads and `0205deb0` UnitActor_ResetPaletteBuffer.

GetSourcePalette updates the relevant animation resource state, requests SpriteAnim_GetPaletteData using the manager's actual sprite manager and current animation, and falls back to the actor's cached source/size. PreparePaletteBuffer uses that returned size and source, allocates the work buffer when required, records a changed source, initializes its work contents and refreshes the binding. The existing eligibility short-circuit remains opaque and unchanged. PollPaletteReady treats disabled palette updates as ready and otherwise attempts this preparation; it is not named as an unconditional buffer-allocation guarantee.

BindPaletteOverride places the actor's work-buffer pointer at animation+0x14c, marks its existing dirty flag and invalidates the layer palette cache. SpriteAnim_Update passes that pointer as the first layer's override argument. SpriteAnimLayer_Update consumes a nonzero override as its actual palette upload source, while retaining each layer's original override restrictions.

InvalidatePaletteUploads sets all four layer cached palette selectors at relative+0x2a to0xff. The layer update compares those selectors against the requested palette index plus offset, schedules the transfer when eligible, then updates the cache. This proves invalidation for a later eligible upload; it does not claim an immediate transfer or override disabled-update modes.

The exact original words at0205e924 are `ldr ip,[pc]`, `bx ip`, literal0205eca8, proving a twelve-byte register-preserving thunk. Both the actual pointer and configured relocation target were checked. Its name explicitly reflects that forwarding entry rather than inventing another palette transformation.

ResetPaletteBuffer copies the source to the work buffer, or applies the verified full desaturation helper when the existing palette mode equals1. It does not itself guarantee a GPU upload. Other palette modes remain anonymous; no ailment meaning is inferred from their numeric selector.

## Palette blend and color arithmetic

Accepted actor operations: `0205a66c` UnitActor_BlendPalette and `0206e8b4` BlendPaletteByUnit. The body splits RGB5 channels, invokes the selected color callback, interpolates from the source channels toward the transformed channels using the requested weight, clamps through Color_ClampChannel, packs the result and binds the work palette. The by-unit adapter's original ARM explicitly rearranges incoming color/weight/mode into the corresponding arguments after actor lookup. It is immediate; no queue operation is claimed.

Accepted primitives: `0204820c` Color_GetGrayLevel, `02048274` Color_BlendBgr555, `0204856c` Color_BlendFx32Channels, `020486b0` Palette_AddTint, `02048948` Color_Desaturate and `02048978` Palette_Desaturate.

GetGrayLevel derives a neutral level from the three channels with the source's exact division, rounding expression and clamp. No weighted-luminance formula or standardized colorimetry is claimed. BlendBgr555 interpolates each channel between two packed colors, using31 as the full-strength denominator and clamping0..31. BlendFx32Channels performs the corresponding three-channel operation in fixed-point channel units and clamps0..31<<12. AddTint first forms a saturated additive target, interpolates toward it and packs each destination entry. Desaturate builds a neutral packed gray using GetGrayLevel and invokes BlendBgr555; Palette_Desaturate maps that operation across the requested entry count. The actor palette-mode1 reset calls this exact path at full strength.

## Per-layer palettes and packed animation adapters

Accepted: `0205920c` UnitActor_ForceLayerPalettes, `02094a18` EventScript_QueueUnitAnimation, and packed handlers `0209d8d8` EventScript_OpPlayUnitAnimation, `0209e108` OpPlayUnitAnimationWithLayerPalettes and `0209fa44` OpQueueUnitAnimation.

ForceLayerPalettes toggles animation flag0x10000. SpriteAnim_Draw explicitly chooses each layer's palette when this flag is set; individual layer flags may still select their own palettes when the force flag is clear. The name therefore says Force, not a capability-style enable/disable promise. SpriteAnimLayer_Update independently uses the same selection condition for palette transfers.

The shared event helper queues an initial animation wait, selects current facing for the encoded sentinel, queues the requested animation/flags and conditionally queues a final animation wait. The ordinary opcode decodes unit/animation/facing and may continue without an event wait when its command flag asks that. The layer-palette opcode passes the helper flag that becomes command flag0x40; the processor's flag application invokes ForceLayerPalettes with that bit. Its separate loader argument follows the same request. This is a complete producer-to-consumer-to-renderer flag chain, not a guessed visual label.

OpQueueUnitAnimation deliberately omits the helper's final animation-wait record while retaining the event actor-queue wait state. Its name does not call the operation asynchronous or claim it never waits.

## Unit appearance commands and child task

Accepted EventScript helpers: `02094ddc` SetUnitAppearance, `02094e74` GetUnitAppearanceValue, `0209aae8` CreateUnitAppearanceTask and `0209ab40` UpdateUnitAppearanceTask. Packed handler `0209df3c` is OpSetUnitAppearance.

The actual setter has three proven modes: repeat a channel into all RGB5 vertex-color components; clamp/set actor alpha; or apply a white palette blend by the supplied amount. Its getter reads the low color channel or alpha, not a guessed numeric actor property. Original ARM shows incoming unit r0 stays intact through the getter mode switch and reaches the by-unit color/alpha calls even where matched C omits explicit arguments.

The task constructor allocates a child context containing unit, appearance selector, starting/ending value and duration. Update initializes a LineStepper, optionally gets the current source value for the sentinel, applies each stepped value through the same setter and finalizes the task context when done. The opcode resolves its unit and either applies the setter immediately or creates this child task and returns the existing child-completion wait state. No unrelated gameplay meaning is assigned.

Accepted opacity helpers: `02094bec` EventScript_SetUnitOpacityEnabled, `02094ca0` SetAllUnitOpacityEnabled and packed `0209dee4` OpSetUnitOpacityEnabled. They choose primary alpha or the verified secondary factor and write0 or31, while preserving the original mirrored unit companion flags. The all-unit form scans18 battle slots. The packed command chooses one resolved unit or all slots. No general visibility-flag meaning or state-bit name is inferred; existing actor visibility gates remain separate.

## Completion and limits

Accepted names have direct source/model/consumer evidence, five original opcode mappings and explicit ABI checks. The initial assumption categories were resolved; two overbroad assumptions about C declarations and UI selection were refuted before naming. Remaining unknown masks, actor categories and duplicated historical APIs are excluded in `script_extra_05_unresolved.tsv`. Confidence is high for these narrower effects. The parent still owns semantic review, identifier application, matching checks and SHA-1 gating.

## SDK leads

```tsv
data	data_021193e0		drop	Bounded future gFsOverlayDefaultDigestKey lead: full64-byte next-symbol extent matches primary fsi_def_digest_key bytes; configured HMAC key pointer/length select this address and64 bytes. Omitted at cap60.
data	data_02121994		drop	Primary __global_destructor_chain lead: overlay destructor drain reads/writes this pointer and next symbol is4 bytes later; trace constructor registration and sibling-base aliases before accepting.
func	func_0200e238		drop	Primary PMi_SendSleepStart lead: two-word PM sleep synchronization and trigger/key-data send; full primary and local bodies available, omitted at cap60.
func	func_0200e4e0		drop	Primary PM_ForceToPowerOffAsync lead: waits for LCD power transition, clears backlights if needed and sends force-off command with callback; full implementation available, cap60.
func	func_0200e63c		drop	Primary PM_GoSleepMode lead: three arguments execute pre/post sleep callbacks, save IRQ/display/LCD state and halt until wake; compare complete trigger and restoration paths.
func	func_0200e86c		drop	Primary PMi_SetLCDPower lead: power/LED/skip-wait/synchronous arguments enforce VBlank delay and alter LCD power with optional LED update; verify complete four-argument contract.
func	func_0200e940		drop	Primary PM_SetLCDPower lead: one switch normalizes ON versus OFF and delegates to internal power helper with no LED and synchronous completion; beyond cap60.
func	func_0200e960		drop	Primary PM_GetLCDPower lead: zero-argument getter returns LCD power bit from0x04000304; compare full caller/primary identity before naming, beyond cap60.
func	func_0200ce4c		drop	Hash initialization lead: writes SHA1 five-word initial state and zero count fields; primary SDK libdgt.a plus dgt.h prototypes available, but implementation/signature comparison remains.
func	func_0200d1ec		drop	Primary DGT_Hash2CalcHmac lead from overlay digest call: output/source/length/key/key-length arguments prepare hash callbacks; compare complete primary library implementation and ABI.
func	func_0200d280		drop	Generic HMAC worker lead: six arguments and hash descriptor perform long-key reduction plus ipad/opad hashing; establish exact primary helper or choose a fully proved descriptive name.
data	data_021213c4		drop	Known Nintendo-logo interior alias at gCtrdgHeaderBuffer+4, length156; it is not an independent global record. Preserve alias ownership when planning any later naming treatment.
```

## Script leads

```tsv
symbol	evidence_gap_or_supported_followup	next_lead
func_0206e3c8	Duplicates the accepted sound-by-unit operation byte-for-byte, but a distinct historical API intent is not established.	Compare all callers before choosing a meaningful duplicate-entry name; do not invent different sound behavior.
func_02059af4	Constructs animation kind2, whose resource-list follow-up role is not completely established.	Read0205d21c,0205d178 and0205d0d4 ownership together with all insertion-order callers.
func_0205929c	Sets a manager animation flag and calls a different-bit setter on the main actor; exact behavior is known but its visual role is unproved.	Trace SpriteAnim_Update flags0x4000000/0x8000000 and each render/resource consumer; do not label from numeric masks.
func_02059310	Toggles animation bit0x8000000 with no complete semantic explanation.	Audit update gating alongside0x10000000 parity and event state before choosing a mode name.
func_02059378	Updates animation bit0x4000000 across the linked group; purpose remains unknown.	Read alternate SpriteAnimLayer_Update passes and all group constructors without inferring shadows or giant-unit ownership.
func_020593ec	Toggles animation bit0x4000000; a flag-value name would not be meaningful.	Resolve its actual update/resource behavior rather than reading the bit in isolation.
func_020597e8	Creates actors and conditionally allocates five linked instances; most mechanics are known, but exact category/precondition semantics need a full owner audit.	Read02065d94 and all constructor callers before naming specialized actor families.
func_0205afd8	Queues a worker using the unit weapon and target tile, but attack versus weapon-effect/service behavior is not fully proven.	Read0205ae9c and02062ab4 with battle action/resource model definitions and real consumers.
func_0206e414	Wraps the preceding target-tile worker; naming depends on that still-unproved operation.	Resolve0205afd8/0205ae9c as one family, then name this and the direct event wrapper.
func_0206e460	Converts a direction into an adjacent tile before invoking the same worker; gameplay role remains unproved.	Resolve the target-tile operation without assuming damage or movement.
func_0209eec8	Packed unit operation chooses explicit tile or facing-relative target and waits on its actor; its underlying action requires more evidence.	Trace0206e414/0206e460 and the weapon/action resource contract.
func_0205e8b4	Sets palette mode bit0x80 or restores source pixels, but the named visual mode is not established.	Read0205def4 branch and02048528 operation before naming the mode.
func_0206dcc8	Sets actor flag0x40, affecting secondary alpha handling, but the complete mode meaning is not established.	Trace every writer and renderer branch rather than naming the bit as a guessed status or invisibility mode.
func_0206dcf8	Clears the same unproved actor mode flag; purpose is not established by paired setters alone.	Resolve0206dcc8 and all consumers together.
func_0209f848	Manipulates a unit companion flag with no proven game role.	Use the actual unit model, mutation history and render/battle consumers before assigning semantics.
func_02092234	Terrain-surface slope/cell flag semantics remain unresolved from prior script pass.	Read actual map cell records and all slope-height writers before naming the surface family.
```
