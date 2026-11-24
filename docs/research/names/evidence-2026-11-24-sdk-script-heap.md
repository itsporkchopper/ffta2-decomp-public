# SDK, event script and heap naming evidence

Ninth checkpoint: 120 verified symbol names and 149 scoped heap bindings.
Types, layout, declaration order, expressions and control flow are preserved.
Ambiguous overlapping struct views remain unnamed.

## SDK sound and cartridge functions

# SDK expansion pass06 evidence

60 proposed functions: **59 keep (exact SDK names), 1 fix (descriptive alias), 0 drop**. Categories:33 sound,22 CTRDG,2 MI,3 CARD. No globals are proposed. Read-only investigation of the private naming tree after pass08 names; no source/type/config/tool/doc edits, Git mutations, compiles or full build.

## Primary proof and naming distinction

All keep rows use actual primary NitroSDK implementation names after comparing matched bodies, signatures/ABI and real callers/registrations. The single fix is `func_0200a3f4` -> `SndCommand_HandleAlarmReply`, an explicitly descriptive name for the ARM9 specialization of SDK static `PxiFifoCallback`. The primary body disables interrupts, calls the sound alarm dispatcher with PXI reply data, and restores interrupts. The new spelling is not claimed to be an original SDK label.

Primary C/header snapshots are in `sdk_extra_06_reference/`; `manifest.json` preserves original URLs and SHA256 hashes. CARD snapshots reused from pass05 retain their original URL/hash provenance. `sdk_extra_06_reference_map.json` maps each proposal to its primary implementation. Current simplified C declarations are not taken as complete SDK contracts; register pass-through and hidden result-pointer cases are checked below.

## Function evidence

For every row, local matched source is `src/main/OLD.c`. Caller/registration snippets are preserved in `sdk_extra_06_callers.json`; base SHA256 and planned paths are in `sdk_extra_06_path_audit.json`.

| Original | Final name | Primary definition | Actual caller / installation | Body proof |
|---|---|---|---|---|
| `func_02009a64` | `SND_StopSeq` | [snd_interface.c:24](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L24) | `src/main/func_0201ba20.c:11` | Enqueues STOP_SEQ command1 with player number and three zero arguments. |
| `func_02009a84` | `SND_PrepareSeq` | [snd_interface.c:30](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L30) | `src/main/func_0201b844.c:28` | Four arguments enqueue PREPARE_SEQ command2 as player, sequence base, offset and bank. |
| `func_02009aac` | `SND_StartPreparedSeq` | [snd_interface.c:39](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L39) | `src/main/func_0201b63c.c:79` | One player argument enqueues START_PREPARED_SEQ command3. |
| `func_02009acc` | `SND_SetPlayerVolume` | [snd_interface.c:61](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L61) | `src/main/func_0201ba20.c:9`; `src/main/func_0201b63c.c:70` | Two arguments set player extFader at byte offset6 with width2, verified against SNDPlayer definition. |
| `func_02009ae4` | `SND_SetPlayerChannelPriority` | [snd_interface.c:70](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L70) | `src/main/func_0201b518.c:10` | Two arguments set player priority at byte offset4 with width1, verified against SNDPlayer definition. |
| `func_02009afc` | `SND_SetTrackAllocatableChannel` | [snd_interface.c:146](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L146) | `src/main/func_0201b844.c:30` | Three arguments enqueue ALLOCATABLE_CHANNEL command9 as player, track mask and channel mask. |
| `func_02009bb0` | `SND_SetupAlarm` | [snd_interface.c:182](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L182) | `src/main/AudioStream_PlayFile.c:95` | Five-argument ARM9 alarm setup registers callback/argument then enqueues command18 with alarm, tick, period and returned ID. |
| `func_02009bf0` | `SND_LockChannel` | [snd_interface.c:207](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L207) | `src/main/AudioStream_PlayFile.c:91` | Two arguments enqueue LOCK_CHANNEL command26 with channel mask and flags. |
| `func_02009c10` | `SND_UnlockChannel` | [snd_interface.c:212](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L212) | `src/main/AudioStream_StopAndCloseFile.c:14`; `src/main/func_0201b304.c:11` | Two arguments enqueue UNLOCK_CHANNEL command27 with channel mask and flags. |
| `func_02009c30` | `SND_SetChannelVolume` | [snd_interface.c:222](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L222) | `src/main/func_0201bdb4.c:23`; `src/main/func_0201bc8c.c:16` | Three arguments enqueue CHANNEL_VOLUME command20 as channel mask, volume and data shift. |
| `func_02009c58` | `SND_SetupChannelPcm` | [snd_interface.c:232](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L232) | `src/main/AudioStream_PlayFile.c:92`; `src/main/AudioStream_PlayFile.c:93` | Ten PCM setup arguments pack channel/timer, data pointer, volume/shift/length and loop/format/pan/start exactly as SDK. |
| `func_02009ca4` | `SND_InvalidateSeqData` | [snd_interface.c:256](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L256) | `src/main/func_0201cc78.c:9` | Two address arguments enqueue INVALIDATE_SEQ command30 as start and end. |
| `func_02009cc4` | `SND_InvalidateBankData` | [snd_interface.c:261](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L261) | `src/main/func_0201cca0.c:10` | Two address arguments enqueue INVALIDATE_BANK command31 as start and end. |
| `func_02009ce4` | `SND_InvalidateWaveData` | [snd_interface.c:266](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L266) | `src/main/func_0201cd20.c:12`; `src/main/func_0201ccd0.c:10` | Two address arguments enqueue INVALIDATE_WAVE command32 as start and end. |
| `func_02009d04` | `SND_SetMasterVolume` | [snd_interface.c:271](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L271) | `src/main/func_0201b2b4.c:7` | One volume argument enqueues MASTER_VOLUME command23. |
| `func_02009d24` | `SND_SetOutputSelector` | [snd_interface.c:276](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L276) | `src/main/func_0201be3c.c:33` | Four output arguments enqueue OUTPUT_SELECTOR command25 in the primary left/right/channel1/channel3 order. |
| `func_02009d4c` | `SNDi_SetPlayerParam` | [snd_interface.c:297](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_interface.c#L297) | `src/main/func_02009acc.c:4`; `src/main/func_02009ae4.c:4` | Four arguments enqueue PLAYER_PARAM command6 as player, byte offset, data and size. |
| `func_02009db8` | `SND_Init` | [snd_main.c:34](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_main.c#L34) | `src/main/func_0201b1fc.c:34` | Idempotent ARM9 sound initialization creates mutex, initializes command system and alarm callbacks. |
| `func_0200a3f4` | `SndCommand_HandleAlarmReply` | [snd_command.c:572](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_command.c#L572) | `src/main/SndCommand_InitPxi.c:8` | Descriptive alias for primary ARM9 PxiFifoCallback: IRQ-locks, dispatches sound alarm reply data and restores interrupts. |
| `func_0200a528` | `SND_AlarmInit` | [snd_alarm.c:24](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_alarm.c#L24) | `src/main/func_02009db8.c:12` | Initializes eight ARM9 alarm callback entries by clearing function, argument and generation ID. |
| `func_0200a578` | `SNDi_SetAlarmHandler` | [snd_alarm.c:137](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_alarm.c#L137) | `src/main/func_02009bb0.c:5` | Three arguments install indexed alarm callback/argument, increment generation ID and return that byte. |
| `func_0200a5a8` | `SNDi_CallAlarmHandler` | [snd_alarm.c:152](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_alarm.c#L152) | `src/main/func_0200a3f4.c:7` | One packed reply decodes alarm index/ID and invokes callback only if generation matches. |
| `func_0200a5ec` | `SND_GetPlayerStatus` | [snd_work.c:64](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_work.c#L64) | `src/main/func_0201b63c.c:42` | Invalidates and returns the playerStatus word at offset4 of established SNDSharedWork. |
| `func_0200a640` | `SNDi_InitSharedWork` | [snd_work.c:355](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_work.c#L355) | `src/main/SND_CommandInit.c:38` | One work pointer clears statuses/tags, initializes sixteen players and variables to defaults, then flushes all640 bytes. |
| `func_0200a6bc` | `SND_CalcChannelVolume` | [snd_util.c:303](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_util.c#L303) | `src/main/func_0201bc8c.c:15` | One decibel value clamps to minus723..0, looks up volume and packs shift selected at minus240/minus120/minus60. |
| `func_0200a72c` | `SND_AssignWaveArc` | [snd_bank.c:30](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_bank.c#L30) | `src/main/func_0201c768.c:53` | Bank/index/archive arguments unlink the previous archive association and insert the new wave-archive link under mutex. |
| `func_0200a7f8` | `SND_DestroyBank` | [snd_bank.c:86](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_bank.c#L86) | `src/main/func_0201cca0.c:11` | One bank pointer unlinks all four wave-archive associations under mutex with SDK cache stores. |
| `func_0200a890` | `SND_DestroyWaveArc` | [snd_bank.c:129](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_bank.c#L129) | `src/main/func_0201cd00.c:9`; `src/main/func_0201ccd0.c:11` | One wave archive pointer traverses its bank links and clears both archive and next pointers under mutex. |
| `func_0200a8d8` | `SND_GetFirstInstDataPos` | [snd_bank.c:319](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_bank.c#L319) | `src/main/func_0201ce30.c:15` | SDK eight-byte structure return uses hidden r0 output pointer to initialize program/index to zero; bank argument is unused. |
| `func_0200a8f8` | `SND_GetNextInstData` | [snd_bank.c:333](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_bank.c#L333) | `src/main/func_0201ce30.c:20`; `src/main/func_0201ce30.c:27` | Bank/output/position arguments enumerate simple, drum-set and key-split instruments with primary iterator advancement. |
| `func_0200aaa8` | `SND_GetWaveDataCount` | [snd_bank.c:386](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_bank.c#L386) | `src/main/func_0201cd68.c:21` | One wave archive pointer returns waveCount at offset56 defined by the actual SDK header. |
| `func_0200aab0` | `SND_SetWaveDataAddress` | [snd_bank.c:392](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_bank.c#L392) | `src/main/func_0201cd68.c:36`; `src/main/func_0201cd20.c:10` | Archive/index/address arguments set one wave offset table word under mutex then store that cache range. |
| `func_0200aae4` | `SND_GetWaveDataAddress` | [snd_bank.c:409](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/snd/src/snd_bank.c#L409) | `src/main/func_0201cd68.c:18`; `src/main/func_0201cd20.c:9` | Archive/index getter resolves nonzero offsets below main-memory base relative to archive and preserves absolute addresses. |
| `func_020099d8` | `MIi_CardDmaCopy32` | [mi_dma_card.c:5](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/mi/src/mi_dma_card.c#L5) | `src/main/func_0200fe50.c:12` | DMA/source/destination/size arguments check DMA conflicts and zero length then arm fixed-source continuous card DMA32. |
| `func_02009a4c` | `MI_Init` | [mi_init.c:3](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/mi/src/mi_init.c#L3) | `src/main/OS_Init.c:29` | Zero-argument ARM9 initialization gives all WRAM to ARM7 and stops DMA channel0. |
| `func_0200fe50` | `CARDi_SetCardDma` | [card_rom.c:72](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L72) | `src/main/func_0200ff74.c:77`; `src/main/func_0200fea4.c:45` | Zero-argument page setup arms CARD DMA for512 bytes then emits B7 page command and starts ROM control. |
| `func_0200fea4` | `CARDi_OnReadCard` | [card_rom.c:83](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L83) | `src/main/func_0200ff74.c:73` | Zero-argument card-data IRQ stops DMA, advances one page and either rearms or completes task and callback. |
| `func_0200ff74` | `CARDi_TryReadCardDma` | [card_rom.c:98](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/card/src/card_rom.c#L98) | `src/main/CARDi_ReadRom.c:38` | One ROM-state argument tests DMA eligibility, manages cache ranges and installs card-data IRQ before first DMA page. |
| `func_020107fc` | `CTRDGi_InitCommon` | [ctrdg.c:11](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L11) | `src/main/func_02010ba4.c:18` | Zero-argument helper clears the four-byte CTRDG work record and obtains its cartridge lock ID. |
| `func_02010834` | `CTRDG_IsOptionCartridge` | [ctrdg.c:65](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L65) | `src/main/func_02010b5c.c:10` | Zero-argument predicate requires current cartridge presence and negates initialized AGB cartridge flag. |
| `func_0201085c` | `CTRDGi_IsAgbCartridgeAtInit` | [ctrdg.c:70](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L70) | `src/main/func_02010898.c:6`; `src/main/func_020108e0.c:6` | Zero-argument getter returns the initialized isAgbCartridge bit from the primary CTRDG module-info record. |
| `func_02010874` | `CTRDG_GetAgbGameCode` | [ctrdg.c:76](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L76) | `src/main/func_0201e490.c:13` | Zero-argument getter first checks current cartridge presence then returns initialized AGB game code. |
| `func_02010898` | `CTRDGi_GetAgbGameCodeAtInit` | [ctrdg.c:87](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L87) | `src/main/func_02010874.c:7` | Zero-argument getter returns module-info gameCode only when initialized cartridge is AGB. |
| `func_020108bc` | `CTRDG_GetAgbMakerCode` | [ctrdg.c:99](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L99) | `src/main/func_0201e490.c:11` | Zero-argument getter first checks current cartridge presence then returns initialized AGB maker code. |
| `func_020108e0` | `CTRDGi_GetAgbMakerCodeAtInit` | [ctrdg.c:110](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L110) | `src/main/func_020108bc.c:7` | Zero-argument getter returns the module-info makerCode halfword only for an initialized AGB cartridge. |
| `func_02010904` | `CTRDG_IsExisting` | [ctrdg.c:147](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L147) | `src/main/func_02010c58.c:65`; `src/main/func_020108bc.c:6` | Validates module ID and game code against live cartridge header under bus/timing lock and sets sticky removal flag on mismatch. |
| `func_02010a10` | `CTRDGi_ChangeLatestAccessCycle` | [ctrdg.c:192](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L192) | `src/main/func_02010904.c:19`; `src/main/func_02010c58.c:44` | One timing-record pointer saves cartridge first/second ROM cycles and selects18/6-cycle timings. |
| `func_02010a58` | `CTRDGi_RestoreAccessCycle` | [ctrdg.c:201](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L201) | `src/main/func_02010904.c:33`; `src/main/func_02010c58.c:49` | One timing-record pointer restores both saved cartridge ROM-cycle fields in EXMEMCNT. |
| `func_02010a8c` | `CTRDGi_LockByProcessor` | [ctrdg.c:210](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L210) | `src/main/func_02010904.c:18`; `src/main/func_02010c58.c:42` | Lock-ID/state arguments save interrupt state and acquire cartridge bus unless already held by this processor. |
| `func_02010ae8` | `CTRDGi_UnlockByProcessor` | [ctrdg.c:233](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L233) | `src/main/func_02010904.c:34`; `src/main/func_02010c58.c:50` | Lock-ID/state arguments unlock only a newly acquired cartridge lock and restore saved interrupt state. |
| `func_02010b0c` | `CTRDGi_SendtoPxi` | [ctrdg.c:242](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L242) | `src/main/func_02010ed4.c:5`; `src/main/func_02010c58.c:70` | One data word is retried through cartridge-tag13 PXI with one wait loop between failures. |
| `func_02010b5c` | `CTRDG_Enable` | [ctrdg.c:410](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg.c#L410) | `src/main/func_02010ba4.c:30` | One Boolean updates permission flag and MPU cartridge-region access for non-option cartridges under IRQ lock. |
| `func_02010ba4` | `CTRDG_Init` | [ctrdg_proc.c:21](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_proc.c#L21) | `src/main/OS_Init.c:34` | Idempotently initializes cartridge common/module info, PXI callbacks, task thread and default disabled permission. |
| `func_02010c58` | `CTRDGi_InitModuleInfo` | [ctrdg_proc.c:64](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_proc.c#L64) | `src/main/func_02010ba4.c:24` | Zero-argument module setup copies cartridge header under bus lock, exports module fields and waits for ARM7 initialization reply. |
| `func_02010e4c` | `CTRDGi_CallbackForInitModuleInfo` | [ctrdg_proc.c:138](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_proc.c#L138) | `src/main/func_02010ba4.c:23` | Cartridge PXI callback accepts command1 and sets ARM7-initialized work flag, otherwise terminates. |
| `func_02010e78` | `CTRDGi_PulledOutCallback` | [ctrdg_proc.c:153](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_proc.c#L153) | `src/main/func_02010ba4.c:26` | Cartridge PXI callback accepts command17 once, runs user pullout callback and conditionally terminates. |
| `func_02010ed4` | `CTRDG_TerminateForPulledOut` | [ctrdg_proc.c:186](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_proc.c#L186) | `src/main/func_02010e78.c:15` | Zero-argument termination sends cartridge command2 before OS_Terminate. |
| `func_02010ee8` | `CTRDGi_CallbackForSetPhi` | [ctrdg_proc.c:235](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_proc.c#L235) | `src/main/func_02010ba4.c:29` | PXI callback ignores all supplied values and clears the pending PHI-clock lock flag installed by cartridge initialization. |
| `func_02010efc` | `CTRDGi_InitTaskThread` | [ctrdg_task.c:10](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_task.c#L10) | `src/main/func_02010ba4.c:28` | One work pointer initializes task records and creates cartridge worker with1024-byte stack and priority20 under IRQ lock. |
| `func_02010f88` | `CTRDGi_InitTaskInfo` | [ctrdg_task.c:41](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/ctrdg/src/ctrdg_task.c#L41) | `src/main/func_02010efc.c:16`; `src/main/func_02010efc.c:17` | One task-info pointer clears the full36-byte primary CTRDGTaskInfo record. |

## Sound command and model verification

The17 selected sound interface wrappers were compared to primary `snd_interface.c`. The15 direct command wrappers have an independent enum check against `command.h` in `sdk_extra_06_command_id_audit.json`. The other two delegate player-field updates: actual `SNDPlayer` in `seq.h` proves one-byte priority at4 and two-byte external volume fader at6. These field roles were not inferred from bare offsets.

Command9 is allocatable channel, with player/track-mask/channel-mask arguments; it is not a local-variable setter. Command20 is channel volume, with channel-mask/volume/shift. Command18 alarm setup first registers callback/argument and obtains its byte generation ID, then enqueues alarm/tick/period/ID. Actual `AudioStream_PlayFile` supplies five arguments including its buffer-alarm callback. The10-argument PCM command14 packing matches the SDK exactly; streaming supplies distinct channel buffers and pan values. These constants were established from the enum, not recalled.

`bank.h` was read for all8 bank/wave helpers: four bank-to-archive links, archive top-link/count/offset table,10-byte instrument parameters,12-byte instrument records,8-byte iterator, drum bounds and eight key splits. Local unlink/insertion/cache-store/lock sequences match the primary bodies. The iterator advances program/index exactly as the simple/drum/key-split branches require. Relative offsets below0x02000000 resolve from the archive; larger nonzero values remain absolute.

`work.h` defines the shared finished tag/statuses,16 players with16 signed variables and tick counter, and16 global variables. This establishes player-status getter and shared-work initialization. Its640-byte total matches the flush; `SND_CommandInit` installs the same work buffer before initialization. Existing global names were not used as sole proof.

The channel volume converter has the primary clamp[-723,0], thresholds-240/-120/-60 and packed volume/shift. **All724 bytes** of its actual ROM lookup table at0x021190e8 equal the primary `VolumeTable` initializer; `sdk_extra_06_volume_table_audit.json` records byte count and matching SHA256 values. The next symbol begins0x021193bc, exactly724 bytes later. The fully bounded table is a future global lead only, respecting the60 accepted-symbol cap.

## ABI details hidden by C drafts

- `SND_GetFirstInstDataPos` has primary return type `SNDInstPos {u32 prgNo;u32 index;}` and an unused bank parameter. The ROM at0x0200a8d8 receives the hidden8-byte result destination in r0 and zeros both result words. Caller0x0201ce30 puts the stack result address in r0 while retaining incoming bank in r1, then copies both words into the iterator passed to `SND_GetNextInstData`. Matched C models the hidden pointer as its only explicit argument. The primary iterator model and full caller sequence establish the exact SDK identity; no signature edit is proposed.
- `SND_PrepareSeq` consumes four incoming words. Caller `func_0201b844` has only one parameter in its C draft, but ROM preserves r1/r2/r3 unchanged and sets r0 to player number before the call. The command routine saves and repackages all four words into command2, matching player/base/offset/bank primary order. Naming preserves these simplified prototypes.
- `SND_SetMasterVolume(int)` consumes r0. Its source-level no-argument wrapper at0x0201b2b4 is an exact load-address/BX tail trampoline in ROM, passing r0 unchanged to0x02009d04. The latter forwards r0 as volume in command23. The wrapper declaration therefore does not establish a zero-argument API.
- The sound alarm-reply and cartridge init/pullout callbacks have only their two used leading parameters in C drafts; primary callback ABI has tag/data/error in r0/r1/r2. The actual `PXIi_HandlerRecvFifoNotEmpty` dispatches all three. Unused trailing error does not affect code. The PHI callback has no C parameters and ignores all three supplied words, matching primary code that only clears the pending-clock flag.
- Cartridge processor locking uses the ARM9 primary `void(u16,CTRDGLockByProc *)` variant, not the ARM7 Boolean variant. The first argument is one lock-ID register, the second is a two-word output record (`locked`, `irq`). C uses a word-sized ID; the actual callers obtain16-bit lock IDs. Retry restores IRQ state before waiting; paired unlock conditionally frees the new lock and restores saved IRQ state.
- Maker-code APIs return primary u16; the local helper loads a halfword, and returns zero or the zero-extended maker code in r0. Draft word-sized return declarations therefore agree on all actual results. Game caller `func_0201e490` compares maker0x3130 and game code0x45584641, corroborating the two fields.
- `CARDi_OnReadCard(void)` is installed as card-data IRQ. Its completion calls card-ID read then pullout check consecutively without clobbering returned r0, despite void/no-argument draft declarations. It then clears busy/task/cancel state, wakes waiters and invokes callback(argument), matching the primary inline task-end contract.

`sdk_extra_06_abi_disassembly.txt` preserves the raw-ROM instructions for these cases, PCM packing and cartridge locks. All60 selected source owners are C files; this selection does not mistake a stale C draft for a registered assembly owner. No declarations/types/expressions/control flow are modified.

## Cartridge, CARD and MI verification

Primary `ctrdg_common.h` defines cartridge header/module-info and commands. The local module record agrees on module ID, three expansion IDs, initialized AGB/sticky-removal bits, maker and game code. Initialization copies the real header under bus/timing lock and exchanges command1 with ARM7. Presence checking uses ROM discriminator0x96, alternate module-ID image and optional AGB game-code equality; mismatch sets sticky removal. This distinguishes current presence tests from AtInit getters.

`exMemory.h` proves first-cycle encoding3 is18 cycles and second-cycle encoding0 is6 cycles. The save/change/restore helpers use the same EXMEMCNT fields and two-word model. Cartridge enabling follows primary permission/MPU access logic for non-option cartridges. Initialization installs cartridge init/pullout/PHI callbacks and creates its task worker. `ctrdg_task.h` proves the36-byte request model,1024-byte stack and priority20 used by the two task initializers.

`MI_Init` matches its complete two-call ARM9 primary body. Card DMA32 matches the four-argument primary implementation: automatic-DMA conflict check, fixed-source check, zero-size return, channel wait and continuous card receive control. Actual CARD setup supplies channel,0x04100010,destination,512 in that order. `dma.h` and `mi_dma.h` were read for the relevant control definitions.

The CARD helpers are identified by complete behavior, signatures and the call chain: try-DMA takes ROM state and checks alignment/channel/TCM/page/length before cache management and IRQ installation; set-DMA has no arguments and arms512-byte fixed-source DMA before B7 read command/control; card IRQ completion advances exactly one512-byte page and repeats or completes. Primary `card_rom.h`/`card_common.h` establish state and inline completion ownership. No global state record or interior pointer is renamed.

## Freshness and collision audit

Canonical historical decisions were explicitly checked: `sdk_extra_06_historical_decisions.json` is empty. None of these60 symbols has an earlier accepted or dropped canonical row, including the58 previously dropped entries. No record reversal/reconciliation is required.

`sdk_extra_06_exclusion_audit.json` checks all accepted keep/fix rows across other TSVs, including combined/verified and in-progress proposals, plus the current registry. At the final recorded snapshot,3,333 accepted rows were scanned and no old/final-name overlaps found; the audit is refreshed at handoff.

Naming-tree validator command `python3 -B tools/rename.py check /Users/jocole/misc-repos/ffta2-decomp/build/research/names/naming-pass1/sdk_extra_06_out.tsv` reports **60 valid,0 refused**. The independent path audit records60 source moves,60 distinct object paths, base SHA256 values, and zero source/object casefold conflicts against current occupants or accepted queued future paths. The descriptive fix is explicitly distinguished from exact SDK names.

`sdk_extra_06_unresolved.tsv` has12 lead-only drop rows with empty final name. They cover remaining backup-stream APIs, cartridge task worker, overlay and hash helpers, and the completely verified volume-table boundary as a future global. No accepted61st row is hidden there.

## Completion

Initial assumptions about identity, real ABI, primary structure fields, current symbol freshness and portable filenames were verified by current sources/configuration, primary bodies/headers, actual callers/registrations and ROM instructions. The hidden ABI cases are explicit; no unsupported semantic claim remains in the60 accepted rows. Original code/types and all previous outputs are preserved.

Integration side investigation: main-only child c7084a11 changes the text of one `.c.key` sidecar through broad integrate.sh substitutions; no compiled source/header/configuration changes. Root has fast-forwarded naming to that commit. See `integration_delta_gate08_review.md`; the selected C source hashes remain valid.

## Event script and direct game helpers

# Script and event helpers discovery pass04

60 supported names: 59 functions and one global, all descriptive `fix` decisions in `script_extra_04_out.tsv`. No production source, configuration, documentation, registry or Git state was changed. Only research files under build were written. No compiler, build or matching command was run except one `match.py brief func_02113398` inventory request, which reported its existing registered match; the rest of this pass used source reads, direct original-binary disassembly and the read-only rename preflight.

## Evidence protocol and frozen sources

Known at entry: HANDOFF records complete matching source and seven original-ROM naming gates. Parent authorized investigation of the remaining script/VM operations and direct game adapters, with no guessed flag, property or opcode semantics. Initial assumptions and investigation actions are recorded in `script_extra_04_scan.md`.

The following assumptions were resolved before accepting the names:

- **Confirmed, operation ownership:** each accepted body was read, with direct callers and named service definitions. Address proximity alone did not establish a module. `script_extra_04_callers.json` preserves actual references and line excerpts, including the sole name-entry adapter caller.
- **Confirmed, original dispatch ownership:** all 15 selected packed handlers occur in the original ARM9 descriptor table at 0x0211a33c. Each callback word equals its configured relocation target. The selected typed builtin separately appears as native ID16, table index12, in the 28-entry native table at 0x021199c4. These are different interpreters. `script_extra_04_dispatch.json` gives every opcode index, encoded byte length, table address and callback target.
- **Refuted, complete C prototypes:** `02095660` calls the immediate view setter with one written C argument, but the original ARM branch reaches `0208fa4c` with both incoming r0/r1 unchanged. The second coordinate is live. The actual state-animation adapter calls also set manager r0, unit r1 and mode r2 explicitly, although one nested C declaration omits a parameter. Names describe the machine operation; no signature is changed.
- **Confirmed, new namespace ownership:** the current registry, all other accepted output tables and the persistent decision ledger have no accepted-old or final-name overlap. None of these rows resolves a prior drop. Portable source and object projections have no collision. The production renamer independently reports `60 valid, 0 refused`.
- **Unresolved, other flags and gameplay meanings:** the path bitmap's stronger meaning, unit flag masks, slope record interpretation and silent native operations remain leads, not accepted names. Their uncertainty has no bearing on the narrower accepted operations.

`script_extra_04_validation.json` freezes all 60 symbols, their configuration/address/kind, the output digest, ARM9 digest, checked output tables, 59 planned source moves and hashes of 174 relevant source snapshots. The corresponding source bytes are under `script_extra_04_sources/`. The inherited namespace's pending sound/SDK/game group finished applying during discovery; final snapshots were taken after the parent announced that tree stable. Original addresses in this report are stable research IDs; future names resolve through `tools/rename.py which`.

## Managed name-entry overlay

Accepted: `02113398` NameEntry_StartWithOverlay, `021133d0` NameEntry_PollAndReleaseOverlay, `02132e58` gNameEntryOwnsOverlay, and packed handler `0209f3c4` EventScript_OpStartNameEntry.

The complete wrapper/poll pair and all references to the shared word were read. Only mode1 sets the ownership word to1 and calls Overlay_LoadSlot with absolute slot12 before NameEntry_Start(mode). Other modes still invoke NameEntry_Start without that load. The completion wrapper calls NameEntry_IsDone; a false result returns0, while a true result conditionally unloads the current overlay if this ownership word is nonzero, clears it and returns1. The global is the ownership of the wrapper's load, not a claim that the overlay could not already have been resident. No character-name/clan-name interpretation of mode1 is inferred.

The overlay implementations independently identify their task: ov012/NameEntry_Start guards gNameEntryWindow and creates the name-entry UI object with the unchanged mode; NameEntry_IsDone is exactly the window-handle-zero predicate. The only caller of the main starter is the packed handler. That handler first invokes a verified empty hook, passes cmd[2] as mode, installs the completion poll at context+0x1c and an empty cleanup hook at+8, then returns0x15. EventScript_UpdateTask case21 invokes the poll, waits for nonzero, invokes cleanup and resumes. The empty hooks remain unnamed.

## Manager, queue task and queue state

Accepted manager helpers: `02090fb8` InitManager, `0209100c` ReleaseManager, `02091340` ResetThreadSlots, `02091304` GetOriginSceneId and `02091324` SetOriginSceneId, all in EventScript.

Init allocates0x49c bytes through heap2, clears the allocation, initializes exactly twelve thread slots to -1 and records Scene_GetCurrentId through the scene setter. Release kills the registered event threads, frees that allocation and clears the pointer. ResetThreadSlots only assigns sentinels; its name does not claim task destruction. GetOriginSceneId returns the same saved u16 that the queue completion branch reads before freeing the manager and uses for its scene-return routing. The setter may be used by commands to choose a different return scene; it remains a scene identifier rather than a guessed game progression field.

Accepted queue task helpers: `020912b8` CreateQueueTask and `020912e4` DestroyQueueTask. Original ARM instructions show Task_Create(2, EventScript_UpdateQueueTask,0,0x82), then a store of returned r0 to control+4. Destruction kills ID0x82 and clears that word. The outer two-word queue-control record has a manager pointer at+0 and queue task at+4. These functions' local `extern G` views differ from helpers' `extern G *` view of the first word; no record or declaration is generalized or changed.

Accepted queue phase helpers: `02091ba8` RequestQueueStart, `02091bd0` ResetQueueState, `02091bec` GetQueueState and `02091bfc` IsQueueActive. The start request first tests the saved queue count and only then sets event state+0x36 to1 and updates the associated manager byte. EventScript_UpdateQueueTask consumes1, assigns2 during preparation, assigns3 after starting the primary event task and assigns4 when that task disappears. Completion clears the phase through02091bd0. IsQueueActive is explicitly `phase != 0`, so pending and finishing phases count as active. It is not merely a running-task-pointer query. `0203bb38` ScriptBuiltin_IsEventQueueActive writes that predicate to typed VM+0x208 and returns completed status2; its actual native ID16 was independently checked in the ROM table.

No name is assigned to the unrelated manager phase bytes, mode flags or saved event progression fields.

## Event coordinate paths

Accepted: `0209157c` EventPath_GetBuffer; `02094eb4` BuildStraight; `02095064` LoadDefinitions; `020950f0` GetNodeCount; `02095120` FindSharedEndpoint; `020951fc` Concatenate; `02095374` CopyPoints. Accepted direct packed adapters are `0209d5b4` OpBuildStraightPath, `0209d688` OpLoadPathDefinitions and `0209d6e0` OpConcatenatePaths in EventScript.

The actual manager allocation accommodates seventeen0x40-byte buffers at manager+0x34. GetBuffer accepts indices0..16 and rejects null-manager/out-of-range accesses. A record is four bytes; coordinates are bytes2/3 and byte1==0xff is the terminal marker. BuildStraight accepts only axis-aligned unequal endpoints, fills the selected buffer, emits inclusive increasing/decreasing tile coordinates, then duplicates the last coordinate in the terminal record. The helper used by unit movement (`02095470`) copies these points, queries map occupancy using each coordinate pair, then supplies the path to actor/unit movement helpers. This establishes coordinate paths rather than a generic byte array.

Boundary behavior is preserved, not normalized: BuildStraight permits endpoint distance15, which emits sixteen point records before the extra terminal record; node counting scans only sixteen records and returns -1 if no terminal is encountered. CopyPoints may reverse point order and rebuild the terminal, or copy coordinate pairs forward while retaining an encountered marker. Its name intentionally does not promise to copy the unrelated first two bytes of every record.

FindSharedEndpoint compares both first coordinates and terminal coordinates, writes endpoint indices and returns which pair matched. Concatenate uses those endpoint indices, copies the two source buffers locally, joins point sequences while avoiding their shared endpoint, emits its terminal and invokes the existing bitmap setter. The exact unusual copy length in the original is retained. No claim is made that the bitmap means dirty, valid, used or allocated; its setter remains anonymous.

LoadDefinitions walks at most0x22 packed records. A record with high bits set requests a concatenation using nibble slot selectors; otherwise three bytes encode the destination and two coordinate pairs. Byte0==0xff stops parsing. The three opcode adapters independently decode those same arguments; OpLoadPathDefinitions locates its data relative to the end of the current command using the actual descriptor length and signed/word offset behavior already present in the source.

## Map view position and interpolation

Accepted map APIs: `0208fa4c` Map_SetViewPosition, `0209001c` Map_MoveViewPosition and `0209010c` Map_IsViewMoving. Accepted internal helpers: `0208b7ec` MapView_SetPosition, `0208c174` InitTimedMove, `0208c1f4` InitMoveBySpeed, `0208c2cc` UpdateMove and `0208c3e4` CancelMove.

Map_GetViewPosition independently reads context+0x20/+0x22. The internal setter writes those same signed coordinates, marks the context refresh bit and derives its additional view coordinates. Public SetViewPosition guards the initialized/locked state, invokes that setter and cancels the active interpolator. MoveViewPosition guards the loaded/locked state, compares the requested destination against these current coordinates and initializes the move at context+0x68. IsViewMoving tests this object's active u16 count at+0x10 (context+0x78), with unloaded maps returning false.

The timed initializer stores source/destination coordinates, sets the requested count and clears elapsed count. The speed initializer instead derives the active count from twice the endpoint distance and the supplied speed, with a minimum of1. Both retain a mode choosing the existing lookup interpolation versus two LineStepper instances. No unproved easing name or speed unit is assigned. UpdateMove increments elapsed count, computes both coordinates and clears the active count on reaching the destination. CancelMove just clears that count. The actual map update0208f29c polls IsViewMoving, advances UpdateMove and forwards the results to SetPosition, establishing the shared object's ownership.

Accepted event helpers: `02095660` EventScript_MoveMapView and `020956f4` EventScript_IsMapViewMoveDone. The former chooses immediate positioning or one of four interpolated settings and returns packed-runner continue0x10 or callback-wait0x15. Its mode0/default branch goes directly from the switch to a BL0208fa4c without changing incoming r0 or r1; this proves two-coordinate forwarding despite the one-written-argument C call. The poll returns `!Map_IsViewMoving()`.

Packed OpMoveMapView `0209cdc0` decodes two signed16 view coordinates plus mode/rate, invokes that adapter and installs the poll only when needed. OpMoveMapViewToUnit `0209ce10` resolves a unit, reads its tile coordinates, computes the projected tile position and subtracts the view offsets before invoking the same adapter. No arbitrary unit property meaning is required.

## Tile, world and projected coordinates

Accepted: `020920c0` Map_WorldToTilePosition, `02092154` Map_TileToWorldPosition, `02091fe4` Map_ProjectWorldPosition and `020921c0` Map_ProjectTilePosition.

The inverse scale pair uses horizontal steps32 and vertical height steps16; the tile-to-world path centers the two horizontal axes at+16. ProjectWorldPosition computes screen X=(worldX-worldZ)/2+0x200, screen Y=(worldX+worldZ)/4-height/2+0x100 and its depth term worldX+worldZ+0x80, with the source's signed rounding and optional output pointers preserved. ProjectTilePosition performs the tile centering/scaling and calls this projector. Unit_GetTilePosition, UnitActor_GetWorldPositionByUnit and the map-view-to-unit adapter independently establish which inputs are horizontal versus height. The projection is also used by sprite/effect/map consumers; it is not named as a VM-only operation.

The more complex terrain/slope surface methods02092234/020922fc/0209235c remain follow-up leads because their record flags and height offsets need a full cell-format audit. No meaning is assigned from a mask alone.

## Localized event messages and token advance

Accepted: `02093c0c` EventScript_GetMessageData, `02085078` EventMessage_ReadRecord, `02084d58` EventMessage_MeasureMaxLineWidth and `02085318` EventMessage_GetTokenAdvance.

Event resource preparation loads the localized event message payload and stores it at resource+0x14. GetMessageData reads exactly that slot. ReadRecord indexes ten-byte records, resolves a relative text pointer, initializes its output view and calls the maximum-line measurement. Concrete consumers0209c2c8/02099f1c/0209a114/0209a46c pass that resolved view to UiText_SetString and segment iteration. This establishes localized message records without guessing every metadata member's purpose.

MeasureMaxLineWidth scans the encoded text limit, uses the established Text_IsControlCode/GetControlCode/GetControlArgument family, tracks line advances and resets or compares at line-control tokens. GetTokenAdvance reads glyph advance from the font tables for ordinary bytes and handles control-token contributions using Text_GetLineWidth, dynamic values, fixed advance or signed cursor adjustments. The name says advance because control codes may return a negative displacement; this is not a promise of a nonnegative glyph width. Both functions retain their original u8 arithmetic, control handling and pointer preconditions.

The adjacent event section accessor02093c1c remains unnamed: the message reader does not use its corresponding argument, so being passed beside the message data is insufficient evidence of an index-table role.

## Unit state animation and facing

Accepted: `02094494` EventScript_QueueUnitStateAnimation, `020944dc` QueueAllUnitStateAnimations, `0209455c` GetDirectionTowardTile, `020946c4` QueueUnitTurn and `0206e8f8` UnitActor_QueueTurnByUnit. Their opcode adapters are `0209d518` OpQueueUnitStateAnimation, `0209d584` OpTurnUnit and `0209e540` OpSelectUnitFacing in EventScript.

The single-unit helper passes actual manager r0, unit r1 and mode r2 to the already-established UnitActor_QueueStateAnimationByUnit and returns the original unit. The all-unit form scans eighteen battle-slot records at stride0x48, obtains their unit handles through BattleSlot_GetProperty and invokes the same adapter. No ailment or unit property name is inferred from the gating check. The opcode supports one unit or all slots, can skip waiting for one encoded mode and otherwise enters the existing queue-empty wait state.

GetDirectionTowardTile obtains the actor world position and current direction, converts the target tile center through32*tile+16 and selects the direction of the dominant ground-plane displacement. No cardinal labels are needed. QueueUnitTurn compares against Unit_GetDirection, queues the initial animation and invokes0206e8f8 with delay4. The latter follows the four-direction permutation, chooses a shortest traversal, preserves animation state and appends direction-bearing command kind0 and delay kind5 between intermediate facings. Independent command consumer02064524 confirms kind0 supplies the direction to0205f014 and kind5 decrements its count and yields until zero. Existing UnitActor_GetDirection/Unit_GetDirection establish the facing field.

OpTurnUnit resolves its unit and requested direction, enters actor-queue wait when a unit is returned and otherwise continues. OpSelectUnitFacing chooses a facing from one of its supported sources, including another unit or explicit tile coordinates, invokes the same turn helper and waits. Its name does not invent meanings for the other selector modes or unit properties. The matching C declarations and all numeric flags are unchanged.

## Remaining audio command adapters

Accepted six packed wrappers: `0209d754` OpStopMidi, `0209d978` OpStopSoundEffects, `0209f528` OpPlaySelectedSoundEffect, `0209f560` OpStopSelectedSoundEffect, `0209f59c` OpFadeSelectedSoundEffectVolume and `0209f88c` OpDuckStreamVolume in EventScript.

EventAudio_SetPlayer/GetPlayer and resource loading independently establish slot0 MIDI, slot1 event sound effects and slot2 the cloned event sound-effect player. The two fixed stop commands use slots0/1; they wait one ordinary frame only when a player existed. The selected-player forms choose1 or2 from a command byte, start the supplied sequence, stop or fade the selected player, and enter the existing frame-wait state as appropriate. Their names do not call the selector a hardware sound channel.

The stream duck wrapper is a specific convenience operation, separate from the already-named arbitrary percentage fade command. It requires active streamed audio, chooses50% or100%, avoids an already-current target, fades over60 updates and waits30 updates only on the50% path. No soundtrack identity, voice-over purpose or pan meaning is inferred.

## Completion and limits

All accepted names are source/caller-backed descriptive game names. No exact SDK name was proposed and no external API recall was used. Five initial assumption categories were resolved as above; unresolved semantics were excluded and kept in `script_extra_04_unresolved.tsv`. One incomplete-prototype assumption was refuted and resolved with actual ARM instructions. Confidence is high for these narrower accepted roles, not for the omitted gameplay meanings.

The parent owns application, matching tests, independent semantic/binding review and the full original-ROM SHA-1 gate. This research output is not a claim that those later checks have run or that the naming campaign is complete.

## SDK leads

```tsv
func	func_0200f918		drop	Primary CARDi_RequestStreamCommandCore lead: local cached backup transfer worker has older feature branches; verify complete version-specific body before accepting exact name.
func	func_0200faf0		drop	Primary CARDi_RequestStreamCommand lead: nine arguments store transfer, callback, request, retry and mode roles; full body/signature review remains beyond cap60.
func	func_02010f9c		drop	Primary CTRDGi_TaskThread lead: worker copies36-byte request, executes task/result/callback and clears busy state; primary body already preserved, cap60 reached.
func	func_0200c65c		drop	Primary FSi_RomArchiveProc lead: ROM activate/idle commands lock/unlock CARD and write command rejects; compare FS command enum and actual two-argument archive callback.
func	func_0200c820		drop	Primary FSi_GetOverlayBinarySize lead: local returns24-bit compressed size when compressed flag set, otherwise RAM size; read actual overlay header and callers before naming.
func	func_0200c83c		drop	Primary FS_ClearOverlayImage lead: invalidates image cache and clears BSS using overlay RAM address/size fields; verify argument roles and exact SDK model.
func	func_0200c878		drop	Overlay file-ID getter lead: returns archive/file-ID two-word record derived from overlay info; compare primary function and hidden-structure-return ABI.
func	func_0200c8a0		drop	Overlay-info reader lead: selects ARM9/ARM7 overlay table, reads32-byte header and obtains file top/length; verify full eight-argument primary signature.
func	func_0200cb24		drop	Primary FSi_CompareDigest lead: computes keyed20-byte digest using configured key and compares all digest words; establish exact digest API and arguments before naming.
func	func_0200ccac		drop	Primary FS_EndOverlay lead: detaches and invokes static destructors whose object/function lies in overlay RAM image; compare complete destructor-node model and reentrant drain loop.
func	func_0200ce4c		drop	SHA1 context initialization lead: writes the five standard initial hash words and clears count state; locate exact primary SDK/MSL API and context layout before naming.
data	data_021190e8		drop	Fully bounded future lead gSndVolumeTable:724-byte interval ends at next symbol0x021193bc, all724 bytes equal primary VolumeTable, and SND_CalcChannelVolume owns its lookup; omitted only at60 cap.
```

## Script leads

```tsv
symbol	evidence_gap_or_supported_followup	next_lead
func_020915b8	Sets a per-path bitmap bit during construction, but valid versus dirty versus allocated meaning is not established.	Find a consumer that reads manager+0x474 before naming the flag operation.
func_02092234	Converts a map cell to world position and conditionally adjusts height; the cell flags and subheight format are incompletely audited.	Read02090384 and actual map-cell records together with all position writers.
func_020922fc	Projects the preceding terrain-surface conversion and preserves its result; excluded with its unproved terrain model.	Resolve02092234 and the complete slope/cell-height contract first.
func_0209235c	Samples world-surface height with directional slope handling; mask0x40 and recordbytes need actual cell-format proof.	Trace02090384 cell definitions, terrain resources and writers to fields8/9.
func_02093c1c	Returns an event section passed alongside messages, but the message reader ignores this parameter.	Find an actual reading consumer; do not infer message-index ownership from the neighboring argument.
func_0209e918	ORs an encoded mask into unit+0xa, but the status/flag family is not established.	Trace every writer and consumer of the exact unit flag member.
func_0209f848	Sets/clears0x4000 in a companion unit record; gameplay meaning remains unproved.	Read mutations and renderer/battle consumers before assigning an ailment or mode.
func_0209fb08	Clears unit+0xa bit0x800, whose semantic role remains unknown.	Trace the matching setter and queue/unit processing gate.
func_0203b910	Decodes an integer without an observable effect in this build.	Use actual script-program call sites and native-table contract; do not name a numeric-argument no-op.
func_0203b92c	Decodes two integers behind the mutation restriction check without proving the game operation.	Find real bytecode callers and the absent/disabled service contract.
func_0209d890	Changes a bounded saved record count through020f1358; identifying it as item inventory needs the actual saved model and resource table.	Read020f1220, save block ownership and object-ID classification before naming the packed command.
func_0209182c	Returns an allocated0x8000-byte buffer supplied to a secondary resource heap during map reload; stronger resource/content ownership not yet traced.	Pair02023d14 and02114510 with all resource-heap allocation consumers.
func_0209183c	Allocates the same backing buffer once; omitted with its unresolved resource-heap domain.	Resolve the buffer's consumers before assigning a public scratch/texture/model name.
func_02091868	Frees the same backing buffer and nulls its pointer; omitted with its unresolved resource-heap domain.	Resolve0209182c and the allocation lifetime as one group.
func_0206de14	Supported normalization of a direction-cycle index to0..3; omitted only because this pass reached60 accepted rows.	Pair0206de38 and data0211a188 to preserve cycle-index versus encoded-facing distinctions.
func_0206de38	Supported search for an unwrapped direction-cycle index in the four-entry permutation; omitted at cap.	Audit all incoming step values and table ownership before selecting the exact public name.
func_02064524	Supported actor command-queue processor; full kind0/delay5 semantics verified in this pass, but other command kinds need a complete operation audit.	Read all switch arms and queue constructors before accepting a broader interpreter/update name.
```
