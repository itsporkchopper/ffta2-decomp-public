# Event scripts (ev_all.pak)

The event VM is a fixed-length opcode machine, separate from the stack
ScriptVm (docs/formats/scriptvm.md). One loop runs it,
`EventScript_RunUntilYield` (src/main/EventScriptDispatch.c:3-14). Every
command is a u16 opcode followed by operands. Its length is
`gEventScriptOpcodeTable[opcode].byteLength`
(src/main/EventScriptOpcodeTable.c, 185 entries; the opcode is the array
index).

Tool: `tools/eventscript.py` (`opcodes`, `list`, `dis`, `dump`, `check`).
On every run it parses the opcode table and every handler's C, so renames
in `src/` flow through. Listings go to `build/scripts/eventscript/`
(`eventscript.py dump`), never to git. Files are read through
`tools/ffta2fs.py` (`eventscript.load_ffta2fs`).

## Files

| file | loaded by | evidence |
|---|---|---|
| `event/rom/ev_all_rom.idx` + `event/rom/ev_all.pak` | index into `gEventArchiveIndices.archiveIndices.eventArchive`; entry `sceneEntryIndex` read whole into `gEventResources.sceneEntryBufferAddress` | EventScriptArchiveResources.c:48, EventScriptArchiveResources.c:162-171 |
| `event/rom/ev_msg%d_rom.idx` + `ev_msg%d.pak` (`%d` = `Language_GetResourceIndex()`) | same scene entry index; replaces the message pointer when it has bytes | EventScriptArchiveResources.c:49-50, EventScriptArchiveResources.c:111-125 |
| `event/rom/btscr_all_rom.idx` + `btscr_all.pak` | entry `programEntryIndex` when nonzero, loaded as a ScriptVm program | EventScriptArchiveResources.c:51, EventScriptArchiveResources.c:172-183 |

The path strings come from `gEventAllRomIndexPath`, `gEventAllPakPath`,
`gEventMessageIndexInitPathFmt`, `gEventMessagePakPathFmt`,
`gBtScrAllRomIndexPath` and `gBtScrAllPakPath`. The tool reads them by
symbol.

`EventScript_LoadResourcesFromSavedSelection` (src/main/EventScriptArchiveResources.c:203-233)
starts with the saved event file index. Fields 2 and 3 of the saved
resource selection can override the scene entry index, and field 1 can
select the program entry (:215-225). It rejects scene entry indices at
or above `0x45b` (:227). That bound is 1115, so the last of the 1116
pak entries is never loaded this way. Which btscr entry goes with which
event file is data (the selection record written by
`EventScript_ResetAndSelectSceneResources`, src/main/EventScriptArchiveResources.c:192-199).
The tool does not resolve that pairing.

An entry whose size is exactly 4 is not an event: `EventScript_LoadResources`
closes it and returns 0 (src/main/EventScriptArchiveResources.c:163-167). Pak
entries of type 7 are not readable files (ffta2fs: they are read into
scratch and never reach the destination).

## Event file layout

All offsets are from the start of the loaded entry (`base`).

| offset | size | field | evidence |
|---|---|---|---|
| 0x00 | u32 | message data offset: `gEventResources.messageDataAddress` | EventScriptArchiveResources.c:106 |
| 0x04 | u32 | secondary section offset: `secondaryResourceSectionAddress`; -1 when it equals the indexed-program offset | EventScriptArchiveResources.c:107, :126 |
| 0x08 | u32 | indexed-program table offset: `indexedProgramDataAddress` (`EventScript_GetIndexedProgramData`) | EventScriptArchiveResources.c:109, :261-264 |
| 0x0c | u32 | script table offset: `scriptOffsetsAddress` (`EventScript_GetScriptOffsets`) | EventScriptArchiveResources.c:110, :256-259 |
| base[0]..base[1] | | embedded message offset, replaced by the external message pointer or -1 | EventScriptArchiveResources.c:106, :119-125 |
| base[1]..base[2] | | secondary section, passed to `EventMessage_ReadRecord` as a parameter that function never reads | EventScript_ReadSelectedMessageRecord.c:10-14, MsgGroupEventMessageRuntime.c:388 |
| base[2]..base[3] | | indexed programs: a u32 offset table, then commands | EventScript_RunIndexedProgramUntilYield.c:7-8 |
| base[3]..end | | scripts: a u32 offset table, then commands and data lists | EventScript_Start.c:15-16 |

In the ROM the message and secondary sections are empty in all 966 script
files (base[0] = base[1] = base[2]). Messages always come from the ev_msg
entry. 27 files have `base[0] = 0x20` and repeat the 16-byte header at
0x10. No C reads those bytes; the tool counts them as `unread_header_copy`
only when they are an exact repeat of the header.

**Offset tables.** Entry `i` starts at `table + table[i]`.
- Scripts: `EventScript_Start(id)` builds a task (size 0x60, thread id
  0xff, state 1) whose `programBase = table + table[id]` and
  `commandOffset = 0` (src/main/EventScript_Start.c:13-21). `id` is the
  queued script id (`EventScriptManagerRuntime.c:104`).
- Indexed programs: `EventScript_RunIndexedProgramUntilYield(i)` runs
  `table + table[i]` on a zeroed stack context, with no task (src/main/EventScript_RunIndexedProgramUntilYield.c:7-12).
  The callers pass `a - 1` for scene action `a` in 1..6, and 0 or 1 on the
  menu-entry path (src/main/EventScript_ProcessSceneAction.c:21-24, :50).

The entry count is not stored, and no C reads one. The tool reads leading
u32 values while each one points inside the section past the table read
so far (`table_entries`). This inference is **unproven**. It is checked by
every entry landing on a command. ROM counts: indexed tables have 1, 2, 5
or 6 entries (463/40/431/32 files).

**Commands and data.** After the table come commands. Scripts can also
hold path-definition lists, which commands reach through a data pointer
(below). Between a terminator and the next entry or list there is fill to
4-byte alignment. The fill is always 0xff in the ROM. No C reads it
(**unproven**, observed only).

Message records (ev_msg entry, `EventMessage_ReadRecord`,
src/main/MsgGroupEventMessageRuntime.c:388-400). Record `i` starts at
`2 + 10 * i`. The u32 length at +0 is copied over `byteCount` and the low
half of `encodedText` (:116). Assigning `encodedText` from the u32 offset
at +4 leaves the low 16 bits of the length in `byteCount` (:117, :119).
The byte at +8 supplies `segmentCount` (:118). The first two bytes of
the entry are skipped here. The tool does not decode message files.

## The embedded ScriptVm program

It is not inside the event file. `EventScript_LoadResources` reads
`btscr_all` entry `programEntryIndex` into `gEventResources.programBufferAddress`
(src/main/EventScriptArchiveResources.c:172-183). `EventScript_PrepareLoadedResources`
sizes a context for it with 0x200 stack words, binds it with native
callback `EventScript_DispatchVmNative`, and stores the VM in `vmContextAddress`
(src/main/EventScriptArchiveResources.c:127-135). `EventScript_GetVm`
returns `vmContextAddress` (src/main/EventScriptArchiveResources.c:276-279). btscr entry 0 is never
loaded (`programEntryIndex != 0`, EventScriptArchiveResources.c:172). In the ROM 22 of the 512
entries are programs and 490 are empty. `eventscript.py dis btscr:N` lists
one through `scriptvm.listing` (client `event`).

## Dispatch loop

`EventScript_RunUntilYield` (src/main/EventScriptDispatch.c:3-14). The
context holds `commandOffset` at +0x10 and `programBase` at +0x14 (include/event_script_context.h:25-26).
Each iteration does this:

1. `command = programBase + commandOffset`; opcode = u16 LE at `command` (EventScriptDispatch.c:8-9).
2. `status = handler(context, command)` (EventScriptDispatch.c:10).
3. `commandOffset += byteLength[opcode]` (EventScriptDispatch.c:11). This happens on every
   status, so a yielding command resumes at the next command.
4. Loop while `status == 0x10` and return the status when it changes (EventScriptDispatch.c:12-13).

The opcode is not range-checked; an opcode >= 185 would index past the
table. `EventScript_MeasureCommandBlock` (EventScriptDispatch.c:16-25) walks commands the same
way, including the terminating command whose handler matches, and returns
the byte count.

Statuses, as `EventScript_UpdateTask` (src/main/EventScript_UpdateTask.c:62-309)
handles them. It stores any status other than 0x2d/0x2f into the task
`state` (EventScript_UpdateTask.c:80). Each wait state polls until its
condition holds, then sets `state = 1`. State 1 clears `parentContext`,
`waitValue`, `waitByte`, `waitPredicate` and `state`, then falls through
to state 0 and runs the VM again (EventScript_UpdateTask.c:66-74).

| status | meaning (UpdateTask case) | line |
|---|---|---|
| 0x10 | continue (handled in the loop) | EventScriptDispatch.c:12 |
| 0x2d, 0x2f | destroy the task (`task != (TaskRecord *)-1`) | :74-78 |
| 0x11 | wait while thread `waitByte` runs | :84-86 |
| 0x12 | count down `waitValue` frames | :87-90 |
| 0x13 | wait for the child task to set `childFinished`, then kill `childTask` (EventScript_CreateTask.c:22-25, EventScript_FinalizeTaskContext.c:10-11) | :219-223 |
| 0x14, 0x15 | poll `waitPredicate()`, then call the completion callback from `waitValue` with `waitByte` for 0x14 or with no arguments for 0x15 | :130-142, :117-129 |
| 0x16, 0x17 | poll `waitPredicate(waitValue)` | :143-156 |
| 0x18 | overlay handshake state 2 | :81-83 |
| 0x19 | battle context exists | :183-189 |
| 0x1a | scene transition state 0 | :224-226 |
| 0x1b | map texture animation `waitByte` done | :227-229 |
| 0x1c | unit actor queue(s) empty | :199-209 |
| 0x1d | unit `waitValue` has no pending movement | :210-218 |
| 0x1e | poll `waitPredicate()`, then remove units by mode | :190-198 |
| 0x1f, 0x21 | staged scene/common load sequences | :234-256, :257-280 |
| 0x20 | system data loads and common bank 2 | :230-233 |
| 0x22 | effect-signalled unit equals `waitValue` | :281-287 |
| 0x23 | scene mode 0: resume (`state = 1`); scene mode 0xe: save cursor/view and destroy the task | :157-177 |
| 0x24 | scene mode 0 | :178-182 |
| 0x25 .. 0x29 | audio waits (player archive, stream drain, stream volume, bank loads, world-map music) | :91-116 |
| 0x2a | poll `waitPredicate()` | :288-294 |
| 0x2b | wireless overlay result | :295-299 |
| 0x2c | all file reads done, then set the chunk size | :300-304 |

The terminators are the handlers whose every return is 0x2d or 0x2f:
`EventScript_OpEndThread` (0x2d) and `EventScript_OpEnd` (0x2f). The tool
takes the end statuses from the `if` after `EventScript_RunUntilYield` in
UpdateTask. An indexed program has no task, so it runs only until the
first status other than 0x10 (EventScript_RunIndexedProgramUntilYield.c:12).

## Control flow

All targets are relative to the **next** command, because the handler
changes `commandOffset` before the loop adds `byteLength`
(EventScriptDispatch.c:10-11).

| op | len | handler | operands | target | evidence |
|---|---|---|---|---|---|
| 0x02 | 7 | EventScript_OpForkThread | [2] u8 thread id, [3] s32 offset | new task at `off + 7 + s32`, same `programBase`. It takes the first free of 12 slots, and fails when an occupied slot before it runs a thread with that id, or when all 12 are used | EventScript_OpForkThread.c:5, EventScript_Fork.c:14-23, EventScriptManagerRuntime.c:220-244 |
| 0x03 | 6 | EventScript_OpForkAnonymousThread | [2] s32 offset | as 0x02 with thread id 0x80, which skips the id test | EventScript_OpForkAnonymousThread.c:5, EventScriptManagerRuntime.c:233 |
| 0x04 | 2 | EventScript_OpEndThread | - | removes the context's task from the thread slots, status 0x2d | EventScript_OpEndThread.c:3-4, EventScriptManagerRuntime.c:252-272 |
| 0x05 | 3 | EventScript_OpWaitThread | [2] u8 thread id | status 0x11 while it runs | EventScript_OpWaitThread.c:6 |
| 0x06 | 2 | EventScript_OpKillThreads | - | destroys all 12 thread tasks | EventScript_OpKillThreads.c:3, EventScriptManagerRuntime.c:316-326 |
| 0x1e | 2 | EventScript_OpEnd | - | status 0x2f | EventScript_OpEnd.c:2 |
| 0x1f | 6 | EventScript_OpJumpRelative | [2] u32 read, used as s16 (bytes 4-5 are read but dropped by the cast) | `off + 6 + s16` | EventScript_OpJumpRelative.c:4-5 |
| 0x22 | 4 | EventScript_OpEnqueueScript | [2] s16 script id | queues a script id. The queue later starts it through the loaded file's script table (EventScriptManagerRuntime.c:104). Not a jump | EventScript_OpEnqueueScript.c:5 |
| 0x23 | 3 | EventScript_OpBeginSceneModeSequence | [2] u8 mode | mode 2 saves `commandOffset` (this command) and the queued script id, status 0x23 | EventScript_OpBeginSceneModeSequence.c:14-21 |
| 0x52 | 11 | EventScript_OpCallVmFunction | [2] u8 ScriptVm function id, [3],[4] u8 unit selectors (0 = none), [5],[7],[9] s16 | calls function [2] of the bound btscr program with the five values (`gEventScriptCallVmFunctionArgumentFormat`), then `EventScript_SetResult()`; does nothing when no VM is bound | EventScript_OpCallVmFunction.c:15-26 |
| 0x64 | 6 | EventScript_OpBranchOnSaveFlag | [2] u16: bit 15 the wanted value, bits 0-14 the flag; [4] s16 | `off + 6 + s16` when `SaveData_GetFlag` equals bit 15 | EventScript_OpBranchOnSaveFlag.c:4-8 |
| 0x65 | 9 | EventScript_OpBranchOnValueComparison | [2] u32 value, [6] u8 comparison, [7] s16 | `off + 9 + s16` when `EventScript_TestIntegerComparison(result, value, cmp)` | EventScript_OpBranchOnValueComparison.c:5-8 |
| 0x66 | 9 | EventScript_OpBranchOnUnitOrSceneCondition | [2] u16, [4] u16, [6] u8, [7] s16 | `off + 9 + s16` when the query holds | EventScript_OpBranchOnUnitOrSceneCondition.c:4-6 |
| 0x88 | 3 | EventScript_OpRestoreSceneAndResumeScript | [2] u8 case | case 0: copies this command through the next `OpEnd` (`MeasureCommandBlock`) to the heap, runs the copy from offset 3, then releases and reloads the event resources (`EventScript_OpRestoreSceneAndResumeScript.c:46-50`); case 1: clears save bit 0x200 and restores the current unit; case 2: `programBase` = the queued script, `commandOffset` = the offset saved by 0x23, status 0x23, then the loop adds 3, which lands after the saving 0x23 command (both are 3 bytes) | EventScript_OpRestoreSceneAndResumeScript.c:30-79 |
| 0x97 | 8 | EventScript_OpBranchOnWirelessOverlayResultEquals | [2] u32 value, [6] s16 | `off + 8 + s16` when equal | EventScript_OpBranchOnWirelessOverlayResultEquals.c:4-7 |

The tool derives the jump, branch and fork rows from the C. A **branch**
adds an operand to context +0x10 inside an `if`; a **jump** does it
unconditionally. A **fork** passes a handler argument of the form
`s32 operand + gEventScriptOpcodeTable[opcode].byteLength` to a callee.
`check` follows every jump, branch and fork and requires each target to be
the start of a command in the same section.

## Data pointers

`EventScript_OpLoadPathDefinitions` (0x29, 6 bytes) passes
`programBase + commandOffset + byteLength + s32 [2]` to
`EventPath_LoadDefinitions` (src/main/EventScript_OpLoadPathDefinitions.c:5-7).
That points at a list of records, at most 0x22 of them, each
(src/main/EventPath_LoadDefinitions.c:4-22):

- 0xff ends the list. It is tested before each record and after it (:9, :18).
- First byte `& 0xe0` nonzero: a 2-byte record, `EventPath_Concatenate` (:10-12).
- Otherwise a 3-byte record, `EventPath_BuildStraight` (:13-16).

The tool finds data pointers in the same structural way as forks: the
argument also adds context +0x14 and +0x10. It reads the list constants
(terminator, mask, record sizes, limit) from the consumer's C. Six gaps of
62 bytes in total are path records that no command points at. They are
counted as `data_unreferenced` because they decode exactly as records
(**unproven**, shape only). One of them runs into a referenced list.

## Operand derivation

`eventscript.py opcodes` lists, for each opcode, every command byte the
handler reads:

- Reads are `cmd[n]`, `((u8 *)p)[n]`, `*(T *)(cmd + n)` and `p->member`
  of a plain struct typedef, through the command parameter and the locals
  copied from it (until they are reassigned).
- OR chains `cmd[n] | (cmd[n+1] << 8) ...` become one u16/u32 read.
- The type is the natural width (u8/u16/u32). A cast, variable type or
  callee parameter type replaces it only when it is no wider than the read
  (signed reinterpretation or truncation). Wider conversions zero-extend.
  "bits" marks a byte that is shifted or masked.
- The tool follows the command pointer into C callees for two levels.
- Eight handlers call a task creator with no C arguments as their first
  statement (for example `EventScript_OpCreateMessageWindowTask`). At that
  `bl`, r0/r1 still hold `(context, command)`, and the callee's definition
  takes `(eventContext, command)`. The tool follows these and marks them
  "(implicit)". This is a calling-convention inference.
- Bytes in `2..byteLength-1` that no path reads are listed as
  **unproven**. 11 bytes in total: OpCreateMessageWindowTask [5],
  Op62NoOp [2-7], OpPrepareTemplateUnitMenu [2], Op90NoOp [2],
  OpPlaySelectedSoundEffect [3] and OpADNoOp [2].

Three handlers have a path that reads past `byteLength`. None is taken by
the ROM:
- 0x08 OpCreateUnitChoiceWindow reaches `[6]` only when
  `useTemplateUnitData != 0`, but it passes 0 (EventScript_OpCreateUnitChoiceWindow.c:4,
  EventScript_CreateChoiceWindowTask.c:33-44).
- 0x79 OpPlaceConfiguredUnitAndWait passes `flag` 0, so `[8]` is not read
  (EventScript_OpPlaceConfiguredUnitAndWait.c:5, EventScript_PlaceUnitFromCompactCommand.c:34-36).
- 0x63 OpCreateUnitEntranceTask (9 bytes) reads `[9]` only when bit 2 of
  `[8]` is set (EventScript_CreateUnitEntranceTask.c:26). None of its 2423
  uses in the ROM sets that bit. 0x86 shares the creator and is 10 bytes.

## Opcode table

Generated by `python3 tools/eventscript.py opcodes --markdown`. "source" is
the handler definition, and "table N" is its line in
src/main/EventScriptOpcodeTable.c. "status" lists the constant return
values. A `return v;` counts the constant returns of the C function whose
result was last assigned to `v` before it. Without such a function the
row would say "computed"; none does. For example, 0x0f and 0x10 return
`EventScript_MoveMapView`'s 0x10 or 0x15 (EventScript_OpMoveMapView.c:6-9,
EventScript_OpMoveMapViewToUnit.c:22-25, EventScript_MoveMapView.c:12,26).

| op | len | handler | operands | status | control flow | source |
|---|---|---|---|---|---|---|
| 0x00 | 6 | EventScript_OpRequestSceneTransition | [2]u16; [4]u8; [5]u8 bits | 0x1a | - | src/main/EventScript_OpRequestSceneTransition.c:11; table 191 |
| 0x01 | 2 | EventScript_OpRequestMapUnloadAndWait | - | 0x1a | - | src/main/EventScript_OpRequestMapUnloadAndWait.c:7; table 192 |
| 0x02 | 7 | EventScript_OpForkThread | [2]u8; [3]s32 fork | 0x10 | fork (src/main/EventScript_OpForkThread.c:5) | src/main/EventScript_OpForkThread.c:3; table 193 |
| 0x03 | 6 | EventScript_OpForkAnonymousThread | [2]s32 fork | 0x10 | fork (src/main/EventScript_OpForkAnonymousThread.c:5) | src/main/EventScript_OpForkAnonymousThread.c:3; table 194 |
| 0x04 | 2 | EventScript_OpEndThread | - | 0x2d | - | src/main/EventScript_OpEndThread.c:3; table 195 |
| 0x05 | 3 | EventScript_OpWaitThread | [2]u8 | 0x10,0x11 | - | src/main/EventScript_OpWaitThread.c:4; table 196 |
| 0x06 | 2 | EventScript_OpKillThreads | - | 0x10 | - | src/main/EventScript_OpKillThreads.c:3; table 197 |
| 0x07 | 5 | EventScript_OpConfigureAndWaitScreenFade | [2]u8; [3]u8; [4]u8 | 0x10,0x16 | - | src/main/EventScript_OpConfigureAndWaitScreenFade.c:8; table 198 |
| 0x08 | 6 | EventScript_OpCreateUnitChoiceWindow | [2]u16; [4]u8; [5]u8; [6]u8 bits; reads beyond length: 6; via EventScript_CreateChoiceWindowTask | 0x13 | - | src/main/EventScript_OpCreateUnitChoiceWindow.c:3; table 199 |
| 0x09 | 3 | EventScript_OpWaitFramesU8 | [2]u8 | 0x12 | - | src/main/EventScript_OpWaitFramesU8.c:2; table 200 |
| 0x0a | 4 | EventScript_OpWaitFramesU16 | [2]u16 | 0x12 | - | src/main/EventScript_OpWaitFramesU16.c:2; table 201 |
| 0x0b | 6 | EventScript_OpWaitFramesU32 | [2]u32 | 0x12 | - | src/main/EventScript_OpWaitFramesU32.c:2; table 202 |
| 0x0c | 3 | EventScript_OpSetOriginScene | [2]u8 | 0x10,0x15 | - | src/main/EventScript_OpSetOriginScene.c:9; table 203 |
| 0x0d | 7 | EventScript_OpQueryBinaryValue | [2]u8; [3]u16; [5]u16 | 0x10 | - | src/main/EventScript_OpQueryBinaryValue.c:4; table 204 |
| 0x0e | 3 | EventScript_OpDeferSelectedUnitRemovalUntilQueuesEmpty | [2]u8 | 0x1e | - | src/main/EventScript_OpDeferSelectedUnitRemovalUntilQueuesEmpty.c:3; table 205 |
| 0x0f | 8 | EventScript_OpMoveMapView | [2]s16; [4]s16; [6]u8; [7]u8 | 0x10,0x15 | - | src/main/EventScript_OpMoveMapView.c:4; table 206 |
| 0x10 | 5 | EventScript_OpMoveMapViewToUnit | [2]u8; [3]u8; [4]u8 | 0x10,0x15 | - | src/main/EventScript_OpMoveMapViewToUnit.c:8; table 207 |
| 0x11 | 3 | EventScript_OpStartSceneRuntime | [2]u8 | 0x10,0x19 | - | src/main/EventScript_OpStartSceneRuntime.c:19; table 208 |
| 0x12 | 4 | EventScript_OpPlayStream | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_OpPlayStream.c:5; table 209 |
| 0x13 | 2 | EventScript_OpDrainStream | - | 0x10,0x26 | - | src/main/EventScript_OpDrainStream.c:4; table 210 |
| 0x14 | 5 | EventScript_OpFadeStreamVolume | [2]u16; [4]u8 | 0x10,0x27 | - | src/main/EventScript_OpFadeStreamVolume.c:5; table 211 |
| 0x15 | 3 | EventScript_OpLoadMidi | [2]u8 | 0x10,0x25 | - | src/main/EventScript_OpLoadMidi.c:9; table 212 |
| 0x16 | 2 | EventScript_OpUnloadMidi | - | 0x10,0x28 | - | src/main/EventScript_OpUnloadMidi.c:6; table 213 |
| 0x17 | 2 | EventScript_OpStartMidi | - | 0x10 | - | src/main/EventScript_OpStartMidi.c:5; table 214 |
| 0x18 | 5 | EventScript_OpFadeMidiVolume | [2]u16; [4]u8 | 0x10,0x12 | - | src/main/EventScript_OpFadeMidiVolume.c:4; table 215 |
| 0x19 | 3 | EventScript_OpLoadSoundEffects | [2]u8 | 0x10,0x25 | - | src/main/EventScript_OpLoadSoundEffects.c:8; table 216 |
| 0x1a | 2 | EventScript_OpUnloadSoundEffects | - | 0x10 | - | src/main/EventScript_OpUnloadSoundEffects.c:3; table 217 |
| 0x1b | 3 | EventScript_OpPlaySoundEffect | [2]u8 | 0x10 | - | src/main/EventScript_OpPlaySoundEffect.c:4; table 218 |
| 0x1c | 5 | EventScript_OpFadeSoundEffectVolume | [2]u16; [4]u8 | 0x10,0x12 | - | src/main/EventScript_OpFadeSoundEffectVolume.c:4; table 219 |
| 0x1d | 9 | EventScript_OpQueryTernaryValue | [2]u8; [3]u16; [5]u16; [7]u16 | 0x10 | - | src/main/EventScript_OpQueryTernaryValue.c:4; table 220 |
| 0x1e | 2 | EventScript_OpEnd | - | 0x2f | - | src/main/EventScript_OpEnd.c:2; table 221 |
| 0x1f | 6 | EventScript_OpJumpRelative | [2]s16(of 4 bytes) jump | 0x10 | jump (src/main/EventScript_OpJumpRelative.c:4) | src/main/EventScript_OpJumpRelative.c:2; table 222 |
| 0x20 | 5 | EventScript_OpWriteSaveFlag | [2]u16; [4]u8 | 0x10 | - | src/main/EventScript_OpWriteSaveFlag.c:3; table 223 |
| 0x21 | 5 | EventScript_OpWriteSavedByte | [2]u16; [4]u8 | 0x10 | - | src/main/EventScript_OpWriteSavedByte.c:3; table 224 |
| 0x22 | 4 | EventScript_OpEnqueueScript | [2]s16 | 0x10 | - | src/main/EventScript_OpEnqueueScript.c:3; table 225 |
| 0x23 | 3 | EventScript_OpBeginSceneModeSequence | [2]u8 | 0x10,0x14,0x23,0x24 | - | src/main/EventScript_OpBeginSceneModeSequence.c:12; table 226 |
| 0x24 | 7 | EventScript_OpCreateAndPlaceUnit | [2]u8; [3]u8 bits; [4]u8 bits; [5]u8; [6]u8 | 0x10,0x15 | - | src/main/EventScript_OpCreateAndPlaceUnit.c:19; table 227 |
| 0x25 | 4 | EventScript_OpQueueUnitStateAnimation | [2]u8; [3]u8 | 0x10,0x1c | - | src/main/EventScript_OpQueueUnitStateAnimation.c:6; table 228 |
| 0x26 | 4 | EventScript_OpTurnUnit | [2]u8; [3]u8 | 0x10,0x1c | - | src/main/EventScript_OpTurnUnit.c:4; table 229 |
| 0x27 | 5 | EventScript_OpBuildStraightPath | [2]u8; [3]u8; [4]u8 | 0x10 | - | src/main/EventScript_OpBuildStraightPath.c:3; table 230 |
| 0x28 | 5 | EventScript_OpQueueUnitMoveFromPathAndWait | [2]u8; [3]u8 bits; [4]s8 bits | 0x10,0x1d | - | src/main/EventScript_OpQueueUnitMoveFromPathAndWait.c:4; table 231 |
| 0x29 | 6 | EventScript_OpLoadPathDefinitions | [2]s32 data | 0x10 | data (src/main/EventScript_OpLoadPathDefinitions.c:7) | src/main/EventScript_OpLoadPathDefinitions.c:3; table 232 |
| 0x2a | 4 | EventScript_OpConcatenatePaths | [2]u8 bits; [3]u8 bits | 0x10 | - | src/main/EventScript_OpConcatenatePaths.c:3; table 233 |
| 0x2b | 4 | EventScript_OpAppendEffectAttachmentTile | [2]u8; [3]u8 bits | 0x10 | - | src/main/EventScript_OpAppendEffectAttachmentTile.c:3; table 234 |
| 0x2c | 2 | EventScript_OpLoadCommonSceneResources | - | 0x10,0x1f,0x20 | - | src/main/EventScript_OpLoadCommonSceneResources.c:4; table 235 |
| 0x2d | 2 | EventScript_OpStopMidi | - | 0x10,0x12 | - | src/main/EventScript_OpStopMidi.c:3; table 236 |
| 0x2e | 4 | EventScript_OpBeginEntryDataPairLoads | [2]u16 | 0x10,0x15 | - | src/main/EventScript_OpBeginEntryDataPairLoads.c:5; table 237 |
| 0x2f | 3 | EventScript_OpPlaceTemplateUnitsAndObjectsAndWait | [2]u8 | 0x10,0x15 | - | src/main/EventScript_OpPlaceTemplateUnitsAndObjectsAndWait.c:4; table 238 |
| 0x30 | 2 | EventScript_OpReleaseCommonSceneResources | - | 0x10,0x15 | - | src/main/EventScript_OpReleaseCommonSceneResources.c:6; table 239 |
| 0x31 | 4 | EventScript_Op31NoOp | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_Op31NoOp.c:3; table 240 |
| 0x32 | 4 | EventScript_Op32NoOp | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_Op32NoOp.c:3; table 241 |
| 0x33 | 5 | EventScript_AdjustInventoryQuantity | [2]u16; [4]s8 | 0x10 | - | src/main/EventScript_AdjustInventoryQuantity.c:4; table 242 |
| 0x34 | 6 | EventScript_OpPlayUnitAnimation | [2]u8; [3]u16; [5]u8 | 0x10,0x1c | - | src/main/EventScript_OpPlayUnitAnimation.c:4; table 243 |
| 0x35 | 4 | EventScript_OpSetSavedEventState | [2]u16 | 0x10 | - | src/main/EventScript_OpSetSavedEventState.c:3; table 244 |
| 0x36 | 2 | EventScript_OpStopSoundEffects | - | 0x10,0x12 | - | src/main/EventScript_OpStopSoundEffects.c:3; table 245 |
| 0x37 | 12 | EventScript_OpCreateUnitPositionTask | [2]u8; [3]u16; [5]u16; [7]u16; [9]u8; [10]u16; via EventScript_CreateUnitPositionTask (implicit) | 0x13 | - | src/main/EventScript_OpCreateUnitPositionTask.c:3; table 246 |
| 0x38 | 6 | EventScript_OpLoadCurrentEffectResource | [2]u8; [3]u16; [5]u8 | 0x10,0x15 | - | src/main/EventScript_OpLoadCurrentEffectResource.c:9; table 247 |
| 0x39 | 4 | EventScript_OpAppendSelectionValues | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_OpAppendSelectionValues.c:5; table 248 |
| 0x3a | 3 | EventScript_OpCreateSelectedEfxInstance | [2]u8 bits | 0x10 | - | src/main/EventScript_OpCreateSelectedEfxInstance.c:16; table 249 |
| 0x3b | 2 | EventScript_OpWaitCurrentEffectPlayback | - | 0x10,0x15 | - | src/main/EventScript_OpWaitCurrentEffectPlayback.c:4; table 250 |
| 0x3c | 2 | EventScript_OpReleaseCurrentEffectResource | - | 0x10,0x15 | - | src/main/EventScript_OpReleaseCurrentEffectResource.c:12; table 251 |
| 0x3d | 4 | EventScript_OpSetQuadVisibilityOrWaitSavedAnimations | [2]u8; [3]u8 | 0x10,0x15 | - | src/main/EventScript_OpSetQuadVisibilityOrWaitSavedAnimations.c:5; table 252 |
| 0x3e | 6 | EventScript_OpStartMapTextureAnimation | [2]u8; [3]s8; [4]s8; [5]u8 | 0x10,0x1b | - | src/main/EventScript_OpStartMapTextureAnimation.c:15; table 253 |
| 0x3f | 3 | EventScript_OpStopMapTextureAnimation | [2]u8 | 0x10 | - | src/main/EventScript_OpStopMapTextureAnimation.c:4; table 254 |
| 0x40 | 5 | EventScript_OpSetUnitTilePositionAndTurn | [2]u8; [3]u8 bits; [4]u8 | 0x10,0x15,0x1c | - | src/main/EventScript_OpSetUnitTilePositionAndTurn.c:5; table 255 |
| 0x41 | 10 | EventScript_OpQueueUnitPositionMove | [2]u8; [3]s16; [5]s16; [7]u8; [8]s16 | 0x10,0x1c | - | src/main/EventScript_OpQueueUnitPositionMove.c:3; table 256 |
| 0x42 | 3 | EventScript_OpSyncUnitActorDirectionAndPlacement | [2]u8 | 0x10 | - | src/main/EventScript_OpSyncUnitActorDirectionAndPlacement.c:5; table 257 |
| 0x43 | 2 | EventScript_OpBeginOverlayLoadHandshakeAndWait | - | 0x18 | - | src/main/EventScript_OpBeginOverlayLoadHandshakeAndWait.c:3; table 258 |
| 0x44 | 4 | EventScript_OpSetUnitOpacityEnabled | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_OpSetUnitOpacityEnabled.c:5; table 259 |
| 0x45 | 7 | EventScript_OpSetUnitAppearance | [2]u8; [3]u8; [4]u8; [5]u8; [6]u8 | 0x10,0x13 | - | src/main/EventScript_OpSetUnitAppearance.c:5; table 260 |
| 0x46 | 4 | EventScript_OpSetPaletteTransform | [2]u8; [3]u8 | 0x10,0x15 | - | src/main/EventScript_OpSetPaletteTransform.c:7; table 261 |
| 0x47 | 4 | EventScript_OpSetUnitDepthOffset | [2]u8; [3]s8 | 0x10 | - | src/main/EventScript_OpSetUnitDepthOffset.c:4; table 262 |
| 0x48 | 3 | EventScript_OpStartCurrentEfxSequence | [2]u8 | 0x10 | - | src/main/EventScript_OpStartCurrentEfxSequence.c:5; table 263 |
| 0x49 | 6 | EventScript_OpPlayUnitAnimationWithLayerPalettes | [2]u8; [3]u16; [5]u8 | 0x10,0x1c | - | src/main/EventScript_OpPlayUnitAnimationWithLayerPalettes.c:6; table 264 |
| 0x4a | 3 | EventScript_OpSetRemappedSceneActionMode | [2]u8 | 0x10 | - | src/main/EventScript_OpSetRemappedSceneActionMode.c:3; table 265 |
| 0x4b | 7 | EventScript_OpCreateTemplateChoiceWindow | [2]u16; [4]u8; [5]u8; [6]u8 bits; via EventScript_CreateChoiceWindowTask | 0x13 | - | src/main/EventScript_OpCreateTemplateChoiceWindow.c:3; table 266 |
| 0x4c | 2 | EventScript_OpApplyEntryGroupResult | - | 0x10 | - | src/main/EventScript_OpApplyEntryGroupResult.c:10; table 267 |
| 0x4d | 3 | EventScript_OpSetOrClearCurrentSceneEntryMapping | [2]u8 | 0x10 | - | src/main/EventScript_OpSetOrClearCurrentSceneEntryMapping.c:4; table 268 |
| 0x4e | 5 | EventScript_OpSetTransitionEntryAndQueuedScript | [2]u16; [4]u8 | 0x10 | - | src/main/EventScript_OpSetTransitionEntryAndQueuedScript.c:4; table 269 |
| 0x4f | 8 | EventScript_OpApplyAuxPlaybackPositions | [2]u8; [3]u8; [4]u8; [5]u8; [6]u8; [7]u8 | 0x10 | - | src/main/EventScript_OpApplyAuxPlaybackPositions.c:7; table 270 |
| 0x50 | 3 | EventScript_OpReleaseSavedAuxPlaybackNode | [2]u8 | 0x10 | - | src/main/EventScript_OpReleaseSavedAuxPlaybackNode.c:4; table 271 |
| 0x51 | 5 | EventScript_OpQueryUnaryValue | [2]u8; [3]u16 | 0x10 | - | src/main/EventScript_OpQueryUnaryValue.c:4; table 272 |
| 0x52 | 11 | EventScript_OpCallVmFunction | [2]u8; [3]u8; [4]u8; [5]s16; [7]s16; [9]s16 | 0x10 | - | src/main/EventScript_OpCallVmFunction.c:8; table 273 |
| 0x53 | 5 | EventScript_OpSelectUnitFacing | [2]u8; [3]u8; [4]u8 | 0x10,0x1c | - | src/main/EventScript_OpSelectUnitFacing.c:11; table 274 |
| 0x54 | 3 | EventScript_OpPlayMenuEffect | [2]u8 | 0x10 | - | src/main/EventScript_OpPlayMenuEffect.c:3; table 275 |
| 0x55 | 5 | EventScript_OpConcatenatePathsAndQueueUnitMove | [2]u8; [3]u8 bits; [4]u8 bits | 0x10,0x1d | - | src/main/EventScript_OpConcatenatePathsAndQueueUnitMove.c:5; table 276 |
| 0x56 | 5 | EventScript_OpUpdateSavedTileFlagRectangle | [2]u8 bits; [3]u8 bits; [4]u8 bits | 0x10 | - | src/main/EventScript_OpUpdateSavedTileFlagRectangle.c:3; table 277 |
| 0x57 | 4 | EventScript_OpAssignOrClearUnitSelector | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_OpAssignOrClearUnitSelector.c:4; table 278 |
| 0x58 | 3 | EventScript_OpDeferFilteredBattleUnitRemovalUntilQueuesEmpty | [2]u8 | 0x1e | - | src/main/EventScript_OpDeferFilteredBattleUnitRemovalUntilQueuesEmpty.c:3; table 279 |
| 0x59 | 7 | EventScript_OpCreateMessageWindowTask | [2]u16; [4]u8 bits; [6]u8; unproven 5; via EventScript_CreateMessageWindowTask (implicit) | 0x13 | - | src/main/EventScript_OpCreateMessageWindowTask.c:3; table 280 |
| 0x5a | 3 | EventScript_OpWaitForEffectSignaledUnit | [2]u8 | 0x10,0x22 | - | src/main/EventScript_OpWaitForEffectSignaledUnit.c:4; table 281 |
| 0x5b | 3 | EventScript_OpSetActorPaletteEffectsAndWait | [2]u8 | 0x15 | - | src/main/EventScript_OpSetActorPaletteEffectsAndWait.c:6; table 282 |
| 0x5c | 5 | EventScript_OrUnitFlags | [2]u8; [3]u16 | 0x10 | - | src/main/EventScript_OrUnitFlags.c:6; table 283 |
| 0x5d | 4 | EventScript_OpSetTileFlagGridPrefixByte | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_OpSetTileFlagGridPrefixByte.c:3; table 284 |
| 0x5e | 5 | EventScript_OpSetUnitVisualTaskAndWait | [2]u8; [3]u8; [4]u8 | 0x16 | - | src/main/EventScript_OpSetUnitVisualTaskAndWait.c:6; table 285 |
| 0x5f | 3 | EventScript_OpInterruptOrRestoreMapEfxSequence | [2]u8 | 0x10 | - | src/main/EventScript_OpInterruptOrRestoreMapEfxSequence.c:5; table 286 |
| 0x60 | 10 | EventScript_OpCreateEfxOffsetMoveTask | [2]u16; [4]u16; [6]u16; [8]u16; via EventScript_CreateEffectPositionOffsetTask (implicit) | 0x13 | - | src/main/EventScript_OpCreateEfxOffsetMoveTask.c:3; table 287 |
| 0x61 | 5 | EventScript_OpCreateUnitRemovalTask | [2]u8; [3]u8; [4]u8; via EventScript_CreateUnitRemovalTask (implicit) | 0x13 | - | src/main/EventScript_OpCreateUnitRemovalTask.c:3; table 288 |
| 0x62 | 8 | EventScript_Op62NoOp | unproven 2,3,4,5,6,7 | 0x10 | - | src/main/EventScript_Op62NoOp.c:2; table 289 |
| 0x63 | 9 | EventScript_OpCreateUnitEntranceTask | [2]u8; [3]u8; [4]u8; [5]u8; [6]u8; [7]u8; [8]u8 bits; [9]u8; reads beyond length: 9; via EventScript_CreateUnitEntranceTask (implicit) | 0x13 | - | src/main/EventScript_OpCreateUnitEntranceTask.c:3; table 290 |
| 0x64 | 6 | EventScript_OpBranchOnSaveFlag | [2]u16; [4]s16 branch | 0x10 | branch (src/main/EventScript_OpBranchOnSaveFlag.c:8) | src/main/EventScript_OpBranchOnSaveFlag.c:3; table 291 |
| 0x65 | 9 | EventScript_OpBranchOnValueComparison | [2]u32; [6]u8; [7]s16 branch | 0x10 | branch (src/main/EventScript_OpBranchOnValueComparison.c:7) | src/main/EventScript_OpBranchOnValueComparison.c:4; table 292 |
| 0x66 | 9 | EventScript_OpBranchOnUnitOrSceneCondition | [2]u16; [4]u16; [6]u8; [7]s16 branch | 0x10 | branch (src/main/EventScript_OpBranchOnUnitOrSceneCondition.c:5) | src/main/EventScript_OpBranchOnUnitOrSceneCondition.c:3; table 293 |
| 0x67 | 2 | EventScript_OpClearTrackedEfxSequences | - | 0x10 | - | src/main/EventScript_OpClearTrackedEfxSequences.c:3; table 294 |
| 0x68 | 4 | EventScript_OpCreateTrackedEfxInstance | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_OpCreateTrackedEfxInstance.c:13; table 295 |
| 0x69 | 3 | EventScript_OpWaitTrackedCommonEfxSequence | [2]u8 | 0x10,0x16 | - | src/main/EventScript_OpWaitTrackedCommonEfxSequence.c:4; table 296 |
| 0x6a | 3 | EventScript_OpTryReleaseTrackedEfxByKey | [2]u8 | 0x10 | - | src/main/EventScript_OpTryReleaseTrackedEfxByKey.c:4; table 297 |
| 0x6b | 4 | EventScript_OpStartTrackedCommonEfxSequence | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_OpStartTrackedCommonEfxSequence.c:4; table 298 |
| 0x6c | 5 | EventScript_OpWriteSavedThreeBitValue | [2]u16; [4]u8 | 0x10 | - | src/main/EventScript_OpSetSavedEntryResultCode.c:3; table 299 |
| 0x6d | 2 | EventScript_OpLoadSubTilemaps | - | 0x15 | - | src/main/EventScript_OpLoadSubTilemaps.c:4; table 300 |
| 0x6e | 3 | EventScript_OpLoadOrReleaseSignalTexture | [2]u8 | 0x10,0x15 | - | src/main/EventScript_OpLoadOrReleaseSignalTexture.c:8; table 301 |
| 0x6f | 2 | EventScript_OpMarkEligibleUnitsForEntryPlacement | - | 0x10 | - | src/main/EventScript_OpMarkEligibleUnitsForEntryPlacement.c:3; table 302 |
| 0x70 | 2 | EventScript_OpPlaceMarkedRosterUnitsAndWait | - | 0x10,0x15 | - | src/main/EventScript_OpPlaceMarkedRosterUnitsAndWait.c:4; table 303 |
| 0x71 | 4 | EventScript_OpAddClampedSavedValue | [2]s16 | 0x10 | - | src/main/EventScript_OpAddClampedSavedValue.c:3; table 304 |
| 0x72 | 3 | EventScript_OpSetWorldMapShipLineTravelMode | [2]u8 | 0x10 | - | src/main/EventScript_OpSetWorldMapShipLineTravelMode.c:3; table 305 |
| 0x73 | 3 | EventScript_OpConfigureFullscreenOverlay | [2]u8 | 0x10 | - | src/main/EventScript_OpConfigureFullscreenOverlay.c:4; table 306 |
| 0x74 | 3 | EventScript_OpSetMapObjectAuxPlaybackEnabled | [2]u8 | 0x10 | - | src/main/EventScript_OpSetMapObjectAuxPlaybackEnabled.c:3; table 307 |
| 0x75 | 3 | EventScript_OpRemoveMapObjectByIndex | [2]u8 | 0x10 | - | src/main/EventScript_OpRemoveMapObjectByIndex.c:3; table 308 |
| 0x76 | 4 | EventScript_OpSetUnitActorVisible | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_OpSetUnitActorVisible.c:5; table 309 |
| 0x77 | 3 | EventScript_OpStartUnitPresentationAndWait | [2]u8 | 0x2a | - | src/main/EventScript_OpStartUnitPresentationAndWait.c:4; table 310 |
| 0x78 | 5 | EventScript_OpConfigureMainScreenFadeAndWait | [2]u8; [3]u8; [4]u8 | 0x10,0x16 | - | src/main/EventScript_OpConfigureMainScreenFadeAndWait.c:4; table 311 |
| 0x79 | 8 | EventScript_OpPlaceConfiguredUnitAndWait | [2]u8 bits; [3]u8; [4]u8; [5]u8; [6]u16; [8]u8; reads beyond length: 8; via EventScript_PlaceUnitFromCompactCommand | 0x10,0x15 | - | src/main/EventScript_OpPlaceConfiguredUnitAndWait.c:4; table 312 |
| 0x7a | 6 | EventScript_OpCreateArgumentMessageWindowTask | [2]u8; [3]u16; [5]u8; via EventScript_CreateArgumentMessageWindowTask (implicit) | 0x13 | - | src/main/EventScript_OpCreateArgumentMessageWindowTask.c:3; table 313 |
| 0x7b | 5 | EventScript_OpAssociateEntrySlotUnit | [2]u16; [4]u8 | 0x10 | - | src/main/EventScript_OpAssociateEntrySlotUnit.c:5; table 314 |
| 0x7c | 6 | EventScript_OpQueueWeaponAnimation | [2]u8; [3]u8; [4]u8; [5]u8 | 0x10,0x17,0x1c | - | src/main/EventScript_OpQueueWeaponAnimation.c:10; table 315 |
| 0x7d | 5 | EventScript_OpUpdateAdjacentSavedTileFlags | [2]u8; [3]u8; [4]u8 | 0x10 | - | src/main/EventScript_OpUpdateAdjacentSavedTileFlags.c:6; table 316 |
| 0x7e | 2 | EventScript_OpDisableMainScreenFadeOverlay | - | 0x10 | - | src/main/EventScript_OpDisableMainScreenFadeOverlay.c:3; table 317 |
| 0x7f | 5 | EventScript_OpSetUnitAiProgramIndex | [2]u8; [3]u16 | 0x10 | - | src/main/EventScript_OpSetUnitAiProgramIndex.c:6; table 318 |
| 0x80 | 5 | EventScript_OpLoadUnitAnimationBindingsAndWait | [2]u8; [3]u16 | 0x10,0x1c | - | src/main/EventScript_OpLoadUnitAnimationBindingsAndWait.c:6; table 319 |
| 0x81 | 3 | EventScript_OpLoadCommonSoundBank | [2]u8 | 0x10,0x28 | - | src/main/EventScript_OpLoadCommonSoundBank.c:4; table 320 |
| 0x82 | 3 | EventScript_OpOpenFiveChoiceWindowAndWait | [2]u8 | 0x15 | - | src/main/EventScript_OpOpenFiveChoiceWindowAndWait.c:4; table 321 |
| 0x83 | 3 | EventScript_OpSetEfxSceneRuntimeState | [2]u8 | 0x10 | - | src/main/EventScript_OpSetEfxSceneRuntimeState.c:3; table 322 |
| 0x84 | 3 | EventScript_OpResetUnitTypeAndBaseProperties | [2]u8 | 0x10 | - | src/main/EventScript_OpResetUnitTypeAndBaseProperties.c:5; table 323 |
| 0x85 | 3 | EventScript_OpOpenSavedCounterAdjustmentWindowAndWait | [2]u8 | 0x15 | - | src/main/EventScript_OpOpenSavedCounterAdjustmentWindowAndWait.c:4; table 324 |
| 0x86 | 10 | EventScript_OpStartUnitEntranceAndWait | [2]u8; [3]u8; [4]u8; [5]u8; [6]u8; [7]u8; [8]u8 bits; [9]u8; via EventScript_CreateUnitEntranceTask (implicit) | 0x13 | - | src/main/EventScript_OpStartUnitEntranceAndWait.c:3; table 325 |
| 0x87 | 2 | EventScript_OpApplySceneUnitCountAndFlagChecks | - | 0x10 | - | src/main/EventScript_OpApplySceneUnitCountAndFlagChecks.c:3; table 326 |
| 0x88 | 3 | EventScript_OpRestoreSceneAndResumeScript | [2]u8 | 0x10,0x23 | measure (src/main/EventScript_OpRestoreSceneAndResumeScript.c:34); program (src/main/EventScript_OpRestoreSceneAndResumeScript.c:38) | src/main/EventScript_OpRestoreSceneAndResumeScript.c:29; table 327 |
| 0x89 | 9 | EventScript_OpPlaceUnitAndWaitForActorQueues | [2]u8 bits; [3]u8; [4]u8; [5]u8; [6]u16; [8]u8; via EventScript_PlaceUnitFromCompactCommand | 0x10,0x15 | - | src/main/EventScript_OpPlaceUnitAndWaitForActorQueues.c:4; table 328 |
| 0x8a | 5 | EventScript_OpSetOrClearEntryMapping | [2]u8; [3]u16 | 0x10 | - | src/main/EventScript_OpSetOrClearEntryMapping.c:3; table 329 |
| 0x8b | 2 | EventScript_OpStartSavedSubDisplaySetupAndWait | - | 0x21 | - | src/main/EventScript_OpStartSavedSubDisplaySetupAndWait.c:4; table 330 |
| 0x8c | 3 | EventScript_OpRemoveUnitToBackup | [2]u8 | 0x10 | - | src/main/EventScript_OpRemoveUnitToBackup.c:3; table 331 |
| 0x8d | 2 | EventScript_OpRestoreUnitFromBackup | - | 0x10 | - | src/main/EventScript_OpRestoreUnitFromBackup.c:3; table 332 |
| 0x8e | 4 | EventScript_OpPrepareTemplateUnitMenu | [3]u8; unproven 2 | 0x10 | - | src/main/EventScript_OpPrepareTemplateUnitMenu.c:5; table 333 |
| 0x8f | 3 | EventScript_OpStartNameEntry | [2]u8 | 0x15 | - | src/main/EventScript_OpStartNameEntry.c:6; table 334 |
| 0x90 | 3 | EventScript_Op90NoOp | unproven 2 | 0x10 | - | src/main/EventScript_Op90NoOp.c:2; table 335 |
| 0x91 | 3 | EventScript_OpSetSelectedUnitReadinessAboveOrderLeader | [2]u8 | 0x10 | - | src/main/EventScript_OpSetSelectedUnitReadinessAboveOrderLeader.c:4; table 336 |
| 0x92 | 3 | EventScript_OpOpenDefaultNumericWindowAndWait | [2]u8 | 0x15 | - | src/main/EventScript_OpOpenDefaultNumericWindowAndWait.c:4; table 337 |
| 0x93 | 2 | EventScript_OpCloseDefaultNumericWindowAndWait | - | 0x15 | - | src/main/EventScript_OpCloseDefaultNumericWindowAndWait.c:4; table 338 |
| 0x94 | 4 | EventScript_OpAdjustDefaultAnimatedNumberAndWait | [2]s16 | 0x15 | - | src/main/EventScript_OpAdjustDefaultAnimatedNumberAndWait.c:4; table 339 |
| 0x95 | 6 | EventScript_OpRequestWirelessOverlayCommand | [2]u32 | 0x10 | - | src/main/EventScript_OpRequestWirelessOverlayCommand.c:4; table 340 |
| 0x96 | 2 | EventScript_OpWaitForWirelessOverlayResult | - | 0x2b | - | src/main/EventScript_OpWaitForWirelessOverlayResult.c:2; table 341 |
| 0x97 | 8 | EventScript_OpBranchOnWirelessOverlayResultEquals | [2]u32; [6]s16 branch | 0x10 | branch (src/main/EventScript_OpBranchOnWirelessOverlayResultEquals.c:6) | src/main/EventScript_OpBranchOnWirelessOverlayResultEquals.c:3; table 342 |
| 0x98 | 4 | EventScript_OpPlaySelectedSoundEffect | [2]u8; unproven 3 | 0x10 | - | src/main/EventScript_OpPlaySelectedSoundEffect.c:4; table 343 |
| 0x99 | 3 | EventScript_OpStopSelectedSoundEffect | [2]u8 | 0x10,0x12 | - | src/main/EventScript_OpStopSelectedSoundEffect.c:4; table 344 |
| 0x9a | 6 | EventScript_OpFadeSelectedSoundEffectVolume | [2]u16; [4]u8; [5]u8 | 0x10,0x12 | - | src/main/EventScript_OpFadeSelectedSoundEffectVolume.c:4; table 345 |
| 0x9b | 4 | EventScript_OpSetPendingSceneResourceEntry | [2]u16 | 0x10 | - | src/main/EventScript_OpSetPendingSceneResourceEntry.c:4; table 346 |
| 0x9c | 2 | EventScript_OpStartCharaMakeAndWait | - | 0x15 | - | src/main/EventScript_OpStartCharaMakeAndWait.c:4; table 347 |
| 0x9d | 5 | EventScript_OpAssignSelectorToUnitAtTile | [2]u8; [3]u8; [4]u8 | 0x10 | - | src/main/EventScript_OpAssignSelectorToUnitAtTile.c:6; table 348 |
| 0x9e | 4 | EventScript_OpSetOrClearMessageImageOrderAndFlag | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_OpSetOrClearMessageImageOrderAndFlag.c:4; table 349 |
| 0x9f | 4 | EventScript_OpClearFlaggedEntryDayCountdown | [2]u16 | 0x10 | - | src/main/EventScript_OpClearFlaggedEntryDayCountdown.c:4; table 350 |
| 0xa0 | 5 | EventScript_OpLearnUnitAbility | [2]u8; [3]u16 | 0x10 | - | src/main/EventScript_OpLearnUnitAbility.c:6; table 351 |
| 0xa1 | 3 | EventScript_OpSelectMessageRecord | [2]u8 | 0x10 | - | src/main/EventScript_OpSelectMessageRecord.c:4; table 352 |
| 0xa2 | 2 | EventScript_OpWaitForResourceAndActorQueues | - | 0x15 | - | src/main/EventScript_OpWaitForResourceAndActorQueues.c:3; table 353 |
| 0xa3 | 3 | EventScript_OpAdvanceCalendarDays | [2]u8 | 0x10 | - | src/main/EventScript_OpAdvanceCalendarDays.c:3; table 354 |
| 0xa4 | 2 | EventScript_OpReleaseSceneResourcesAndWaitForShutdown | - | 0x15 | - | src/main/EventScript_OpReleaseSceneResourcesAndWaitForShutdown.c:4; table 355 |
| 0xa5 | 2 | EventScript_OpSetSecondarySaveBitFourteen | - | 0x10 | - | src/main/EventScript_OpSetSecondarySaveBitFourteen.c:4; table 356 |
| 0xa6 | 4 | EventScript_OpSetUnitDisplacementBlockFlag | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_OpSetUnitDisplacementBlockFlag.c:5; table 357 |
| 0xa7 | 3 | EventScript_OpDuckStreamVolume | [2]u8 | 0x10,0x12 | - | src/main/EventScript_OpDuckStreamVolume.c:5; table 358 |
| 0xa8 | 3 | EventScript_OpWaitUnitActorQueue | [2]u8 | 0x1c | - | src/main/EventScript_OpWaitUnitActorQueue.c:3; table 359 |
| 0xa9 | 2 | EventScript_OpShowAllActorsOpaque | - | 0x10 | - | src/main/EventScript_OpShowAllActorsOpaque.c:3; table 360 |
| 0xaa | 5 | EventScript_OpSetUnitAiProgramOverride | [2]u8; [3]s8; [4]s8 | 0x10 | - | src/main/EventScript_OpSetUnitAiProgramOverride.c:7; table 361 |
| 0xab | 2 | EventScript_OpStartSaveWriteOverlayAndWait | - | 0x15 | - | src/main/EventScript_OpStartSaveWriteOverlayAndWait.c:4; table 362 |
| 0xac | 3 | EventScript_OpSetReadChunkSizeAfterPendingReads | [2]u8 | 0x2c | - | src/main/EventScript_OpSetReadChunkSizeAfterPendingReads.c:3; table 363 |
| 0xad | 3 | EventScript_OpADNoOp | unproven 2 | 0x10 | - | src/main/EventScript_OpADNoOp.c:2; table 364 |
| 0xae | 3 | EventScript_OpStartOrRequestInputFadeOutTaskExit | [2]u8 | 0x10,0x15 | - | src/main/EventScript_OpStartOrRequestInputFadeOutTaskExit.c:4; table 365 |
| 0xaf | 3 | EventScript_OpStartWorldMapMusicChange | [2]u8 | 0x29 | - | src/main/EventScript_OpStartWorldMapMusicChange.c:3; table 366 |
| 0xb0 | 6 | EventScript_OpQueueUnitAnimation | [2]u8; [3]u16; [5]u8 | 0x1c | - | src/main/EventScript_OpQueueUnitAnimation.c:6; table 367 |
| 0xb1 | 3 | EventScript_QueueUnitAnimationWait | [2]u8 | 0x1c | - | src/main/EventScript_QueueUnitAnimationWait.c:4; table 368 |
| 0xb2 | 3 | EventScript_OpSetEntryResultRosterFallbackRequested | [2]u8 | 0x10 | - | src/main/EventScript_OpSetEntryResultRosterFallbackRequested.c:3; table 369 |
| 0xb3 | 7 | EventScript_OpCreateCustomArgumentMessageWindowTask | [2]u16; [4]u16; [6]u8; via EventScript_CreateCustomArgumentMessageWindowTask (implicit) | 0x13 | - | src/main/EventScript_OpCreateCustomArgumentMessageWindowTask.c:3; table 370 |
| 0xb4 | 2 | EventScript_OpReleaseCurrentActionList | - | 0x10 | - | src/main/EventScript_OpReleaseCurrentActionList.c:3; table 371 |
| 0xb5 | 3 | EventScript_OpClearUnitEntryPlacementFlag | [2]u8 | 0x10 | - | src/main/EventScript_OpClearUnitEntryPlacementFlag.c:3; table 372 |
| 0xb6 | 2 | EventScript_OpSetStaffRollReturnToTitle | - | 0x10 | - | src/main/EventScript_OpSetStaffRollReturnToTitle.c:3; table 373 |
| 0xb7 | 4 | EventScript_OpSetUnitAlphaFactorLocked | [2]u8; [3]u8 | 0x10 | - | src/main/EventScript_OpSetUnitAlphaFactorLocked.c:4; table 374 |
| 0xb8 | 4 | EventScript_StoreMatchingUnitCount | [2]u16 | 0x10 | - | src/main/EventScript_StoreMatchingUnitCount.c:4; table 375 |

## Acceptance

`python3 tools/eventscript.py check` (run from the worktree root, with the
ROM at `baserom.nds` or `$FFTA2_ROM`) exits 1 on any failure. The
numbers for the USA ROM:

- Opcodes: 185. Every handler has a C body. 11 operand bytes are unproven.
  Three handlers have reads past `byteLength` (above).
- ev_all: 1116 entries. 966 are scripts, 60 are 4-byte absent markers, 18
  are empty and 72 are type 7 (unreadable).
- ev_all bytes: 2822392, every one accounted:

  | category | bytes |
  |---|---|
  | header | 15456 |
  | unread header copy | 432 |
  | message data | 0 |
  | secondary | 0 |
  | indexed table | 11560 |
  | indexed code | 1220219 |
  | indexed padding | 2105 |
  | scripts table | 7532 |
  | scripts code | 1559902 |
  | scripts data (path lists) | 3242 |
  | scripts data, unreferenced | 62 |
  | scripts padding | 1642 |
  | absent markers | 240 |
  | unaccounted | **0** |

- Commands: 468505, with 0 unknown opcodes.
- Targets: 204356 jump, branch and fork targets, all on a command of their
  section. Every table entry is on a command.
- Data: 226 data pointers into 181 path lists, plus 6 unreferenced lists.
- Every swept start is an entry or a target.
- Every segment ends at a terminator (`OpEnd`/`OpEndThread`) or a
  `JumpRelative`, followed only by 0xff fill (3747 bytes) or by the
  section end.
- EnqueueScript: 2197 uses. 89 name an id at or past the enqueuing
  file's own script-table count, all from indexed programs (by id minus
  count: +0 62, +1 6, +2 8, +3 5, +4 2, +5 4, +9 1, +11 1). They are
  reported, not failed. What the queue runs for them is untraced (open
  question below).
- Both paks tile: the entries' stored bytes sum to the pak size
  (2822392 and 51136), the idx layout has no problems, and the 72 type-7
  entries store 0 bytes. So the per-file accounting covers every byte of
  ev_all.pak.

`check` fails on any of these:
- a handler without a C body, or a table with no terminator;
- an unknown opcode;
- a target or table entry off a command;
- an unaccounted byte;
- a segment that does not end at a terminator or jump;
- a swept start that is neither an entry nor a target;
- a pak that does not tile;
- a btscr program failing the scriptvm checks, or an unresolved native.
- btscr_all: 512 entries, 22 ScriptVm programs and 490 empty. 51136
  bytes. Every program passes `scriptvm.Program` header, sweep, target and
  function-tree checks, and all native ids resolve through the `event`
  chain.
- CallVmFunction: 11637 uses of 11 function ids. Every id is a function
  of at least one btscr program. The pairing of event file and btscr
  entry is not checked.

## Open questions

- The entry count of both offset tables is inferred, as noted above.
- The pairing of event file and btscr program, and so which ScriptVm
  functions a CallVmFunction id names, is data-driven
  (`EventScript_GetSavedResourceSelection` fields 1-3).
- What the secondary section (base[1]) was for: its consumer ignores the
  argument, and it is empty in the ROM.
- The 0xff alignment fill and the duplicated header in 27 files are
  observed only.
- The meaning of most operands beyond their C type. Several operands
  accept values >= 0xc4 as save-variable indirections, for example
  EventScript_CreateUnitEntranceTask.c:16, 27-30; the table does not mark
  them.
- The 89 EnqueueScript ids at or past the script count (all in indexed
  programs). Whether another file is loaded before the queue runs them,
  or the ids index past the table, is not traced.
- Indexed tables of 1 or 2 entries, while `EventScript_ProcessSceneAction`
  can index up to 5. Whether those calls are reached for such files is
  not traced.
