# Additional ScriptVm / EventScript / BattleCalc names

Output:vm_extra_01_out.tsv,60 new verified rows (57 functions,3 data symbols). Every accepted function was read from matched C or assembly; dispatcher/caller relationships and ROM tables were independently checked. No source/configuration/docs/tools changes, git operations or builds. Only build research outputs were written.

## Scope and evidence model

Two separate bytecode systems are established by their actual interpreters. ScriptVm is a typed expression machine used by battle calculation and other native-call clients. EventScript reads packed commands and returns scheduler wait statuses. Their program formats, operand storage, callbacks and contexts are distinct. BattleCalc binds ScriptVm programs with its own native callback; no EventScript field interpretation was applied to BattleCalc. Existing named ScriptOp arithmetic callbacks and all earlier/queued naming outputs were excluded.

## Typed ScriptVm context and program format

- 0203aab4 dispatches signed-byte opcodes. Immediate/lvalue operands occupy64 records of8 bytes at context+0; each record has kind+0 and value/pointer payload+4. 01ff8e70, already verified, decodes integer/float literals, local/global values and direct/dereferenced lvalues. The native argument system uses a separate32-bit value stack.
- Context layout established by interpreter, bind and native helpers: +0x200 s16 value-stack top; +0x202 s16 local frame base; +0x204 integer loop counter; +0x208 integer result; +0x20c float result bits; +0x210 bytecode offset; +0x214 saved argument-stack top; +0x216 s16 operand depth; +0x218 u16 local value-stack capacity; +0x21a s16 wait counter; +0x21c native callback; +0x220 linked function-task list; +0x224 eight20-byte function-task records; +0x2c4 program pointer; +0x2c8 globals pointer; +0x2cc local value-stack pointer. Further owner/result/restriction fields at+0x2d0/+0x2d4/+0x2d8 exist but their complete contracts remain client-specific. Fixed context size is0x2dc.
- 0203a750 calculates0x2dc+4*(programGlobalWords+runtimeStackWords). 0203a760 reads program headeru16+2 and includes the requested stack capacity. 0203a788 binds stack storage at context+0x2dc and globals immediately after runtimeStackWords, sets program/callback and installs0203c0d8 when callback isnull. 0203a7b8 allocates/clears this context;0203a800 kills linked function tasks and frees it, returning its program pointer. 0203a770 clears the selected global words.
- 0203a838 parses %d and %f varargs (%f reads promoted double and converts to float bits), pushes arguments in reverse order onto the value stack and appendszero return sentinel. 0203a97c additionally sets the entry bytecode offset from program header+0xc. It prepares an entry call; it does not run the interpreter itself. 01ff9218 copies the top value-stack arguments into caller-supplied output pointers according to %d/%f, without converting float bits.
- 0203a9c4 reads the function lookup root from program header count+0, nodes at+0x10. Each8-byte node: u16 functionID,+2 u16 entry-block index shiftedleft4,+4 u16 greater-ID child,+6 u16 smaller-ID child;0xffff means absent. A preserve flag copies/restores the fixed0x2dc context around execution. Appended globals/local storage are not copied, so the name/evidence claims frame preservation, not whole-memory rollback. Argument top is restored after the call.
- 01ff90f4 implements assignment: pop RHS and lvalue, select direct/reference local/global destination, convert numeric representation when needed, store and push assigned value. 0203b6cc decrements the native wait counter and invokes the interpreter when it reacheszero.

## Interpreter operation contracts

0203aab4 directly links existing ScriptOp_* arithmetic callbacks and the previously verified power/modulo/logical-not helpers. It also handles operand clearing; raw value-stack adjustment and frame base; conditional/unconditional relative branches; switch lookup; loop counter; temporary operand spills/restores on the value stack; integer/float result registers; return sentinel; integer/float conversions; relative calls; native callback yields; raw local/global addresses and embedded string pointers. This supports ScriptVm_Run rather than a gameplay-specific VM name. No invented names were assigned to numeric opcodes inside this single function.

## Default native builtin table

0203c094 searches supplied {u32 functionID,callback} records and returns-1 if absent. 0203c0d8 calls it with ROM table data_021199c4 and exact count28, mapping unknown IDs to completed status2. The table was read directly from existing build/arm9.bin. Its ID->callback associations agree with every chosen source, including four pad-state IDs sharing0203b968. data_021199c4 is gScriptBuiltinTable.

Accepted builtins and direct proof:

- 0203b810: reads%d, calls abs, stores integer result+0x208.
- 0203b844: reads%f and stores helper020197cc output at float result+0x20c. Read its matched hand-written assembly: separates float exponent/significand, halves exponent, uses restoring digit-square-root iterations and rounds the result; negative nonzero inputs produce NaN/domain handling. This establishes square root without renaming that SDK helper or relying on address position.
- 0203b878: stores requested wait count+0x21a and returns yield1, paired with0203b6cc countdown/resume.
- 0203b8ac: advances shared RNG a randomly selected number of times and stores its finalu16; no uniform-distribution claim was made.
- 0203b968: native selector7/8/9/10 stores held/pressed/repeat/released pad flags. 0203b9f0/0203ba94 select those event modes and test bit1(A)/bit2(B).
- 0203bbe4 reads a logical menu cue and uses0203b700, which maps seven cues to the already verified menu-effect archive. 0203bc08 reads archive selection plus effect ID and calls the menu/battle wrappers.
- 0203bcf4/0203bd30 read/write saved flags through the established SaveData accessors. 0203bd8c/0203bdc8 read/write saved-byte variables. Mutation builtins test context+0x2d8 and trap when restricted; the complete origin of that restriction flag was not renamed.
- 0203be1c creates or kills a task attached to a bytecode function ID. 0203b780 locates a zero-usage slot in the eight-record array;0203b7bc finds its task record, pushes an empty argument list and calls0203a9c4 with preservation enabled. Thus ScriptBuiltin_SetFunctionTaskEnabled and its ScriptVm helpers are supported. No arbitrary timing or asynchronous-memory-isolation claim was made.

## BattleCalc binding and native separation

02070074 loads five program pointers from data_0211c71c. Independent direct reads of its five ROM string pointers give battle/calc/e_calc.sbn,h_calc.sbn,t_calc.sbn,t_mix_calc.sbn,v_calc.sbn. 02070478 binds one program into its ScriptVm context with stack capacity0x100 and callback02070224, pushes typed arguments and calls a function ID. 02070174 handles their shared lifetime; both were already verified by B4 and excluded here.

02070224 is BattleCalc_DispatchNative. It obtains the calculation owner from VM+0x2d0. Native request4 calls0206f264, independently read as a per-battle LCG returning the upper16 bits, falling back to shared Rand_NextU32 when no battle exists. Requests0x11/0x12 write/read the owner's calculation registers and fields, with parsed typed arguments through01ff9218. Remaining requests delegate to020cceb0. Its fields belong to the calculation owner, not the EventScript scheduler context.

## Packed EventScript format and context

0209c888 reads a little-endianu16 command ID at codeBase+instructionOffset. It calls the indexed handler, adds the indexed command byte length, and continues only for status0x10. ROM data_0211a33c is an8-byte descriptor array {u32 byteLength,u32 handler};data_0211a340 is its+4 callback member, indexed with the same8-byte stride. Names gEventScriptOpcodeTable/gEventScriptOpcodeHandlers reflect this aliasing rather than asserting two independent arrays. Direct inspection found185 consecutive descriptor-shaped records before non-function data; no array bound was invented in source.

0209c8e8 scans lengths until the handler pointer equals a supplied endpoint; returned size includes that final command. It is a command-block measurement primitive, not a C string or opcode-number-specific helper.

Event context fields proved across02099128,020991d4,020992b4 and0209922c: +0 optional parent/completion context; +4 owning task; +8 wait counter/auxiliary word; +0xc wait selector/completion byte; +0xd scheduler state; +0xe logical thread ID; +0x10 instruction byte offset; +0x14 packed command-stream base; +0x18 owned-stream flag; +0x1c wait callback. Full event contexts allocate0x60 bytes; helper tasks may request smaller derived contexts. No ScriptVm stack offsets are used here.

02099128 allocates the task and zeroed context, establishes ownership, and sets parent+8 tochild task and parent+0xc tozero. Completion helper020991a8 (unproposed lead) sets parent+0xc toone and frees the derived context. 020991d4 selects packed bytecode from the event script offset table returned by02093bec. 020992b4 calls the command dispatcher and subsequently processes frame waits, thread waits, callbacks, resource completion and child-task completion. Termination statuses0x2d/0x2f call020914b4 on the owning task.

## Event thread ownership and commands

- data_0212eec8 points to a manager with primary task+0 and twelve registered thread slots+4, each using-1 empty sentinel. 0209137c scans for a free slot, rejecting an encountered existing matching logical ID except the anonymous ID0x80. It returns at the first free slot; this does not prove a global duplicate-ID check after gaps. Its name is only EventScript_FindThreadSlot.
- 020913e0 attaches only to an empty slot;02091404 detaches by matching task pointer. 02091458 queries a logical ID or wildcard0xff. 020914b4 releases task-owned copied bytecode when indicated, frees its context, clears primary ownership if equal and kills the task. 02091538 invokes destruction for all registered threads and resets their slots.
- 0209922c forks a child using the parent's code base, parent instruction offset plus requested displacement, and logical thread ID. ROM handlers0209ca90/0209cadc decode the named or anonymous form, adding their own command length before the fork target is computed.
- 0209cb28 detaches the current registered task then returns termination status;0209d284 returns the plain termination status. 0209cb3c enters wait state0x11 while the selected registered thread exists;020992b4 polls it. 0209cb70 destroys all registered threads.
- 0209cc14/0209cc24/0209cc3c decode8/16/32-bit frame counts into event+8 and return wait state0x12. 020992b4 decrements that count on subsequent task updates. U8/U16/U32 in final names describe encoding width, not numeric opcode IDs.
- 0209d28c adds a signed displacement to the instruction offset; the dispatcher then adds normal command length. The source decodes four bytes then casts to signed16; no implementation change was made.
- 0209d2c4/0209d2fc decode flag/byte-variable writes and invoke established saved-data accessors. 0209d324 decodes a signed script index and calls the previously verified queue append; those are distinct functions and names.

## Unresolved and subsequent leads

These were deliberately not added merely to increase count:

- 0203b910/0203b92c/0203bc5c/0203bcb0/0203c064 are argument-consuming or constant-result stubs whose intended native API meanings are unproved.
- 0203bb38 returns a boolean event-phase query;0203bb50 returns a map-state coordinate pair;0203bb9c sets VM+0x2d4 and returnsstatus3. Their higher-level contracts need their clients.
- 0203bef4 reads properties from020bc680;0203bfe8/0203c00c read/write a saved companion bit. No guessed gameplay/status names were assigned.
- 020991a8 completes a derived child task by marking its parent's completion byte and freeing the child context; it is an immediately supported next naming target beyond this60-row cap.
- Event queue helpers020d3afc(count),020d3aa4(pop),020d3aec(peek),020d3b0c(clear) remain new targets from C3's separate leads. The saved firstu16 getter020d3a5c is still not the queue count.
- 0206f264 is a proved battle-specific RNG primitive, but was not added to avoid overlapping B4/SDK follow-up work.
- Additional packed commands are available in the verified event descriptor table. Each should be checked through its concrete target and scheduler state; table position alone does not establish gameplay meaning.

## Completion checks

60 rows,57 functions plus3 globals; valid unique C identifiers and Module_VerbNoun/gCamelCase names. Checked every original symbol and proposed name against current main and naming-worktree configuration, include/types.h and all other completed/queued naming-pass1 *_out.tsv files, including sdk_extra and resource_data outputs: no missing originals, duplicate targets or name collisions. Only this discovery group is complete; the full naming campaign and later scoped-variable work remain ongoing. The integrator owns application and ROM validation.


# Additional SDK names: bounded pass 02

60 additional symbols: 60 keep, 0 fix, 0 drop. All are function names; no new global aliases are proposed. `python3 tools/rename.py check build/research/names/naming-pass1/sdk_extra_02_out.tsv` reports `60 valid, 0 refused`. Completed and queued output/verified TSVs (including resource and VM batches), plus tools/renames.txt, were checked for both old and final name collisions: none. No source/config/docs edits, git operations, builds or subagents.

## Proof details

Each local matched C or preserved assembly body was compared against the exact SDK implementation listed below. Argument order was checked in the body and actual callers/callback installation. Where the call is indirect, ROM dispatch-table bytes and the verified caller establish it.

- Filesystem default dispatch table at 0x021193bc, read from existing build/arm9.bin, contains these nine addresses in command order: 0x200b16c, 0x200b198, 0x200b1c4, 0x200b25c, 0x200b388, 0x200b56c, 0x200b918, 0x200b998, 0x200b9c0. SDK fs_command_default.c defines the same ordered read/write/seekdir/readdir/findpath/getpath/openfast/opendirect/close table. FSi_TranslateCommand calls gFsDefaultCommandHandlers[command](file), proving the file-argument ABI even for the ignored-argument CLOSEFILE stub.
- The read/write command handlers preserve the return value of the archive callback; matching C expresses those forwarding bodies as void, but the ROM and dispatch ABI use the FSResult return register. The handler meaning follows the actual callback field, file-cursor update and table slot, not address proximity.
- The GX bank wrappers were checked against the actual GX_VRAMCnt_ definition in [gxstate.h](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/include/gxstate.h). The known gGXState base is 0x0211e8e4; the 13 u16 members are lcdc, bg, obj, arm7, tex, texPltt, clrImg, bgExtPltt, objExtPltt, sub_bg, sub_obj, sub_bgExtPltt, sub_objExtPltt. Reset/disable wrappers use the correct member and SDK helper, and clear the appropriate main/sub extended-palette enable bit where required. No interior pointer is proposed as a new global.
- PXI_InitFifo ARM9 handshake, callback registration and IRQ setup match the SDK production branch. PXIi_HandlerRecvFifoNotEmpty decodes the same tag/error/data fields and replies to missing callbacks with the error bit set.
- FSi_ReadRomCallback passes archive, destination, position and length to the existing seven-argument CARD read core as DMA, source, destination, length, done callback, archive argument, async=true. FSi_OnRomReadDone checks the zero-argument card pull-out predicate and forwards the mapped FSResult to FS_NotifyArchiveAsyncEnd; the local caller declaration supplies an ignored argument to that predicate.

## Per-symbol evidence

### func_0200169c → MTX_RotZ43_

Destination/sine/cosine Thumb assembly writes Z rotation with zero translation, exactly matching SDK fx_mtx43.c.

- Local body: `src/main/func_0200169c.s`.
- SDK implementation: [MTX_RotZ43_](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx43.c#L147).
- Caller/installation: `src/main/func_020e91e8.c:293`: `func_0200169c(&mc0, data_02114774[idx * 2], c1);`.

### func_020016b8 → MTX_Inverse43

Source/destination helper rejects singular matrices and inverts the 3x3 basis plus affine translation with alias protection.

- Local body: `src/main/func_020016b8.c`.
- SDK implementation: [MTX_Inverse43](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx43.c#L175).
- Caller/installation: `src/main/func_02043f20.c:11`: `func_020016b8(m, m);`.

### func_02001d18 → MTX_MultVec43

Vector/matrix/output helper applies the fixed-point 4x3 transform including translation, matching SDK parameter order.

- Local body: `src/main/func_02001d18.c`.
- SDK implementation: [MTX_MultVec43](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx43.c#L319).
- Caller/installation: `src/main/func_02043fe4.c:30`: `func_02001d18(&v, &mat, &d);`.

### func_02001eec → MTX_Copy44To43_

Source/destination assembly copies four 12-byte rows while skipping each source fourth component exactly as SDK fx_mtx44.c.

- Local body: `src/main/func_02001eec.s`.
- SDK implementation: [MTX_Copy44To43_](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx44.c#L42).
- Caller/installation: `src/main/func_0203c3dc.c:35`: `func_02001eec(buf, p);`.
- Caller/installation: `src/main/func_020b2dc0.c:103`: `func_02001eec(buf, &data_02130f58);`.

### func_0200280c → MTX_PerspectiveW

Sine/cosine/aspect/near/far/W-scale/output parameters construct the SDK scaled perspective matrix and hardware division sequence.

- Local body: `src/main/func_0200280c.c`.
- SDK implementation: [MTX_PerspectiveW](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fx/src/fx_mtx44.c#L416).
- Caller/installation: `src/main/func_020051e0.c:12`: `func_0200280c(a, b, c, d, e, f, buf);`.

### func_02008fb4 → MI_DmaFill16

Channel/destination/data/size helper programs fixed-source 16-bit DMA and waits until completion.

- Local body: `src/main/func_02008fb4.c`.
- SDK implementation: [MI_DmaFill16](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/mi/src/mi_dma.c#L146).
- Caller/installation: `src/itcm/func_01ff9394.c:12`: `func_02008fb4(GXi_DmaId, r + b, 0, c);`.

### func_020090a0 → MI_DmaFill32Async

Six arguments install an optional callback and start fixed-source 32-bit DMA, invoking the callback immediately for zero length.

- Local body: `src/main/func_020090a0.c`.
- SDK implementation: [MI_DmaFill32Async](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/mi/src/mi_dma.c#L211).
- Caller/installation: `src/main/func_02004ffc.c:12`: `func_020090a0(GXi_DmaId, 0x4000330, 0, 0x10, 0, 0);`.

### func_020092e0 → MIi_CheckAnotherAutoDMA

Channel/timing helper rejects conflicting active automatic DMA timings while permitting HBlank/VBlank coexistence.

- Local body: `src/main/func_020092e0.c`.
- SDK implementation: [MIi_CheckAnotherAutoDMA](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/mi/src/mi_dma.c#L414).
- Caller/installation: `src/main/func_020099d8.c:7`: `func_020092e0(ch, -1);`.

### func_020094b4 → MIi_CpuCopyFast

Source/destination/size assembly copies 32-byte groups then remaining words, matching the SDK compiler-workaround implementation.

- Local body: `src/main/func_020094b4.s`.
- SDK implementation: [MIi_CpuCopyFast](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/mi/src/mi_memory.c#L261).
- Caller/installation: `src/main/func_02020288.c:129`: `func_020094b4(r8, r4, 0x800);`.
- Caller/installation: `src/main/func_02020288.c:130`: `func_020094b4(r9, r5, 0x800);`.

### func_0200950c → MI_Copy32B

Source/destination assembly copies 12+12+8 bytes with incrementing pointers, exactly matching SDK mi_memory.c.

- Local body: `src/main/func_0200950c.s`.
- SDK implementation: [MI_Copy32B](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/mi/src/mi_memory.c#L317).
- Caller/installation: `src/main/func_02004fa8.c:7`: `func_0200950c(p, 0x4000360);`.

### func_020097d0 → MI_SwapWord

Value/destination assembly performs SWP and returns the previous word, exactly matching SDK mi_swap.c.

- Local body: `src/main/func_020097d0.s`.
- SDK implementation: [MI_SwapWord](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/mi/src/mi_swap.c#L6).
- Caller/installation: `src/main/func_020069e0.c:19`: `r = func_020097d0(a, s);`.

### func_02009874 → MI_UncompressHuffman

Source/destination assembly traverses Nintendo Huffman trees and packs decoded symbols into words, exactly matching SDK mi_uncompress.c.

- Local body: `src/main/func_02009874.s`.
- SDK implementation: [MI_UncompressHuffman](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/mi/src/mi_uncompress.c#L319).
- Caller/installation: `src/main/func_0201f850.c:86`: `func_02009874(e->f1c, e->f10);`.
- Caller/installation: `src/main/func_0201f850.c:98`: `func_02009874(e->f1c, e->f10);`.

### func_0200ab20 → PXI_Init

No-argument public initialization wrapper calls the verified FIFO initializer, matching SDK pxi_init.c.

- Local body: `src/main/func_0200ab20.c`.
- SDK implementation: [PXI_Init](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/pxi/src/pxi_init.c#L12).
- Caller/installation: `src/ov013/func_ov013_02135ddc.c:68`: `func_0200ab20();`.
- Caller/installation: `src/main/func_02010630.c:7`: `func_0200ab20();`.
- Caller/installation: `src/main/func_02010ba4.c:20`: `func_0200ab20();`.

### func_0200ab2c → PXI_InitFifo

No-argument initializer resets callback/checker state, enables receive IRQ and performs the ARM9 IPC synchronization handshake.

- Local body: `src/main/func_0200ab2c.c`.
- SDK implementation: [PXI_InitFifo](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/pxi/src/pxi_fifo.c#L9).
- Caller/installation: `src/main/func_0200ab20.c:3`: `void func_0200ab20(void) { func_0200ab2c(); }`.

### func_0200ad24 → PXIi_HandlerRecvFifoNotEmpty

No-argument IRQ handler drains tagged FIFO packets, calls registered callbacks and returns unhandled packets with the error bit set.

- Local body: `src/main/func_0200ad24.c`.
- SDK implementation: [PXIi_HandlerRecvFifoNotEmpty](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/pxi/src/pxi_fifo.c#L180).
- Caller/installation: `src/main/PMi_WaitBusy.c:21`: `func_0200ad24();`.
- Caller/installation: `src/main/func_0200ab2c.c:24`: `OS_SetIrqFunction(0x40000, func_0200ad24);`.

### func_0200b028 → FSi_StrNICmp

Two byte strings and a length are compared after ASCII case folding exactly as SDK fs_command_default.c.

- Local body: `src/main/func_0200b028.c`.
- SDK implementation: [FSi_StrNICmp](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_command_default.c#L33).
- Caller/installation: `src/main/func_0200b388.c:52`: `if (func_0200b028(path, d.name, n) == 0) break;`.

### func_0200b16c → FSi_ReadFileCommand

One file argument advances its cursor and invokes the archive read callback with archive/destination/old-position/length.

- Local body: `src/main/func_0200b16c.c`.
- SDK implementation: [FSi_ReadFileCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_command_default.c#L96).
- Indirect caller: ROM table 0x021193bc and `src/main/FSi_TranslateCommand.c`, with file handle argument; exact slot described above.

### func_0200b198 → FSi_WriteFileCommand

One file argument advances its cursor and invokes the archive write callback with archive/source/old-position/length.

- Local body: `src/main/func_0200b198.c`.
- SDK implementation: [FSi_WriteFileCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_command_default.c#L107).
- Indirect caller: ROM table 0x021193bc and `src/main/FSi_TranslateCommand.c`, with file handle argument; exact slot described above.

### func_0200b1c4 → FSi_SeekDirCommand

One directory handle reads its eight-byte FNT entry and initializes directory position, file index and parent ID.

- Local body: `src/main/func_0200b1c4.c`.
- SDK implementation: [FSi_SeekDirCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_command_default.c#L118).
- Indirect caller: ROM table 0x021193bc and `src/main/FSi_TranslateCommand.c`, with file handle argument; exact slot described above.

### func_0200b25c → FSi_ReadDirCommand

One directory handle reads name/type bytes, optionally copies the name, resolves file/directory ID and advances FNT position.

- Local body: `src/main/func_0200b25c.c`.
- SDK implementation: [FSi_ReadDirCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_command_default.c#L144).
- Indirect caller: ROM table 0x021193bc and `src/main/FSi_TranslateCommand.c`, with file handle argument; exact slot described above.

### func_0200b918 → FSi_OpenFileFastCommand

One file handle resolves its ID through an eight-byte FAT entry, then translates OPENFILEDIRECT.

- Local body: `src/main/func_0200b918.c`.
- SDK implementation: [FSi_OpenFileFastCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_command_default.c#L428).
- Indirect caller: ROM table 0x021193bc and `src/main/FSi_TranslateCommand.c`, with file handle argument; exact slot described above.

### func_0200b998 → FSi_OpenFileDirectCommand

One file handle copies requested top/bottom/index into its file properties and initializes the cursor.

- Local body: `src/main/func_0200b998.c`.
- SDK implementation: [FSi_OpenFileDirectCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_command_default.c#L459).
- Indirect caller: ROM table 0x021193bc and `src/main/FSi_TranslateCommand.c`, with file handle argument; exact slot described above.

### func_0200b9c0 → FSi_CloseFileCommand

The ROM default-handler table installs this success-returning stub specifically at CLOSEFILE index 8, matching SDK handler/signature.

- Local body: `src/main/func_0200b9c0.c`.
- SDK implementation: [FSi_CloseFileCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_command_default.c#L469).
- Indirect caller: ROM table 0x021193bc and `src/main/FSi_TranslateCommand.c`, with file handle argument; exact slot described above.

### func_0200b9c8 → FSi_GetPackedName

Name/length helper lowercases and packs up to three archive-name bytes exactly as SDK fs_archive.c.

- Local body: `src/main/func_0200b9c8.c`.
- SDK implementation: [FSi_GetPackedName](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c#L14).
- Caller/installation: `src/main/func_0200bf58.c:50`: `o->f0 = func_0200b9c8(a, b);`.
- Caller/installation: `src/main/func_0200bf18.c:9`: `u32 key = func_0200b9c8(a, b);`.

### func_0200ba20 → FSi_ReadMemCallback

Archive/destination/position/length callback copies from archive base plus position into destination and returns success.

- Local body: `src/main/func_0200ba20.c`.
- SDK implementation: [FSi_ReadMemCallback](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c#L36).
- Caller/installation: `src/main/func_0200c00c.c:20`: `o->f48 = f ? (u32)f : (u32)func_0200ba20;`.

### func_0200ba3c → FSi_WriteMemCallback

Archive/source/position/length callback copies from source into archive base plus position and returns success.

- Local body: `src/main/func_0200ba3c.c`.
- SDK implementation: [FSi_WriteMemCallback](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c#L42).
- Caller/installation: `src/main/func_0200c00c.c:21`: `o->f4c = g ? (u32)g : (u32)func_0200ba3c;`.

### func_0200bd04 → FSi_ExecuteSyncCommand

One file argument translates and releases its command, starts the next queued async command and returns file success.

- Local body: `src/main/func_0200bd04.c`.
- SDK implementation: [FSi_ExecuteSyncCommand](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_archive.c#L148).
- Caller/installation: `src/main/FSi_SendCommand.c:74`: `return func_0200bd04(o);`.
- Caller/installation: `src/main/func_0200c4ac.c:47`: `return func_0200bd04(o);`.

### func_0200c5e8 → FSi_OnRomReadDone

Archive completion callback reports filesystem error only when the card pull-out predicate is true, matching SDK fs_rom.c.

- Local body: `src/main/func_0200c5e8.c`.
- SDK implementation: [FSi_OnRomReadDone](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c#L17).
- Caller/installation: `src/main/func_0200c60c.c:9`: `func_020102e4(data_0212095c[1], c, b, d, (u32)func_0200c5e8, a, 1);`.

### func_0200c60c → FSi_ReadRomCallback

Archive/destination/ROM-position/length callback starts asynchronous card read using the default DMA and completion callback, returning async status.

- Local body: `src/main/func_0200c60c.c`.
- SDK implementation: [FSi_ReadRomCallback](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c#L23).
- Caller/installation: `src/main/func_0200c6d8.c:56`: `func_0200c60c, func_0200c654);`.

### func_0200c6d8 → FSi_InitRom

Default-DMA initializer allocates the card lock, initializes/registers the ROM archive and attaches ROM FAT/FNT callbacks from header regions.

- Local body: `src/main/func_0200c6d8.c`.
- SDK implementation: [FSi_InitRom](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_rom.c#L74).
- Caller/installation: `src/main/func_0200c120.c:10`: `func_0200c6d8(a);`.

### func_02004334 → GX_ResetBankForBGExtPltt

No-argument reset uses the bgExtPltt member proved by SDK GX_VRAMCnt_ layout; clears 0x40000000 main palette enable, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_02004334.c`.
- SDK implementation: [GX_ResetBankForBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1148).
- Caller/installation: `src/main/func_02005be0.c:7`: `s32 v = func_02004334();`.

### func_02004358 → GX_ResetBankForOBJExtPltt

No-argument reset uses the objExtPltt member proved by SDK GX_VRAMCnt_ layout; clears 0x80000000 main palette enable, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_02004358.c`.
- SDK implementation: [GX_ResetBankForOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1159).
- Caller/installation: `src/main/func_02005d38.c:7`: `s32 v = func_02004358();`.

### func_0200437c → GX_ResetBankForTex

No-argument reset uses the tex member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_0200437c.c`.
- SDK implementation: [GX_ResetBankForTex](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1170).
- Caller/installation: `src/main/func_02005fa8.c:11`: `u32 i = func_0200437c();`.

### func_02004390 → GX_ResetBankForTexPltt

No-argument reset uses the texPltt member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_02004390.c`.
- SDK implementation: [GX_ResetBankForTexPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1180).
- Caller/installation: `src/main/func_02006190.c:9`: `s32 v = func_02004390();`.

### func_020043a4 → GX_ResetBankForClearImage

No-argument reset uses the clrImg member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_020043a4.c`.
- SDK implementation: [GX_ResetBankForClearImage](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1190).
- Caller/installation: `src/main/func_02006274.c:8`: `u32 m = func_020043a4();`.

### func_020043b8 → GX_ResetBankForSubBG

No-argument reset uses the sub_bg member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_020043b8.c`.
- SDK implementation: [GX_ResetBankForSubBG](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1210).
- Caller/installation: `src/main/func_021013f4.c:16`: `func_020043b8();`.

### func_020043cc → GX_ResetBankForSubOBJ

No-argument reset uses the sub_obj member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_020043cc.c`.
- SDK implementation: [GX_ResetBankForSubOBJ](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1220).
- Caller/installation: `src/main/func_021013f4.c:19`: `func_020043cc();`.

### func_020043e0 → GX_ResetBankForSubBGExtPltt

No-argument reset uses the sub_bgExtPltt member proved by SDK GX_VRAMCnt_ layout; clears 0x40000000 sub palette enable, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_020043e0.c`.
- SDK implementation: [GX_ResetBankForSubBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1230).
- Caller/installation: `src/main/func_02005e30.c:6`: `data_0211e900 = func_020043e0();`.

### func_02004408 → GX_ResetBankForSubOBJExtPltt

No-argument reset uses the sub_objExtPltt member proved by SDK GX_VRAMCnt_ layout; clears 0x80000000 sub palette enable, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_02004408.c`.
- SDK implementation: [GX_ResetBankForSubOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1241).
- Caller/installation: `src/main/func_02005eec.c:7`: `data_0211e900.f18 = func_02004408();`.

### func_02004510 → GX_DisableBankForBG

No-argument disable uses the bg member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_02004510.c`.
- SDK implementation: [GX_DisableBankForBG](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1296).
- Caller/installation: `src/main/func_0202107c.c:18`: `func_02004510();`.

### func_02004524 → GX_DisableBankForOBJ

No-argument disable uses the obj member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_02004524.c`.
- SDK implementation: [GX_DisableBankForOBJ](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1306).
- Caller/installation: `src/main/func_0202107c.c:19`: `func_02004524();`.

### func_02004538 → GX_DisableBankForBGExtPltt

No-argument disable uses the bgExtPltt member proved by SDK GX_VRAMCnt_ layout; clears 0x40000000 main palette enable, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_02004538.c`.
- SDK implementation: [GX_DisableBankForBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1316).
- Caller/installation: `src/main/func_0202107c.c:20`: `func_02004538();`.

### func_0200455c → GX_DisableBankForOBJExtPltt

No-argument disable uses the objExtPltt member proved by SDK GX_VRAMCnt_ layout; clears 0x80000000 main palette enable, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_0200455c.c`.
- SDK implementation: [GX_DisableBankForOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1327).
- Caller/installation: `src/main/func_0202107c.c:21`: `func_0200455c();`.

### func_02004580 → GX_DisableBankForTex

No-argument disable uses the tex member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_02004580.c`.
- SDK implementation: [GX_DisableBankForTex](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1338).
- Caller/installation: `src/main/func_0202107c.c:22`: `func_02004580();`.

### func_02004594 → GX_DisableBankForTexPltt

No-argument disable uses the texPltt member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_02004594.c`.
- SDK implementation: [GX_DisableBankForTexPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1348).
- Caller/installation: `src/main/func_0202107c.c:23`: `func_02004594();`.

### func_020045a8 → GX_DisableBankForClearImage

No-argument disable uses the clrImg member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_020045a8.c`.
- SDK implementation: [GX_DisableBankForClearImage](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1358).
- Caller/installation: `src/main/func_0202107c.c:24`: `func_020045a8();`.

### func_020045d0 → GX_DisableBankForSubBG

No-argument disable uses the sub_bg member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_020045d0.c`.
- SDK implementation: [GX_DisableBankForSubBG](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1388).
- Caller/installation: `src/main/func_0202107c.c:25`: `func_020045d0();`.

### func_020045e4 → GX_DisableBankForSubOBJ

No-argument disable uses the sub_obj member proved by SDK GX_VRAMCnt_ layout, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_020045e4.c`.
- SDK implementation: [GX_DisableBankForSubOBJ](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1398).
- Caller/installation: `src/main/func_0202107c.c:26`: `func_020045e4();`.

### func_020045f8 → GX_DisableBankForSubBGExtPltt

No-argument disable uses the sub_bgExtPltt member proved by SDK GX_VRAMCnt_ layout; clears 0x40000000 sub palette enable, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_020045f8.c`.
- SDK implementation: [GX_DisableBankForSubBGExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1408).
- Caller/installation: `src/main/func_0202107c.c:27`: `func_020045f8();`.

### func_02004620 → GX_DisableBankForSubOBJExtPltt

No-argument disable uses the sub_objExtPltt member proved by SDK GX_VRAMCnt_ layout; clears 0x80000000 sub palette enable, matching SDK gx_vramcnt.c.

- Local body: `src/main/func_02004620.c`.
- SDK implementation: [GX_DisableBankForSubOBJExtPltt](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_vramcnt.c#L1419).
- Caller/installation: `src/main/func_0202107c.c:28`: `func_02004620();`.

### func_02003630 → GX_InitGXState

No-argument initializer clears all 13 GX VRAM state fields and the A-I bank controls exactly as SDK gxstate.c.

- Local body: `src/main/func_02003630.c`.
- SDK implementation: [GX_InitGXState](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gxstate.c#L10).
- Caller/installation: `src/main/func_0200334c.c:20`: `func_02003630();`.

### func_02004648 → G2_GetBG0ScrPtr

No-argument getter combines main BG0 screen-base bits, main display screen offset and 0x06000000 exactly as SDK gx_bgcnt.c.

- Local body: `src/main/func_02004648.c`.
- SDK implementation: [G2_GetBG0ScrPtr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_bgcnt.c#L16).
- Caller/installation: `src/main/func_020055e0.c:8`: `u32 base = func_02004648();`.

### func_0200469c → G2_GetBG1ScrPtr

No-argument getter combines main BG1 screen-base bits, main display screen offset and 0x06000000 exactly as SDK gx_bgcnt.c.

- Local body: `src/main/func_0200469c.c`.
- SDK implementation: [G2_GetBG1ScrPtr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_bgcnt.c#L32).
- Caller/installation: `src/main/func_020056a0.c:8`: `u32 base = func_0200469c();`.

### func_020046d0 → G2S_GetBG1ScrPtr

No-argument getter reads sub BG1 screen-base bits and returns the corresponding offset from 0x06200000.

- Local body: `src/main/func_020046d0.c`.
- SDK implementation: [G2S_GetBG1ScrPtr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_bgcnt.c#L40).
- Caller/installation: `src/main/func_02005700.c:8`: `u32 base = func_020046d0();`.
- Caller/installation: `src/main/func_021025a8.c:21`: `r = func_020046d0();`.

### func_020046f0 → G2_GetBG2ScrPtr

No-argument main BG2 screen getter handles tiled, extended bitmap and large-bitmap modes exactly as SDK gx_bgcnt.c.

- Local body: `src/main/func_020046f0.c`.
- SDK implementation: [G2_GetBG2ScrPtr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_bgcnt.c#L50).
- Caller/installation: `src/main/func_02005760.c:8`: `u32 base = func_020046f0();`.

### func_020047e8 → G2_GetBG3ScrPtr

No-argument main BG3 screen getter switches tiled/bitmap address scaling by BG mode and rejects unsupported mode 6.

- Local body: `src/main/func_020047e8.c`.
- SDK implementation: [G2_GetBG3ScrPtr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_bgcnt.c#L117).
- Caller/installation: `src/itcm/func_01ff9394.c:10`: `u32 r = func_020047e8();`.
- Caller/installation: `src/main/func_02005820.c:8`: `u32 base = func_020047e8();`.

### func_020048e0 → G2_GetBG0CharPtr

No-argument main BG0 character getter combines display character offset with 16-KiB character-base blocks.

- Local body: `src/main/func_020048e0.c`.
- SDK implementation: [G2_GetBG0CharPtr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_bgcnt.c#L182).
- Caller/installation: `src/main/func_020058e0.c:8`: `u32 base = func_020048e0();`.

### func_02004934 → G2_GetBG1CharPtr

No-argument main BG1 character getter combines display character offset with 16-KiB character-base blocks.

- Local body: `src/main/func_02004934.c`.
- SDK implementation: [G2_GetBG1CharPtr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_bgcnt.c#L194).
- Caller/installation: `src/main/func_020059a0.c:8`: `u32 base = func_02004934();`.

### func_02004968 → G2S_GetBG1CharPtr

No-argument sub BG1 character getter reads character-base bits and returns the corresponding 16-KiB block from sub BG VRAM.

- Local body: `src/main/func_02004968.c`.
- SDK implementation: [G2S_GetBG1CharPtr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_bgcnt.c#L200).
- Caller/installation: `src/main/func_02005a00.c:8`: `u32 base = func_02004968();`.
- Caller/installation: `src/main/func_020a22e8.c:12`: `case 1: r = off + data_0212f0dc[k].a + func_02004968(); break;`.

### func_02004988 → G2_GetBG2CharPtr

No-argument main BG2 character getter returns null for bitmap mode and otherwise combines character offset and block index.

- Local body: `src/main/func_02004988.c`.
- SDK implementation: [G2_GetBG2CharPtr](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/gx/src/gx_bgcnt.c#L206).
- Caller/installation: `src/main/func_02005a60.c:8`: `u32 base = func_02004988();`.


# Resource / constant data naming pass 2

60 individually curated proposals: 58 strings and two pointer arrays. No source/configuration changes.

SCAN: configured data labels and matching callers were read. Assumptions needing verification were string type/boundary, indirect filename-table membership, and operation-specific purpose. VERIFY: every proposal uses `tools.match.load_symbols`, decoded `module_image` bytes, boundaries before next configured symbol, plus actual source consumer and helper chain. Both pointer arrays exactly fill their configured label-to-next-label spans, and every element matches a load relocation.

Common file proof: `FileEntry_Open` -> `FileEntry_Alloc` -> `func_0201fa3c` treats path as string for strlen/resource directory lookup. `func_02049018` opens path and returns file/size; `func_02049090` allocates/starts/waits/closes; `func_020490e8` wraps it. `func_02049168` queues a path with callback; task `func_02049120` loads that path and invokes callback on result. All bodies were read.

World-map/auction direct paths use `FileEntry_OpenAndRead`, which allocates and starts read. `func_020a4120` explicitly uses its third argument as a texture name in `UiTexture_FindByName`/creation; this establishes the second pointer-array role. The first array provides filenames to `func_ov004_021369a4` for path formatting and FileEntry_Open, requested for all IDs 0..7 by `func_ov004_02136d70`.

Opaque file acronyms/identifiers remain opaque: SLoca, Wolrd, Kakusi, Ss, Sbn, Na, CG/SST, Sp, Mburst, Spa, Cride, Abt, Low. Filename-derived numeric suffixes are resource identities, never address or field-offset names.

## data_ov003_0213ef20 → gWorldMapSSelectPalettePath

- Address: `0x0213ef20` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[22].
- Verified decoded bytes: `worldmap/s_select.plt`.
- Consumer: `src/ov003/WorldMap_Init.c:221`; FileEntry_OpenAndRead opens s_select.plt; returned bytes are later passed to func_020a3828 for world-map texture palette registration.
- Evidence statements: line 221 `h0 = FileEntry_OpenAndRead(data_ov003_0213ef20, 6);`.

## data_ov003_0213ef38 → gWorldMapS01PalettePath

- Address: `0x0213ef38` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[18].
- Verified decoded bytes: `worldmap/s_01.plt`.
- Consumer: `src/ov003/WorldMap_Init.c:222`; FileEntry_OpenAndRead opens s_01.plt; returned bytes are later passed to func_020a3828 for world-map texture palette registration.
- Evidence statements: line 222 `h1 = FileEntry_OpenAndRead(data_ov003_0213ef38, 6);`.

## data_ov003_0213ef4c → gWorldMapSLocaPalettePath

- Address: `0x0213ef4c` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20].
- Verified decoded bytes: `worldmap/s_loca.plt`.
- Consumer: `src/ov003/WorldMap_Init.c:223`; FileEntry_OpenAndRead opens s_loca.plt; returned bytes are later passed to func_020a3828 for world-map texture palette registration.
- Evidence statements: line 223 `h2 = FileEntry_OpenAndRead(data_ov003_0213ef4c, 6);`.

## data_ov003_0213ef60 → gWorldMapWolrdBackPalettePath

- Address: `0x0213ef60` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[24].
- Verified decoded bytes: `worldmap/Wolrd_back.plt`.
- Consumer: `src/ov003/WorldMap_Init.c:224`; FileEntry_OpenAndRead opens Wolrd_back.plt and registers it against stored world-map background texture.
- Evidence statements: line 224 `h3 = FileEntry_OpenAndRead(data_ov003_0213ef60, 6);`.

## data_ov003_0213ef78 → gWorldMapWolrdBack2PalettePath

- Address: `0x0213ef78` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[26].
- Verified decoded bytes: `worldmap/Wolrd_back_2.plt`.
- Consumer: `src/ov003/WorldMap_Init.c:225`; FileEntry_OpenAndRead opens Wolrd_back_2.plt and stores its loaded buffer in world-map state.
- Evidence statements: line 225 `h4 = FileEntry_OpenAndRead(data_ov003_0213ef78, 6);`.

## data_ov003_0213ef94 → gWorldMapWorldMiniPath

- Address: `0x0213ef94` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[24].
- Verified decoded bytes: `worldmap/world_mini.bin`.
- Consumer: `src/ov003/WorldMap_Init.c:226`; FileEntry_OpenAndRead opens world_mini.bin and stores its loaded buffer in world-map state.
- Evidence statements: line 226 `h5 = FileEntry_OpenAndRead(data_ov003_0213ef94, 6);`.

## data_ov003_0213efac → gWorldMapWorldPath

- Address: `0x0213efac` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[19].
- Verified decoded bytes: `worldmap/World.bin`.
- Consumer: `src/ov003/WorldMap_Init.c:227`; FileEntry_OpenAndRead opens World.bin; loaded data is interpreted as header plus x/y point pairs.
- Evidence statements: line 227 `h6 = FileEntry_OpenAndRead(data_ov003_0213efac, 6);`.

## data_ov003_0213efc0 → gWorldMapShipLinePath

- Address: `0x0213efc0` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[23].
- Verified decoded bytes: `worldmap/ship_line.bin`.
- Consumer: `src/ov003/WorldMap_Init.c:229`; FileEntry_OpenAndRead conditionally opens ship_line.bin and stores its loaded buffer.
- Evidence statements: line 229 `h7 = FileEntry_OpenAndRead(data_ov003_0213efc0, 6);`.

## data_ov003_0213efd8 → gWorldMapAirLine2TexturePath

- Address: `0x0213efd8` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[24].
- Verified decoded bytes: `worldmap/Air_Line_2.tex`.
- Consumer: `src/ov003/WorldMap_Init.c:231`; FileEntry_OpenAndRead when saved world-map ID is 9 opens Air_Line_2.tex; parsed image supplies dimensions, pixel data and palette.
- Evidence statements: line 231 `h8 = FileEntry_OpenAndRead(data_ov003_0213efd8, 6);`.

## data_ov003_0213eff0 → gWorldMapAirLine1TexturePath

- Address: `0x0213eff0` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[24].
- Verified decoded bytes: `worldmap/Air_Line_1.tex`.
- Consumer: `src/ov003/WorldMap_Init.c:233`; FileEntry_OpenAndRead for other world-map IDs opens Air_Line_1.tex; parsed image supplies dimensions, pixel data and palette.
- Evidence statements: line 233 `h8 = FileEntry_OpenAndRead(data_ov003_0213eff0, 6);`.

## data_ov003_0213f014 → gWorldMapKakusiNodePathFmt

- Address: `0x0213f014` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[29].
- Verified decoded bytes: `worldmap/kakusi/node%03d.bin`.
- Consumer: `src/ov003/func_ov003_02138ecc.c:32`; sprintf substitutes node index; FileEntry_OpenAndRead loads image with x/y/width/height; pixel rows are copied into destination map image.
- Evidence statements: line 32 `sprintf(buf, data_ov003_0213f014, start);`.

## data_ov003_0213f034 → gWorldMapTexturePathFmt

- Address: `0x0213f034` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[18].
- Verified decoded bytes: `worldmap/%02d.tex`.
- Consumer: `src/ov003/func_ov003_02138fec.c:166`; sprintf substitutes saved world-map ID; FileEntry_Open/GetSize/StartRead loads texture subsequently parsed as dimensions, image pixels and palette.
- Evidence statements: line 166 `sprintf(buf, data_ov003_0213f034, GP(s16, 0x100));`.

## data_ov003_0213f048 → gWorldMapAreaPathFmt

- Address: `0x0213f048` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[26].
- Verified decoded bytes: `worldmap/AREA_%02d_%s.bin`.
- Consumer: `src/ov003/func_ov003_02138fec.c:173`; sprintf substitutes world-map ID and suffix pointer; FileEntry_Open/StartRead loads count and x/y point pairs for node placement.
- Evidence statements: line 173 `sprintf(buf, data_ov003_0213f048, GP(s16, 0x100), data_ov003_0213edb8[GP(s16, 0x100)]);`.

## data_ov003_0213f064 → gWorldMapNodeGraPath

- Address: `0x0213f064` in `ov003`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[22].
- Verified decoded bytes: `worldmap/node_gra.bin`.
- Consumer: `src/ov003/func_ov003_02138fec.c:182`; FileEntry_Open and func_0201ff84 read selected contiguous node_gra records using start/end node indexes.
- Evidence statements: line 182 `h3 = FileEntry_Open(data_ov003_0213f064);`.

## data_ov004_0213de18 → gAuctionTipTextureFileName

- Address: `0x0213de18` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[12].
- Verified decoded bytes: `Auc_Tip.tex`.
- Consumer: `src/ov004/func_ov004_021369a4.c:2`; resource filename pointer at data_ov004_0213dec4[0]; caller 02136d70 requests resource IDs 0 through 7; loader formats auction path and FileEntry_Open/StartRead loads actual file.
- Evidence statements: line 2 `extern const char *data_ov004_0213dec4[];`; line 18 `OS_SPrintf(buf, data_ov004_0213df00, func_0201d65c(), data_ov004_0213dec4[id]);`; line 20 `OS_SPrintf(buf, data_ov004_0213df10, data_ov004_0213dec4[id]);`.

## data_ov004_0213de24 → gAuctionTip2TextureFileName

- Address: `0x0213de24` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[14].
- Verified decoded bytes: `Auc_Tip_2.tex`.
- Consumer: `src/ov004/func_ov004_021369a4.c:2`; resource filename pointer at data_ov004_0213dec4[1]; caller 02136d70 requests resource IDs 0 through 7; loader formats auction path and FileEntry_Open/StartRead loads actual file.
- Evidence statements: line 2 `extern const char *data_ov004_0213dec4[];`; line 18 `OS_SPrintf(buf, data_ov004_0213df00, func_0201d65c(), data_ov004_0213dec4[id]);`; line 20 `OS_SPrintf(buf, data_ov004_0213df10, data_ov004_0213dec4[id]);`.

## data_ov004_0213de34 → gAuctionMainSbnFileName

- Address: `0x0213de34` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[16].
- Verified decoded bytes: `AuctionMain.sbn`.
- Consumer: `src/ov004/func_ov004_021369a4.c:2`; resource filename pointer at data_ov004_0213dec4[2]; caller 02136d70 requests resource IDs 0 through 7; loader formats auction path and FileEntry_Open/StartRead loads actual file.
- Evidence statements: line 2 `extern const char *data_ov004_0213dec4[];`; line 18 `OS_SPrintf(buf, data_ov004_0213df00, func_0201d65c(), data_ov004_0213dec4[id]);`; line 20 `OS_SPrintf(buf, data_ov004_0213df10, data_ov004_0213dec4[id]);`.

## data_ov004_0213de44 → gAuctionPointSignTextureFileName

- Address: `0x0213de44` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[18].
- Verified decoded bytes: `Auc_pointsign.tex`.
- Consumer: `src/ov004/func_ov004_021369a4.c:2`; resource filename pointer at data_ov004_0213dec4[3]; caller 02136d70 requests resource IDs 0 through 7; loader formats auction path and FileEntry_Open/StartRead loads actual file.
- Evidence statements: line 2 `extern const char *data_ov004_0213dec4[];`; line 18 `OS_SPrintf(buf, data_ov004_0213df00, func_0201d65c(), data_ov004_0213dec4[id]);`; line 20 `OS_SPrintf(buf, data_ov004_0213df10, data_ov004_0213dec4[id]);`.

## data_ov004_0213de58 → gAuctionFigureTextureFileName

- Address: `0x0213de58` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[15].
- Verified decoded bytes: `Auc_figure.tex`.
- Consumer: `src/ov004/func_ov004_021369a4.c:2`; resource filename pointer at data_ov004_0213dec4[4]; caller 02136d70 requests resource IDs 0 through 7; loader formats auction path and FileEntry_Open/StartRead loads actual file.
- Evidence statements: line 2 `extern const char *data_ov004_0213dec4[];`; line 18 `OS_SPrintf(buf, data_ov004_0213df00, func_0201d65c(), data_ov004_0213dec4[id]);`; line 20 `OS_SPrintf(buf, data_ov004_0213df10, data_ov004_0213dec4[id]);`.

## data_ov004_0213de68 → gAuctionBetTimingGaugeBarTextureFileName

- Address: `0x0213de68` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[28].
- Verified decoded bytes: `Auc_bet_timingGauge_bar.tex`.
- Consumer: `src/ov004/func_ov004_021369a4.c:2`; resource filename pointer at data_ov004_0213dec4[5]; caller 02136d70 requests resource IDs 0 through 7; loader formats auction path and FileEntry_Open/StartRead loads actual file.
- Evidence statements: line 2 `extern const char *data_ov004_0213dec4[];`; line 18 `OS_SPrintf(buf, data_ov004_0213df00, func_0201d65c(), data_ov004_0213dec4[id]);`; line 20 `OS_SPrintf(buf, data_ov004_0213df10, data_ov004_0213dec4[id]);`.

## data_ov004_0213de84 → gAuctionNextPointIndicationTextureFileName

- Address: `0x0213de84` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[29].
- Verified decoded bytes: `Auc_nextpoint_indication.tex`.
- Consumer: `src/ov004/func_ov004_021369a4.c:2`; resource filename pointer at data_ov004_0213dec4[6]; caller 02136d70 requests resource IDs 0 through 7; loader formats auction path and FileEntry_Open/StartRead loads actual file.
- Evidence statements: line 2 `extern const char *data_ov004_0213dec4[];`; line 18 `OS_SPrintf(buf, data_ov004_0213df00, func_0201d65c(), data_ov004_0213dec4[id]);`; line 20 `OS_SPrintf(buf, data_ov004_0213df10, data_ov004_0213dec4[id]);`.

## data_ov004_0213dea4 → gAuctionNextPointIndication2TextureFileName

- Address: `0x0213dea4` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[31].
- Verified decoded bytes: `Auc_nextpoint_indication_2.tex`.
- Consumer: `src/ov004/func_ov004_021369a4.c:2`; resource filename pointer at data_ov004_0213dec4[7]; caller 02136d70 requests resource IDs 0 through 7; loader formats auction path and FileEntry_Open/StartRead loads actual file.
- Evidence statements: line 2 `extern const char *data_ov004_0213dec4[];`; line 18 `OS_SPrintf(buf, data_ov004_0213df00, func_0201d65c(), data_ov004_0213dec4[id]);`; line 20 `OS_SPrintf(buf, data_ov004_0213df10, data_ov004_0213dec4[id]);`.

## data_ov004_0213dec4 → gAuctionResourceFileNames

- Address: `0x0213dec4` in `ov004`, config kind `data(any)`.
- Decoded type: const char *[8] (32-bit little-endian relocated pointers).
- Pointer elements:
  - [0] `0x0213de18` → `data_ov004_0213de18` → `Auc_Tip.tex`
  - [1] `0x0213de24` → `data_ov004_0213de24` → `Auc_Tip_2.tex`
  - [2] `0x0213de34` → `data_ov004_0213de34` → `AuctionMain.sbn`
  - [3] `0x0213de44` → `data_ov004_0213de44` → `Auc_pointsign.tex`
  - [4] `0x0213de58` → `data_ov004_0213de58` → `Auc_figure.tex`
  - [5] `0x0213de68` → `data_ov004_0213de68` → `Auc_bet_timingGauge_bar.tex`
  - [6] `0x0213de84` → `data_ov004_0213de84` → `Auc_nextpoint_indication.tex`
  - [7] `0x0213dea4` → `data_ov004_0213dea4` → `Auc_nextpoint_indication_2.tex`
- Consumer: `src/ov004/func_ov004_021369a4.c:18`; array of 8 filename pointers indexed by resource ID; loader passes selected string to OS_SPrintf then FileEntry_Open/StartRead; 02136d70 requests all IDs 0 through 7.
- Evidence statements: line 18 `OS_SPrintf(buf, data_ov004_0213df00, func_0201d65c(), data_ov004_0213dec4[id]);`; line 20 `OS_SPrintf(buf, data_ov004_0213df10, data_ov004_0213dec4[id]);`.

## data_ov004_0213dee4 → gAuctionTextureNames

- Address: `0x0213dee4` in `ov004`, config kind `data(any)`.
- Decoded type: const char *[7] (32-bit little-endian relocated pointers).
- Pointer elements:
  - [0] `0x0213df1c` → `data_ov004_0213df1c` → `chip_tex`
  - [1] `0x0213df28` → `data_ov004_0213df28` → `chip2_tex`
  - [2] `0x0213df34` → `data_ov004_0213df34` → `pointsign_tex`
  - [3] `0x0213df44` → `data_ov004_0213df44` → `figure_tex`
  - [4] `0x0213df50` → `data_ov004_0213df50` → `bar_tex`
  - [5] `0x0213df58` → `data_ov004_0213df58` → `fuki_tex`
  - [6] `0x0213df64` → `data_ov004_0213df64` → `fuki_flip_tex`
- Consumer: `src/ov004/func_ov004_02136a60.c:14`; array of 7 texture-name pointers indexed by registration ID; caller 02136d70 passes IDs 0 through 6; selected pointer is name argument of func_020a4120 -> UiTexture_FindByName/texture creation.
- Evidence statements: line 14 `t = data_ov004_0213dee4[idx];`.

## data_ov004_0213df00 → gAuctionLocalizedResourcePathFmt

- Address: `0x0213df00` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[14].
- Verified decoded bytes: `auction/%s/%s`.
- Consumer: `src/ov004/func_ov004_021369a4.c:18`; resource IDs 6/7 substitute current language directory and selected filename; FileEntry_Open/StartRead loads formatted path.
- Evidence statements: line 18 `OS_SPrintf(buf, data_ov004_0213df00, func_0201d65c(), data_ov004_0213dec4[id]);`.

## data_ov004_0213df10 → gAuctionSharedResourcePathFmt

- Address: `0x0213df10` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[11].
- Verified decoded bytes: `auction/%s`.
- Consumer: `src/ov004/func_ov004_021369a4.c:20`; resource IDs outside 6/7 substitute selected filename; FileEntry_Open/StartRead loads formatted path.
- Evidence statements: line 20 `OS_SPrintf(buf, data_ov004_0213df10, data_ov004_0213dec4[id]);`.

## data_ov004_0213e040 → gAuctionSsNotRulePalettePath

- Address: `0x0213e040` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[24].
- Verified decoded bytes: `auction/ss_not_rule.plt`.
- Consumer: `src/ov004/func_ov004_02136d70.c:205`; FileEntry_OpenAndRead loads ss_not_rule.plt; buffer and size stored in auction state; first four palette buffers are passed to func_020a3828.
- Evidence statements: line 205 `s0 = FileEntry_OpenAndRead(data_ov004_0213e040, 6);`.

## data_ov004_0213e058 → gAuctionSsNotRuleSelPalettePath

- Address: `0x0213e058` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[28].
- Verified decoded bytes: `auction/ss_not_rule_sel.plt`.
- Consumer: `src/ov004/func_ov004_02136d70.c:206`; FileEntry_OpenAndRead loads ss_not_rule_sel.plt; buffer and size stored in auction state; first four palette buffers are passed to func_020a3828.
- Evidence statements: line 206 `r11 = FileEntry_OpenAndRead(data_ov004_0213e058, 6);`.

## data_ov004_0213e074 → gAuctionSsRulePalettePath

- Address: `0x0213e074` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20].
- Verified decoded bytes: `auction/ss_rule.plt`.
- Consumer: `src/ov004/func_ov004_02136d70.c:207`; FileEntry_OpenAndRead loads ss_rule.plt; buffer and size stored in auction state; first four palette buffers are passed to func_020a3828.
- Evidence statements: line 207 `v6 = FileEntry_OpenAndRead(data_ov004_0213e074, 6);`.

## data_ov004_0213e088 → gAuctionSsRuleSelPalettePath

- Address: `0x0213e088` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[24].
- Verified decoded bytes: `auction/ss_rule_sel.plt`.
- Consumer: `src/ov004/func_ov004_02136d70.c:208`; FileEntry_OpenAndRead loads ss_rule_sel.plt; buffer and size stored in auction state; first four palette buffers are passed to func_020a3828.
- Evidence statements: line 208 `v7 = FileEntry_OpenAndRead(data_ov004_0213e088, 6);`.

## data_ov004_0213e0a0 → gAuctionGaugePalettePath

- Address: `0x0213e0a0` in `ov004`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[22].
- Verified decoded bytes: `auction/gauge_pal.plt`.
- Consumer: `src/ov004/func_ov004_02136d70.c:209`; FileEntry_OpenAndRead loads gauge_pal.plt; buffer and size stored in auction state.
- Evidence statements: line 209 `r9 = FileEntry_OpenAndRead(data_ov004_0213e0a0, 6);`.

## data_ov005_02138d48 → gAuctionSubBetTimingGaugeBarTexturePath

- Address: `0x02138d48` in `ov005`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[36].
- Verified decoded bytes: `auction/Auc_bet_timingGauge_bar.tex`.
- Consumer: `src/ov005/func_ov005_0213563c.c:89`; FileEntry_OpenAndRead loads full auction texture path; func_ov005_021355c8 creates texture stored in named gAuctionSub state.
- Evidence statements: line 89 `h = FileEntry_OpenAndRead(data_ov005_02138d48, 6);`.

## data_ov006_0213617c → gWorldMapMiniWorldMiniPath

- Address: `0x0213617c` in `ov006`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[29].
- Verified decoded bytes: `worldmap/mini_world_mini.bin`.
- Consumer: `src/ov006/func_ov006_02134eac.c:201`; FileEntry_OpenAndRead loads mini_world_mini.bin; returned buffer stored in scene state and freed by func_ov006_0213593c.
- Evidence statements: line 201 `h0 = FileEntry_OpenAndRead(data_ov006_0213617c, 6);`.

## data_0211c128 → gBattleNaDirCursorPath

- Address: `0x0211c128` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[23].
- Verified decoded bytes: `battle/nadircursor.bin`.
- Consumer: `src/main/func_02047dd8.c:36`; FileEntry_Open/StartRead loads nadircursor.bin; resource header selects graphics/palette sizes and data uploaded with func_0203c210/func_0203c24c.
- Evidence statements: line 36 `r6 = FileEntry_Open(data_0211c128);`.

## data_0211c470 → gNaXLShadowPath

- Address: `0x0211c470` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20].
- Verified decoded bytes: `char/NaXLShadow.bin`.
- Consumer: `src/main/func_020579dc.c:12`; func_020490e8 -> func_02049090 -> func_02049018 opens path, allocates and reads file; local consumer parses resource and applies its data to actor state before freeing loaded bytes.
- Evidence statements: line 12 `u32 r = func_020490e8(data_0211c470, &s4, b, 1);`.

## data_0211c484 → gNaShadowPath

- Address: `0x0211c484` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[18].
- Verified decoded bytes: `char/NaShadow.bin`.
- Consumer: `src/main/func_02057b14.c:12`; func_020490e8 -> func_02049090 -> func_02049018 opens path, allocates and reads file; local consumer parses resource and applies its data to actor state before freeing loaded bytes.
- Evidence statements: line 12 `u32 r = func_020490e8(data_0211c484, &s4, b, 1);`.

## data_0211c498 → gNaSplashPath

- Address: `0x0211c498` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[18].
- Verified decoded bytes: `char/NaSplash.bin`.
- Consumer: `src/main/func_02057ca8.c:13`; func_020490e8 -> func_02049090 -> func_02049018 opens path, allocates and reads file; local consumer parses resource and applies its data to actor state before freeing loaded bytes.
- Evidence statements: line 13 `u32 s8, s4, s0; u32 r = func_020490e8(data_0211c498, &s8, b, 1); u32 x, y; if (c == 0) { func_02057b94(r, &s4, &s0); func_02057c68(o, r, s4, s0); } else { x = o->f->b; y = o->f->c; } func_02057bc8(r, x, y, b); Mem_Free(r);`.

## data_0211c4ac → gBattleSpCalcScriptPath

- Address: `0x0211c4ac` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[24].
- Verified decoded bytes: `battle/calc/sp_calc.sbn`.
- Consumer: `src/main/func_02066934.c:10`; func_020490e8 opens/loads sp_calc.sbn; func_0203a7b8 creates script VM with func_020cceb0 handler.
- Evidence statements: line 10 `t = func_020490e8(data_0211c4ac, &r0, a, 1);`.

## data_0211c734 → gBattleAtProcessPath

- Address: `0x0211c734` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[21].
- Verified decoded bytes: `battle/atprocess.sbn`.
- Consumer: `src/main/func_0206f4f4.c:37`; battle initialization queues path through func_02049168 with func_0206f2c4 consumer; task func_02049120 passes queued path to func_020490e8 -> file open/read, then invokes callback on loaded result.
- Evidence statements: line 37 `func_02049168(l.st, data_0211c734, func_0206f2c4, r4, 0xa9, 0x1000);`.

## data_0211c74c → gBattleNaUnitAnimTablePath

- Address: `0x0211c74c` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[25].
- Verified decoded bytes: `char/NaUnitAnimTable.bin`.
- Consumer: `src/main/func_0206f4f4.c:38`; battle initialization queues path through func_02049168 with func_0206f360 consumer; task func_02049120 passes queued path to func_020490e8 -> file open/read, then invokes callback on loaded result.
- Evidence statements: line 38 `func_02049168(l.st, data_0211c74c, func_0206f360, r4, 0xa9, 0x1000);`.

## data_0211c768 → gBattleNaSplashPath

- Address: `0x0211c768` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[18].
- Verified decoded bytes: `char/NaSplash.bin`.
- Consumer: `src/main/func_0206f4f4.c:39`; battle initialization queues path through func_02049168 with func_0206f388 consumer; task func_02049120 passes queued path to func_020490e8 -> file open/read, then invokes callback on loaded result.
- Evidence statements: line 39 `func_02049168(l.st, data_0211c768, func_0206f388, r4, 0xa9, 0x1000);`.

## data_0211c77c → gBattleNaShadowPath

- Address: `0x0211c77c` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[18].
- Verified decoded bytes: `char/NaShadow.bin`.
- Consumer: `src/main/func_0206f4f4.c:40`; battle initialization queues path through func_02049168 with func_0206f3f4 consumer; task func_02049120 passes queued path to func_020490e8 -> file open/read, then invokes callback on loaded result.
- Evidence statements: line 40 `func_02049168(l.st, data_0211c77c, func_0206f3f4, r4, 0xa9, 0x1000);`.

## data_0211c790 → gBattleNaXLShadowPath

- Address: `0x0211c790` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[20].
- Verified decoded bytes: `char/NaXLShadow.bin`.
- Consumer: `src/main/func_0206f4f4.c:50`; battle initialization queues path through func_02049168 with func_0206f474 consumer; task func_02049120 passes queued path to func_020490e8 -> file open/read, then invokes callback on loaded result.
- Evidence statements: line 50 `func_02049168(l.st, data_0211c790, func_0206f474, r4, 0xa9, 0x1000);`.

## data_0211c8f8 → gBattleMburstScriptPath

- Address: `0x0211c8f8` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[26].
- Verified decoded bytes: `battle/abtanim/mburst.sbn`.
- Consumer: `src/main/func_0207c7a0.c:151`; specific action modes load mburst.sbn then create script VM through func_020490e8 and func_0203a7b8 with func_020da5b8 command handler.
- Evidence statements: line 151 `o->f8 = func_0203a7b8(func_020490e8((void *)data_0211c8f8, &l.x, a0->vt, 1), 0x800, func_020da5b8);`.

## data_0211c914 → gBattleSpaScriptPathFmt

- Address: `0x0211c914` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[28].
- Verified decoded bytes: `battle/abtanim/spa%4.4d.sbn`.
- Consumer: `src/main/func_0207c7a0.c:157`; formats numbered spa resource then loads it and creates script VM through func_020490e8 and func_0203a7b8 with func_020da5b8 command handler.
- Evidence statements: line 157 `OS_SPrintf(l.buf, data_0211c914, k);`.

## data_0211c968 → gBattleCrideOffScriptPath

- Address: `0x0211c968` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[28].
- Verified decoded bytes: `battle/abtanim/crideoff.sbn`.
- Consumer: `src/main/func_02082b24.c:75`; e nonzero branch loads resource via func_020490e8; func_0203a760/func_0203a788 size and initialize script VM, then func_0203a97c runs it with two units and facing angle.
- Evidence statements: line 75 `r7 = func_020490e8(data_0211c968, &sz, r9, 1);`.

## data_0211c984 → gBattleCrideScriptPath

- Address: `0x0211c984` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[25].
- Verified decoded bytes: `battle/abtanim/cride.sbn`.
- Consumer: `src/main/func_02082b24.c:77`; e zero branch loads resource via func_020490e8; func_0203a760/func_0203a788 size and initialize script VM, then func_0203a97c runs it with two units and facing angle.
- Evidence statements: line 77 `r7 = func_020490e8(data_0211c984, &sz, r9, 1);`.

## data_0211db78 → gMapBackgroundPathFmt

- Address: `0x0211db78` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[18].
- Verified decoded bytes: `map/background/%s`.
- Consumer: `src/main/func_020d3d48.c:8`; OS_SPrintf substitutes supplied resource filename; func_0208f87c -> func_0208acf4 -> FileEntry_Open/StartRead loads resulting background path.
- Evidence statements: line 8 `OS_SPrintf(buf, data_0211db78, a);`.

## data_0211db8c → gWeatherDstFileNameFmt

- Address: `0x0211db8c` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[21].
- Verified decoded bytes: `Weather_%02d_dst.bin`.
- Consumer: `src/main/func_020d3f10.c:106`; weather command case 1 formats resource ID then passes filename to func_020d3d48, which prefixes map/background/ and starts file read.
- Evidence statements: line 106 `OS_SPrintf(buf, data_0211db8c, id);`.

## data_0211dbb4 → gWeatherBinFileNameFmt

- Address: `0x0211dbb4` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[17].
- Verified decoded bytes: `Weather_%02d.bin`.
- Consumer: `src/main/func_020d5d08.c:57`; OS_SPrintf formats filename then func_020d3d48 prefixes map/background/ and starts file read into weather scene state.
- Evidence statements: line 57 `OS_SPrintf(buf, data_0211dbb4);`.

## data_0211dbc8 → gBackdropBinFileNameFmt

- Address: `0x0211dbc8` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[18].
- Verified decoded bytes: `Backdrop_%02d.bin`.
- Consumer: `src/main/func_020d5d08.c:69`; OS_SPrintf formats filename then func_020d3d48 prefixes map/background/ and starts file read into scene state.
- Evidence statements: line 69 `OS_SPrintf(buf, data_0211dbc8);`.

## data_0211dec4 → gBattleAbtScriptPathFmt

- Address: `0x0211dec4` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[28].
- Verified decoded bytes: `battle/abtanim/abt%4.4d.sbn`.
- Consumer: `src/main/func_020da5ec.c:26`; OS_SPrintf substitutes script ID; FileEntry_Open/StartRead reads file, waits and closes; func_0203a7b8 creates script VM with battle command handler.
- Evidence statements: line 26 `OS_SPrintf(buf, data_0211dec4, a);`.

## data_0211e2f0 → gBattleLowScriptPathFmt

- Address: `0x0211e2f0` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[24].
- Verified decoded bytes: `battle/low/low%3.3x.sbn`.
- Consumer: `src/main/func_020ebdbc.c:15`; OS_SPrintf substitutes supplied ID; func_02049018 -> FileEntry_Open, caller allocation then FileEntry_StartRead and wait/close load whole low resource.
- Evidence statements: line 15 `OS_SPrintf(buf, data_0211e2f0, a);`.

## data_0211e39c → gBattleArrowCardPath

- Address: `0x0211e39c` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[27].
- Verified decoded bytes: `battle/arrow_card/card.bin`.
- Consumer: `src/main/func_020ecbb0.c:35`; negative-selection branch copies fixed card.bin path into buffer; FileEntry_Open/StartRead loads resource; graphics are initialized and uploaded before freeing file data.
- Evidence statements: line 35 `S27 *dst = (S27 *)buf; const S27 *src = &data_0211e39c; *dst = *src;`.

## data_0211e3b8 → gBattleArrowPathFmt

- Address: `0x0211e3b8` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII printf format; char[33].
- Verified decoded bytes: `battle/arrow_card/arrow%2.2d.bin`.
- Consumer: `src/main/func_020ecbb0.c:37`; nonnegative-selection branch formats arrow number; FileEntry_Open/StartRead loads resource; graphics are initialized and uploaded before freeing file data.
- Evidence statements: line 37 `OS_SPrintf(buf, data_0211e3b8, b + 1);`.

## data_0211e754 → gBattleNaBinDropItemPath

- Address: `0x0211e754` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[27].
- Verified decoded bytes: `battle/na_bin_dropitem.bin`.
- Consumer: `src/main/func_02103064.c:30`; func_02049090 opens/reads dropitem resource; header selects graphics/palette sizes, func_0203c210/func_0203c24c upload data, result stored in created task state.
- Evidence statements: line 30 `q = func_02049090(data_0211e754, &sp, a, (void *)Mem_AllocHeap5Tail);`.

## data_0211c0d8 → gUnitSstPakPath

- Address: `0x0211c0d8` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[25].
- Verified decoded bytes: `char/rom/pak/UnitSst.pak`.
- Consumer: `src/main/func_0203d0f0.c:83`; func_0201fce4 opens selected indexed archive member; UnitSst is read into newly allocated buffer, UnitCg selected region is read via func_0201ff84.
- Evidence statements: line 83 `t->f14 = func_0201fce4(c->f3de8, data_0211c0d8, t->fc, 1);`.

## data_0211c0f4 → gUnitCgPakPath

- Address: `0x0211c0f4` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[24].
- Verified decoded bytes: `char/rom/pak/UnitCg.pak`.
- Consumer: `src/main/func_0203d0f0.c:223`; func_0201fce4 opens selected indexed archive member; UnitSst is read into newly allocated buffer, UnitCg selected region is read via func_0201ff84.
- Evidence statements: line 223 `IN->f14 = (void *)func_0201fce4(c->f3de4, data_0211c0f4, t->fc & ~0x80000000, 1);`.

## data_0211be84 → gCommonCTrapPath

- Address: `0x0211be84` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[25].
- Verified decoded bytes: `effect/common/c_trap.bin`.
- Consumer: `src/main/func_02021f40.c:18`; FileEntry_Open/GetSize/allocation/blocking read loads common effect bin, then func_02022060 consumes loaded bytes; file data freed after result stored in shared state.
- Evidence statements: line 18 `h = FileEntry_Open(data_0211be84);`.

## data_0211bea0 → gCommonCKirariPath

- Address: `0x0211bea0` in `main`, config kind `data(any)`.
- Decoded type: NUL-terminated ASCII string; char[27].
- Verified decoded bytes: `effect/common/c_kirari.bin`.
- Consumer: `src/main/func_02021f40.c:25`; FileEntry_Open/GetSize/allocation/blocking read loads common effect bin, then func_02022060 consumes loaded bytes; file data freed after result stored in shared state.
- Evidence statements: line 25 `h = FileEntry_Open(data_0211bea0);`.


## Validation and unresolved leads

- Output is exactly 60 rows × 5 columns, with unique old/new identifiers and no overlap with current main/naming-tree renames or other completed/queued `*out.tsv` files.
- 58 strings terminate before the next configured label. The two arrays occupy exactly 32 and 28 bytes; all 15 words match configured load relocation targets and decode to the expected NUL-terminated strings.
- All-source `.c`/`.s` reference inventory was checked. Direct string uses are filename/format/name arguments or copies into local path buffers. Filename-only literals have verified incoming pointers from the consumed 8-entry table. No string-content writes or pointer-table writes were observed.
- Eight leads are recorded in `resource_data_02_unresolved.tsv`, including six non-string/context candidates with concrete read/allocation/update consumers. They are excluded from the verified proposal rows.
- Completion check: every emitted type, indirect membership and consumer-role assumption resolved. No repo edits, git operations, compilation or full ROM builds performed.
