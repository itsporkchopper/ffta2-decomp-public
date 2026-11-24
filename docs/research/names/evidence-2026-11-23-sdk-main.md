# SDK rows 01 and 02 verification

All 69 input rows were read in order and compared with current matched C or preserved assembly. Output: 47 keep, 22 fix, 0 drop. Both output TSVs pass `tools/rename.py check`; final names also have no duplicate across the pair. No source/config/documentation or git state was changed.

## Reference implementation evidence

External source definitions were read directly from the following NitroSDK source files, comparing parameter order and implementation behavior to local source. URLs are exact consulted source locations, not search result names.

- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/os/src/os_thread.c — priority queues and rescheduling; proves `OSi_InsertLinkToQueue`, rather than proposed `OSi_InsertThreadToQueue`.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/os/src/os_interrupt.c — DMA and timer callback registration.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/os/src/os_vramExclusive.c — owner-specific VRAM unlock.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/os/src/os_mutex.c — recursive mutex lock/unlock.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/os/src/os_alarm.c — alarm callback trampoline and timer arranger.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/os/src/os_spinLock.c — lock-ID allocation/release bitmaps.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/os/src/os_cache.c — exact cache-set/index flush assembly.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/gx/src/gxasm.c — exact two-argument GX_SendFifo48B/64B assembly.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/gx/src/gx_vramcnt.c — bank mask to LCDC controls.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/mi/src/mi_dma.c — four DMA setup parameters and DMA fill.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/mi/src/mi_memory.c — exact MI_Copy36B assembly.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/fx/src/fx_cp.c — rounded fixed-point hardware square-root result.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/fx/src/fx_mtx33.c — matrix scale application parameter order.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/fx/src/fx_mtx43.c — look-at construction and parameter order.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/fs/src/fs_file.c — read core, file-ID/path open, conversion and seek.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/fs/src/fs_archive.c — send/next/async archive command processing.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/fs/src/fs_command.c — file-command release and completion.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/fs/src/fs_command_default.c — table reading and direct directory seek.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/snd/src/snd_command.c — command allocation/push, completion comparison, static queue roles and processing request.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/snd/src/snd_work.c — shared completion-tag invalidation/read.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/snd/src/snd_main.c — sound mutex wrappers.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/snd/src/snd_alarm.c — callback alarm-ID increment.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/spi/src/pm.c — PM FIFO send, result callback and busy polling.
- https://raw.githubusercontent.com/ljtpetersen/ntrtwl-NitroSDK/main/libraries/rtc/src/external.c — local BCD converter matches behavior of static `RtcBCD2HEX`; descriptive RTC_ConvertBcdToBinary avoids unsupported proposed label.
- https://twlsdk.randommeaninglesscharacters.com/docs/nitro/NitroSDK/os/debug/OS_VSNPrintf.html — four-argument formatting signature.

## Signature and naming details

Local matched source sometimes intentionally omits unused/pass-through arguments. Read-only objdump of existing build/arm9.bin confirms func_02006c28 is a literal-address tail branch to the four-argument bounded formatter, preserving all argument registers. func_0200c428 preserves incoming r1 across construction of the output ID buffer for func_0200c330, confirming the path parameter that its C declaration omits. No ROM build was run.

func_02017098 is an unconditional decimal-digit increment with carry, not the complete rounding operation suggested by __rounddec. It is named MslDecimal_IncrementDigits. The decimal multiplication and ASCII decimal rounding helpers receive descriptive names because the exact internal MSL labels were not established from primary source definitions. Likewise exp-heap and formatter statics receive descriptive module names.

Global names use gCamelCase. data_0211b980 contains both the display-enabled state and the DMA channel, so gGxDisplayState describes the whole record. data_0211ed80 represents grouped command-list and tag bookkeeping, so gSndCommandState avoids claiming an original SDK static symbol.


# B_main_low_01 verification evidence

50 rows: 6 keep, 40 fix, 4 drop. Output identifiers checked against every config/usa/arm9 file, include file, source file; no collisions, duplicates or invalid identifiers. No source/config/docs/tools changed.

## Battle context and unit actors

- func_02088ebc creates func_0206fa3c only when Scene_GetCurrentId (old func_0201f53c) returns 2. That task calls func_0206f4f4, and eventually func_0206f810 to free it.
- func_0206f4f4 allocates and clears 0xc950 bytes, initializes render manager at +0x3dec, actor manager at +0x9db8, RNG at +0xc944, task pointer at +0xc90c, and finally writes the pointer to data_02129a74.
- Literal ROM data read from build/arm9.bin, offset=address-0x02000000: data_0211c734=battle/atprocess.sbn, data_0211c74c=char/NaUnitAnimTable.bin, data_0211c768=char/NaSplash.bin, data_0211c77c=char/NaShadow.bin, data_0211c790=char/NaXLShadow.bin. These are the exact paths passed to the context initializer loader.
- Therefore Battle_GetContext names func_020672ec. data_02129a74 is a control structure, not a bare pointer: +0 context, +4 readiness/control flags, +8 and +0xc counters/status, +0x10 a selection value used by func_0207ba38/func_0207bbfc. Name gBattleControl preserves that distinction.
- Actor manager+0x25a0 is the actor list; +0x25a4 is the render-manager pointer; func_020597e8 allocates a 0xf8-byte actor and stores the unit record pointer at actor+0xc before inserting it into the list. func_0205d83c uses that unit record to read coordinate properties 0x2e and 0x2f through func_020b5424. This establishes UnitActor, not an arbitrary object.
- func_0205d828 is a tail-call thunk. Its matched C omits live r1; ROM assembly loads list head from manager+0x25a0 and branches to List_FindByKey without changing r1. True useful parameters are manager, unit; func_0205d820 returns the unit pointer key at actor+0xc.
- actor+0xc4 is a list of queued action nodes: func_02064358 appends and initializes +0x12 pending state; fade tasks func_0205b74c/func_0205b848 clear the state and remove the node. func_020643cc also forwards live r1 through its omitted-C-parameter call; empty-by-unit wrapper takes manager and unit.
- actor+0x1c embeds a render instance; actor+0x5a == instance+0x3e is alpha. func_020400a0 reads instance+0x3e, func_0203f708 computes scaled 0..31 alpha and passes it as drawing descriptor+4, and func_ov000_01ffb8bc packs that byte into polygon attribute bits 16..20. func_0205e974 sets alpha only when actor+0xf4 bit 2 is clear; func_0205e930 controls that lock. Fade tasks support alpha direction and visibility behavior independently.
- func_020b4e18 property 0x27 returns unit+0x28, tested/written by BitArray_Test/BitArray_Set. Unit_TestFlag and Unit_SetFlag describe the proven flag operation without pretending numeric property 27 is a semantic name. Specific flag bit 1 stays unnamed; func_02064080 temporarily clears/restores bits 1 and 2 around an actor action, but this does not establish either meaning.
- Battle entries are 18 records of 0x48 bytes at func_020bca94(), backed by func_0208333c()+4. func_020b5874 selects slot id-1; func_020b5278 property0x4a returns entry+0. func_020b546c iterates the table, reads that pointer and uses func_020b4e18 plus unit flags; func_02086670 returns it via func_020b58a8, or null for -1. Unit_GetByBattleSlot describes the pointer result; proposed Prop4aOrZero concealed this established relationship.

## Text and messages

- func_02085774 calls Msg_GetString then parses its returned bytes using func_0204a954 and func_0204a968. func_0204aa60 counts visible characters, recursing through embedded text opcode 10 and counting opcode 11 once; func_0204ab30 stops at opcode 0/1. func_02085318 computes glyph widths and handles control opcodes. This proves the marker/opcode helpers are Text functions.
- func_02084844 indexes 47 group ranges [base,base+1000). Msg_LoadGroup maps group number*1000 to this index and loads through gMsgPakPathFmt. Msg_GetString uses the same group buffers and ten-byte record directory as func_02084e74. Group load/free names are supported by these actual owners, not inferred adjacency.
- func_02084e74 initializes an output record: copies metadata from directory entries, allocates s->f2 bytes into s->f4, copies record bytes, sets s->f8=0 and computes text width with func_02084d58. Its initial proposal evidence incorrectly calls the length u32; the destination field is u16.

## Map loader

- func_0208e6cc loads the exact ROM paths map/rom/MapCtrl.bin, map/rom/MapData.idx, map/rom/TexData.idx, map/rom/PlttData.idx (literal data_0211cc14 onward, duplicated from data_0211ccf8). Its context is data_0212eea8 and its state is first u16.
- States0/1 load the control table then state2 is initialized/idle. State3 accepts a requested map; states3..15 load/decode/upload map, textures and palettes, then state16 is loaded. func_0208f29c state16 runs viewport tracking and map-object animation; state17 frees map-specific buffers and resets to state2 (or requests full shutdown). Thus func_0208f048=Map_IsInitialized and func_0208f200=Map_IsLoaded are semantic, not numeric-state placeholders.
- data_0212ee9c first byte still lacks a proven mode meaning. func_0208a94c uses 3/7 to reset it and 0/5 to initialize persistent state, 4/5 to alter entry behavior. Merely seeing scene transitions does not establish which selector it is; both accessors remain dropped.

## Save data

- func_020898e8 gets data_0212b0a0 through func_02083330 and passes it to func_0210d6f4; this copies 0x3400 bytes into a versioned block with checksum and reversible byte obfuscation. func_0210d770 writes a selected block via func_0210d16c.
- func_0210db3c reads selected data with func_0210d93c, which invokes func_0210d03c, reverses the obfuscation and verifies the checksum/version. It then restores 0x3400 bytes into func_02083330() and 0x1600 bytes into func_0208333c(). The former is the main serialized game block, the latter includes the 18 battle-entry records noted above.
- func_0210d03c and func_0210d16c invoke the cartridge backup transfer engine func_0200faf0 using read/write command codes; func_0200f918 copies chunks and submits via func_020104dc. SaveData_GetMainBlock avoids claiming unverified campaign/roster or suspend-save meaning.

## Hardware scroll and object close

- func_020883f4 stores x/y in data_0212eb1c/data_0212eb2c. func_020882ec writes those arrays to 0x04001010/14/18/1c, packing each horizontal offset in low9 bits and vertical offset into high9 bits. These are Engine B BG0..3 scroll registers: Bg_SetSubScroll.
- func_0205373c finds Obj by id and invokes func_0204eabc. That sets phase+0x1a0=3 and releases a subordinate handle. func_0204fa24 phase3 plays offscreen slide, moves public state+0x1a4 through 4 to5 then returns completion. Obj_RequestCloseById describes the operation more accurately than Stop.

## Dropped work leads

- func_020621f8: classify unit flag bit1 by its writers and the clear/action/restore sequence func_02064080; do not name it KO/Dead/Hidden without evidence.
- func_0208ac10 and func_0208ac20: classify data_0212ee9c mode values through func_0208a94c, mode writers, and overlay011 scene entry.
- func_0207b998: returns head at +0x3c, next follows node+0. func_0207bbfc and func_0207bac4 use these per-unit result nodes inside an action-result object, but the domain of owner+0x3c is unconfirmed. Trace func_0207a444 producer and nested results in func_0207bbfc before naming it.
