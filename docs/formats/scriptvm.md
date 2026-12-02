# ScriptVm programs (.sbn)

One stack interpreter, `ScriptVm_Run` (src/main/ScriptVm_Run.c), runs every
`.sbn` program: the battle calc programs, battle process programs, action
animations, unit AI, the "low" (law) program, the auction program, and the
ScriptVm programs events load from btscr_all.pak. Clients differ only in the native
callback they bind (`ScriptVm_BindProgram` src/main/ScriptVm_BindProgram.c:2-10,
`ScriptVm_Create` src/main/ScriptVm_Create.c:4-12).

Tool: `tools/scriptvm.py` (`natives`, `list`, `dis`, `asm`, `pseudo`,
`dump`, `check`, `args`). Native names are generated from the C on every run.
`check` disassembles and reassembles every program, comparing the full bytes
with the ROM, including the programs in `btscr_all.pak`.

```sh
python3 tools/scriptvm.py dis battle/low/low000.sbn -o build/low000.txt
python3 tools/scriptvm.py asm build/low000.txt -o build/low000.sbn
```

The assembler reads the listing on its own and also accepts `-` for stdin.
It writes binary to stdout unless given `-o`. Keep listings and extracted
scripts under `build/`. See [native script mods](../native/README.md#script-mods)
to load a replacement.

- `.program globals=N entry=LABEL` declares the global word count and the
  entry point. Use `entry=0` for programs entered through the function table.
- `.function ID LABEL GREATER LESSER` declares a function record. Greater and
  lesser are record indexes in listing order, with `-` for a missing child.
  The assembler recalculates function offsets and aligns their labels to
  16-byte boundaries.
- Instruction addresses and reachability markers in `dis` are optional and
  the assembler recalculates offsets. Use labels for branch, call, and switch
  targets so edits can move the code. Native calls use the numeric operand.
- Strings are quoted with JSON escapes, with `\u00xx` for non-ASCII bytes.
  Float literals round-trip as single-precision values. `bits:0xXXXXXXXX`
  sets the exact float bits, including a NaN payload.
- `@pad`, `@unused`, and `@switch_byte` in an instruction's comment are
  assembly operands for padding and reserved fields. Ordinary comments
  start with a semicolon.

## File layout

| offset | size | field | evidence |
|---|---|---|---|
| 0x00 | u16 | function count | ScriptVm_CallFunction.c:12 |
| 0x02 | u16 | global word count | ScriptVm_GetContextSizeForProgram.c:3 (context size = (globals + stack words) * 4 + 0x2dc, ScriptVm_CalcContextSize.c:3) |
| 0x04 | u32 | code start | not read by the C; ROM: always (0x10 + 8 * count + 15) & ~15 |
| 0x08 | u32 | file size | not read by the C; ROM: equals the pc.bin entry size |
| 0x0c | u32 | entry offset | ScriptVm_PrepareEntryCall.c:5; 0 in programs entered only through the function table |
| 0x10 | 8 * count | function records | include/script_vm.h:37-42, ScriptVm_CallFunction.c:13-16 |
| | | zero padding to the code start | ROM |
| code | to size | instructions | ScriptVm_Run.c |

The ROM rows: `python3 tools/scriptvm.py check`. Programs are found by
that header test over every pc.idx entry and every btscr_all.pak entry
(`looks_like_program`).

Function record (include/script_vm.h:37-42): u16 function id, u16 entry
block (code offset = block << 4, :30), u16 index of the record with greater
ids, u16 index with lesser ids (0xffff = none). The search starts at record
0 and walks the tree (:22-43); a missing id returns 0 without running
anything (:43-45). So function entries are 16-byte aligned; the preceding
instruction's length byte absorbs the padding.

Offsets in the program (entry, branch, call, switch) are relative to the
program start (`instruction = program + instructionOffset`, ScriptVm_Run.c:43-45).

## VM state

The context is 0x2dc bytes plus the value stack and globals
(ScriptVm_BindProgram.c:2-10, include/script_vm.h):

| offset | field |
|---|---|
| 0x000 | 64 operand entries of 8 bytes (u8 kind, pad, u32 value) |
| 0x200 | s16 value stack top; 0x202 s16 frame base |
| 0x204 | loop counter; 0x208 int result; 0x20c float result bits |
| 0x210 | instruction offset |
| 0x214 | saved stack top (ScriptVm_PushArgumentsV.c:10); 0x216 operand depth |
| 0x21a | wait frames (ScriptVm_ResumeAfterDelay.c:4-9) |
| 0x21c | native callback (ScriptVm_DispatchBuiltin when bound with 0, ScriptVm_BindProgram.c:8) |
| 0x2c4 | program; 0x2c8 globals; 0x2cc value stack |

Calling a script function from C: `ScriptVm_PushArguments(vm, fmt, ...)`
writes the `%d`/`%f` arguments so that argument 0 is nearest the top, then a
0 return sentinel (ScriptVm_PushArgumentsV.c:29-37); `ScriptVm_CallFunction`
sets the offset from the record and runs (:30-31). Inside the function
`local[-1]` is the return slot and `local[-2]`, `local[-3]`, ... are
arguments 0, 1, ...; `sp +N` right after `enter` reserves `local[0..N-1]`.

## Operands

An operand entry is pushed by opcodes 0-5 (copied from the instruction,
ScriptVm_Run.c:49-51) or built by opcodes 43, 44, 46, 47, 51-53. Decoding
(src/itcm/ScriptVm_DecodeOperand.c:3-44) returns 1 for int, 2 for float:

| kind | meaning | decode |
|---|---|---|
| 0 | int immediate | :22-24 |
| 1 | float immediate (IEEE single) | :25-27 |
| 2 | local variable stack[frameBase + idx] | :28-30 |
| 3 | global variable globals[idx] | :31-33 |
| 4 | local holding a pointer, read through it | :34-42 |
| 5 | global holding a pointer, read through it | :43-51 |
| 0x36 | address, int | :52-54 |
| 0x37 | address, float | :55-57 |

For kinds 2-5 bytes 4-5 are the s16 index and bytes 6-7 the type: 1 int, 2
float, 3 int pointer, 4 float pointer (:28-51; assignment uses the same
fields, src/itcm/ScriptVm_ApplyAssignment.c:17-48). Binary operators decode
both operands and compute in float when either is float
(src/itcm/ScriptVm_ApplyBinaryOp.c:2-15).

## Instructions

Byte 0 is the opcode (s8), byte 1 the instruction length; the interpreter
advances by the length byte after every instruction except a taken branch
(ScriptVm_Run.c:305-314). Opcode 0x22 (switch) has no length byte: its
length is (count - 1) * 8 + 12 (:307-310). An opcode outside the table is
skipped by its length (`default`, :302-303); `scriptvm.py` treats it as an
error. Lengths larger than the operands carry zero padding (alignment);
the counts below are minimum lengths.

| op | name | len | operands | effect | src |
|---|---|---|---|---|---|
| -1 | nop | 2 | | none | ScriptVm_Run.c:47-48 |
| 0-5 | push_int, push_float, push_local, push_global, push_local_ref, push_global_ref | 8 | kind = opcode; +4 s32 value, or +4 s16 index, +6 s16 type | push the 8-byte entry | :49-51 |
| 6-16 | add sub mul div or and xor shl shr pow mod | 2 | | pop b, pop a, push a op b | :23-27, 52-73; src/itcm/ScriptOp_*.c, ScriptVm_ApplyPower.c, ScriptVm_ApplyModulo.c |
| 17-22 | eq ge gt le lt ne | 2 | | compare, push int | :74-85; src/itcm/ScriptOp_{Eq,Ge,Gt,Le,Lt,Ne}.c |
| 23 | not | 2 | | pop, push int !value | :86-88; ScriptVm_ApplyLogicalNot.c:4-17 |
| 24, 25 | land, lor | 2 | | logical and/or | :89-92 |
| 26 | assign | 2 | | pop source, pop destination variable, store, push the stored value | :93-95; ScriptVm_ApplyAssignment.c |
| 27 | clear | 2 | | operand depth = 0 (end of an expression statement) | :96-98 |
| 28 | sp | 4 | +2 s16 n | value stack top += n | :99-101 |
| 29 | enter | 2 | | frame base = top | :102-104 |
| 30 | leave | 2 | | top = frame base | :105-107 |
| 31 | jz | 4 | +2 s16 rel | pop; if zero jump | :108-114 |
| 32 | jnz | 4 | +2 s16 rel | pop; if nonzero jump | :115-121 |
| 33 | jmp | 4 | +2 s16 rel | jump | :122-125 |
| 34 | switch | 4 + 8n | +2 s16 n; n pairs (s32 value, s32 rel) | pop; first matching value jumps; none falls through | :126-143 |
| 35 | loop_set | 2 | | pop into the loop counter (float truncated) | :144-152 |
| 36 | loop | 4 | +2 s16 rel | counter -= 1; if nonzero jump | :153-158 |
| 37 | loop_push | 2 | | push the counter on the value stack | :159-161 |
| 38 | loop_pop | 2 | | pop the counter | :162-165 |
| 39 | save | 2 | | copy the operand entries and frame base to the value stack | :166-173 |
| 40 | restore | 2 | | inverse of save | :174-185 |
| 41 | ret_int | 2 | | pop into the int result (float truncated) | :186-194 |
| 42 | ret_float | 2 | | pop into the float result | :195-203 |
| 43 | push_ret_int | 2 | | push the int result (kind 0) | :204-208 |
| 44 | push_ret_float | 2 | | push the float result (kind 1) | :209-213 |
| 45 | return | 2 | | pop return offset; 0 ends the run returning the int result | :214-222 |
| 46 | to_int | 2 | | pop, push as int | :223-233 |
| 47 | to_float | 2 | | pop, push the value converted to float bits but kind 0 | :234-244 |
| 48 | call | 8 | +4 s32 rel | push the call's own offset, jump; return resumes after it | :245-248, 214-222 |
| 49 | native | 4 | +2 u16 id | callback(vm, id); 1 = advance and yield, 0 or 3 = return that status, other = continue | :249-265 |
| 50 | store_arg | 4 | +2 s16 n | pop into stack[top + n] | :266-270 |
| 51 | push_local_addr | 8 | +4 s16 index, +6 s16 type | push the address of a local (kind 0x36 int, 0x37 float) | :271-283 |
| 52 | push_global_addr | 8 | as 51 | address of a global | :284-296 |
| 53 | push_string | len | +2 NUL-terminated bytes | push the address of the inline bytes (kind 0) | :297-301 |

Relative targets are added to the offset of the branch instruction itself
(:113, :136, :247). Natives read their arguments with
`ScriptVm_ReadArguments` (src/itcm/ScriptVm_ReadArguments.c:3-28): the
n-th `%d`/`%f` reads stack[top - n]. A native sets its result in the int
result word (+0x208) and returns 2 to continue.

Compiled call pattern (every program): `save; sp +N; (expression;
store_arg -k)...; native ID | call L; sp -N; restore; push_ret_int`. The
argument count of a call is the N released right after it.
`scriptvm.py args` compares it with the `ReadArguments` formats.

## Clients

| client | callback | programs | evidence |
|---|---|---|---|
| spcalc | ScriptBuiltin_DispatchGameDataOperations | battle/calc/sp_calc.sbn | BattleCalc_LoadSpCalcScriptVm.c:10-11 |
| battlecalc | BattleCalc_DispatchNative | battle/calc/{e,h,t,t_mix,v}_calc.sbn | BattleCalc_LoadResourcesTask.c:15, BattleCalc_CallFunction.c:11 |
| battleprocess | BattleScript_DispatchBuiltinOrNative | battle/atprocess.sbn and the programs it swaps in | BattleContextRuntime.c:171, BattleContextRuntime.c:89, BattleContextRuntime.c:296-308 |
| action | BattleScript_DispatchActionVisualNative | battle/abtanim/abt%4.4d, spa%4.4d, mburst | BattleScript_LoadProgramAndCreateVm.c:26-37, BattleVisual_PrepareAndPlayActionAnimations.c:115-122,203, BattleVisual_RunActionAnimationEffects.c:206 |
| pairscript | BattleScript_DispatchNative | battle/abtanim/cride.sbn, crideoff.sbn | BattleVisual_RunUnitPairScriptSequence.c:73-80 |
| ai | Battle_DispatchAiVmNative | battle/ai/ai%4.4d.sbn | BattleUnitAiRuntime.c:236, BattleUnitAiRuntime.c:496 |
| low | BattleScript_DispatchRuntimeGameDataOperations | battle/low/low000.sbn | BattleScript_LoadLowScriptBlocking.c:16, BattleScript_LoadRuntimeTask.c:11-13, BattleScript_CreateVmContextWithAllocator.c:10 |
| auction | Auction_HandleScriptCommand | auction/AuctionMain.sbn | AuctionBidderRuntime.c:413,638,758 |
| event | EventScript_DispatchVmNative | event/rom/btscr_all.pak entries (22 of 512 are files) | EventScriptArchiveResources.c:172-183 (nonzero programEntryIndex of btscr_all.pak), EventScriptArchiveResources.c:127-135 |

Two callbacks are swapped in while a VM runs: the low VM gets
`Battle_DispatchUnitAiGameDataNative` during AI planning
(BattleUnitAiRuntime.c:494), and the action VM is first
called with `BattleScript_DispatchNative` for its magic-resource query
(BattleVisual_PrepareAndPlayActionAnimations.c:210-214).

A native returning 3 asks for a program swap:
`ScriptBuiltin_RequestProgramFileReplacement` stores a path argument at
+0x2d4 and returns 3 (ScriptBuiltin_RequestProgramFileReplacement.c);
`BattleContextRuntime.c:296-308` and `BattleScript_RunActionProgram.c:49-66`
load that file and restart. That is how atprocess reaches btlprocess,
dspproc and charshow (their paths are push_string operands of atprocess).

## Dispatch chains

`scriptvm.py natives CLIENT` prints the chain derived from the C. Each
layer is a `ScriptVmNativeEntry` table searched by
`ScriptVm_DispatchNativeFunction` (src/main/ScriptVm_DispatchNativeFunction.c:2-20,
first match, entry count = the literal at the call), a `switch` on the id
(case labels, with `id - base` offsets), or an `if (id == N)` test, then a
fallback call. Every chain ends in `ScriptVm_DispatchBuiltin`
(gScriptBuiltinTable, 0x1c entries), which turns "not found" into status 2
(ScriptVm_DispatchBuiltin.c:5-6): an unknown id is a silent no-op.
Shared tail: ScriptBuiltin_DispatchGameDataOperations (switch, 0x6xx-0xbxx)
-> ScriptBuiltin_DispatchUnitDataQueries (`switch (id - 0xb00)`) ->
BattleMapObject_DispatchScriptBuiltin (`id - 0xc00`) -> ScriptVm_DispatchBuiltin.

`BattleScript_DispatchActionVisualNative` has two pre-hook ids (0x753,
0x774) whose case code runs and then falls into `BattleScript_DispatchNative`.
Every table's literal count equals its array length (`natives` prints both).

## Acceptance

`python3 tools/scriptvm.py check` (exit 0):

| client | files | bytes | instructions | unreachable | uncalled functions | native calls | unresolved |
|---|---|---|---|---|---|---|---|
| action | 43 | 107744 | 24271 | 168 | 3 | 1698 | 0 |
| ai | 32 | 82832 | 18549 | 189 | 1 | 1147 | 0 |
| auction | 1 | 36528 | 7147 | 159 | 9 | 40 | 0 |
| battlecalc | 5 | 212896 | 44333 | 2492 | 45 | 1557 | 0 |
| battleprocess | 6 | 67280 | 15930 | 71 | 0 | 1175 | 0 |
| event | 22 | 51136 | 11021 | 2880 | 85 | 582 | 0 |
| low | 1 | 17808 | 3661 | 607 | 20 | 159 | 0 |
| pairscript | 2 | 2032 | 475 | 3 | 0 | 39 | 0 |
| spcalc | 1 | 2240 | 492 | 6 | 0 | 27 | 0 |
| unnamed | 3 | 4384 | 978 | 15 | 0 | 75 | (no client) |

All 116 programs (94 in pc.bin, 22 in btscr_all.pak): zero unknown opcodes;
every byte accounted (584880 = header 1856 + function records 4568 +
record padding 232 + operands 544321 + instruction padding 33903); all
9407 branch, switch and call targets and every function entry on an
instruction boundary; every function table a valid tree; every native id
of the 113 named programs resolved by its client's chain (6499 native
calls). Unreachable instructions are `sp; leave; return` epilogues
after an earlier return and functions nothing calls (labelled `dead_XXXX`).
`scriptvm.py args`: the bytecode argument count matches the
`ReadArguments` format for every native with a known count, except five
stubs that take no arguments (ScriptBuiltin_Op135ReturnTwo,
ScriptBuiltin_Op16CReturnTwo, BattleScriptNative_Op730/733/734ReturnTwo)
which the scripts call with 1, 1, 4, 4 and 4.

Names: 17 programs are named by an exact path (code strings, the auction
resource name, low000, and push_string operands of other programs). The
other 74 are named by format family: a printf name selects a hash bucket
(10 bits), so several families reach every bucket; `scriptvm.py list`
keeps the family whose client chain resolves every native the program
calls and takes its smallest id ("family+natives"). That inference uses
the native ids, so for these files the native check above is a consistency
check, not independent proof. Three programs (pc.idx 302, 456, 923.0) have
no name: no path string in the code, in any program's push_string operands
or in the replacement paths of RequestProgramFileReplacement resolves to
them, so nothing in the ROM loads them. Evidence of what they are: 302
has the function table of btlprocess.sbn (ids 1-6 in the same tree) and
is a map-cursor loop that picks the unit under the cursor on the A
button; 923.0's pc.idx sub-entry requires a path starting with `d`
(its key is position 0 = 'd', like the `debug/` programs) and its debug
prints are a unit select/move test; 456 is the moving-point test loop
under open questions and calls 0x8000, which no chain has. 302 and 923.0
only call ids the battleprocess chain resolves. All three look like
leftover debug programs; their file names are not recoverable from the
10-bit hash. `check` exits 0 with these three
counted under client "-" (their 75 native calls unresolved by
construction). One named program (pc.idx 994.0, 0x20 bytes) calls no
native at all, so its family label "family?" carries no evidence.

## Other interpreters

Search: every `switch` on a command/opcode byte in src/, and every run of
8 or more consecutive function pointers in the data (relocs.txt loads
whose targets are functions). Besides `ScriptVm_Run` and
`EventScript_RunUntilYield` (docs/formats/eventscript.md):

| interpreter | class | stream and cursor | evidence |
|---|---|---|---|
| Scene3D environment commands | variable-length byte code: 18 opcodes (0-17) of 4-16 bytes | a buffer whose word +4 is the end; cursor `readOffset` advances by the opcode's length; run until done or a texture read is pending | Scene3D_ReadEnvironmentCommand.c:4-34, Scene3D_InitEnvironmentCommandReader.c, Scene3D_ExecuteEnvironmentCommand.c:78,86, Scene3D_ProcessEnvironmentCommandStream.c:8-16 (weather and backdrop streams, Scene3D_PollWeatherAndBackdropLoads.c:55,60) |
| Efx timed events | fixed records (u8 opcode, u16 trigger tick) | index `eventIndex` over 0x34-byte records | src/main/EfxTimedEvents.c:164, reached from EfxCommand_ExecuteScheduledEntry.c |
| Efx resource chunks | chunk parser (loader) | `chunkHeader += len` | Efx_ParseResource.c:63-135, Efx_ParseResourceChunk.c, Efx_ParseResourceCommand.c |
| UI sequences | fixed 8-byte records built by code (`UiSequence_AppendCommand`) | `currentCommandIndex` | UiSequence_ProcessCommands.c:81 |
| Graphics transfer queue | function table indexed by queue entries | `entry->dispatchIndex` into gGraphicsTransferOperations (37 entries) | src/itcm/GraphicsTransfer_ExecuteEntry.c:12 |
| SDK bank instruments | SDK record walker (switch on the instrument type) | `st[0]` | SND_GetNextInstData.c:7-13 |

Only the Scene3D streams are a byte-coded program read from data besides
the two VMs: map/background/Weather_NN.bin and Backdrop_NN.bin, selected by
a map's BACK section (docs/formats/scene3d-environment.md, `tools/scene3denv.py`). The other
function-pointer runs found are menu builders, comparators, party-menu
panels, FS command handlers and task tables, not bytecode dispatch.

## Open questions

- Header +4 and +8 are never read by the interpreter; they may be read by
  a loader not found yet (`Battle_GetMaxScriptProgramFileSize` sizes the
  battle process buffer by opening the files instead).
- Program 456 and its native 0x8000: an endless loop that moves a point to
  random screen coordinates (x 16-239, y 16-175) in steps of a sixth,
  calling 0x8000(x, y) each frame; its first push_string is a debug
  message (`scriptvm.py pseudo 456`). No loader for it was found.
