# Battle AI programs (battle/ai/ai%4.4d.sbn)

A computer-controlled unit's turn is decided by one ScriptVm program. The
C does the heavy evaluation (influence grid, ability records, candidate
scoring); the program is the policy that strings those natives together
and queues the resulting commands. Format: docs/formats/scriptvm.md.

Reproduce: `python3 tools/scriptvm.py pseudo battle/ai/ai0000.sbn`,
`python3 tools/scriptvm.py natives ai`; the per-program table below is
generated from `scriptvm.py` (counts of native call sites).

## Selection and start

- Program id: `Battle_ResolveUnitAiProgramIndex` (src/main/BattleUnitAiRuntime.c:119-134)
  returns battle slot property 0x39 of the unit; unless that value is 2,
  3, 0x12 or 0x13, unit flag 0xa forces 0 and flag 0x1d or 0x1e forces
  0xff. The path is printed with gBattleUnitAiProgramPathFormatStorage
  (`battle/ai/ai%4.4d.sbn`) and loaded blocking
  (BattleUnitAiRuntime.c:234-236). Property 0x39 is the u16 at
  battle slot +0x18 (BattleSlot_GetProperty.c:13,34), which the event
  opcode `EventScript_OpSetUnitAiProgramIndex` writes from command bytes
  3-4 (EventScript_OpSetUnitAiProgramIndex.c); `EventScript_OpSetUnitAiProgramOverride`
  sets a separate override pair (Battle_SetUnitAiProgramOverride).
- Callers: `Battle_SelectUnitCommand.c:38-48` for a unit with automatic
  command input (control flags bit 1 and 2 copied from the command
  selection flags, bit 4 always set), and `ScriptBuiltin_SelectUnitDirection.c:38-40`
  (flags = 4, the end-of-turn facing).
- `Battle_InitializeUnitAiRuntime` (src/main/BattleUnitAiRuntime.c:143-)
  also acquires the calc runtime (:56, so hit and damage previews come
  from the calc programs of spcalc.md), waits for the unit's tile search
  (:57-69), fills a per-tile random byte (:81-87), clears control bit 1
  for unit flag 0x20 (:90) and bit 2 for flags 0x1f/0x46 (:91-92), sets bit
  8 when `Battle_HasFilteredUnitWithTable20Record204Flag` (:93), and derives
  a score roll scale from the mean of a resource (property 0x1d) over a
  unit sample that depends on flags 0x1d/0x1e (:94-133).
- `Battle_InitializeAndRunUnitAiScript` (src/main/BattleUnitAiRuntime.c:480-500)
  runs on a worker thread (BattleUnitAiRuntime.c:294): it builds
  the influence grid, the ability evaluation records (at most 0x20,
  :29-30, randomised and sorted), marks distant and excess candidates
  (:31-32), stores the unit's property 0x1f, rebinds the low runtime VM to
  `Battle_DispatchUnitAiGameDataNative` (:34), binds the program with
  `Battle_DispatchAiVmNative` and 0x1000 stack words (:36) and enters it
  at the header entry offset with two arguments (:37): `arg0` = the unit,
  `arg1` = the control flags.

All 32 AI programs have no function table (`scriptvm.py list`, fn = 0):
everything starts at the entry offset.

## What a program can do

Commands (queued into the battle action command list):

| id | native | effect | src |
|---|---|---|---|
| 0x500 | ScriptBuiltin_RequestAiUnitMoveOrTurn(x, y) | move to a tile | src/main/ScriptBuiltin_RequestAiUnitMoveOrTurn.c |
| 0x501 | ScriptBuiltin_QueueAiUnitTurn(dir) | face a direction; the value is stored unchanged (Battle_QueueAiUnitTurn.c:2-10) | src/main/ScriptBuiltin_QueueAiUnitTurn.c |
| 0x502 | ScriptBuiltin_QueueAiAbilityAction(ability, x, y) | use an ability on a tile | src/main/ScriptBuiltin_QueueAiAbilityAction.c |
| 0x503 | ScriptBuiltin_ResetCurrentActionCommands() | drop queued commands | src/main/ScriptBuiltin_ResetCurrentActionCommands.c |

Programs pass directions 0-3 (random in ai0019), the unit's current
facing (battle slot property 48, ai0003, ai0030), 254 (ai0018) and 255
(most programs, as the last command). What 254 and 255 mean to the
command consumer is not proven here.

Queries and selectors (`scriptvm.py natives ai` has every id with its
file:line): unit lists 0x510/0x511 (`UnitList_BuildFilteredSortedBattleUnits`),
ability lists 0x520-0x529 (build by filter, sort, find, remove, count;
the list is the C-built evaluation records), grid 0x540-0x546 (sorted
grid coordinates, scored target tiles, ability origin tiles, tile list
levels), destinations 0x550/0x551/0x572/0x578/0x579/0x57a, action
candidates 0x560-0x568 (build for units, score and sort with a mode,
read, working tile and unit), selectors 0x570 (ability and position; the
result code is 1 = move and act, 2 = act in place, 3 = move only, judging
by the commands each program queues for each code), 0x574 (paired
abilities), 0x575, 0x577, 0x57b (for a target unit); plus 0x563
(evaluation flags written by `Battle_BuildUnitAiAbilityEvaluationRecords`,
runtime +0x78) and 0x571 (direction toward a filtered unit or random).
Every id falls back to the GameData chain (unit properties, flags, item
and ability fields) and the ScriptVm builtins (random, save flags).

## The programs

32 files: ids 0-6, 12-20, 22, 26-28, 30-39, 254, 255
(`scriptvm.py list`; names inferred by family over ids 0-9999, see
scriptvm.md). Which ids units actually carry is data: the event scripts
set only 31, 39 and 255 (`EventScript_OpSetUnitAiProgramIndex`, operand
bytes 3-4, from `eventscript.py dump`); the rest come from unit data owned
by `types`. Native
call sites per group; "gates" are the `arg1 & N` tests in the program:

| program | bytes | insns | gates | move | turn | act | unit lists | ability list ops | grid | destination queries | candidates | selectors | GameData ids |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| ai0000 | 896 | 208 | 2 3 | 3 | 4 | 2 | - | 1 | - | 1 | 3 | 1 | - |
| ai0001 | 2400 | 512 | 2 | 1 | 1 | - | 2 | - | 4 | 1 | - | - | 1 4 619 61b 662 |
| ai0002 | 1264 | 279 | - | - | 1 | - | 2 | - | - | - | - | - | 1 4 619 61b 662 |
| ai0003 | 80 | 19 | - | - | 1 | - | - | - | - | - | - | - | 663 |
| ai0004 | 3904 | 869 | 1 3 | 7 | 9 | 4 | 2 | 1 | 3 | 1 | 4 | 2 | 1 4 615 616 619 61b 662 |
| ai0005 | 2960 | 678 | 1 2 3 | 7 | 11 | 6 | - | 2 | - | 1 | 7 | 3 | 4 615 616 662 |
| ai0006 | 1904 | 443 | 1 2 3 | 5 | 9 | 4 | - | 1 | - | 1 | 3 | 2 | 615 616 662 |
| ai0012 | 816 | 175 | 1 | - | 1 | 2 | - | 1 | - | - | 4 | 2 | - |
| ai0013 | 1040 | 228 | 1 | - | 1 | 2 | - | 2 | - | - | 6 | 2 | 615 616 |
| ai0014 | 3152 | 692 | 1 2 3 | 10 | 8 | 4 | 2 | 1 | - | 4 | 5 | 4 | 1 624 662 |
| ai0015 | 4864 | 1068 | 1 2 3 | 13 | 11 | 6 | 2 | 3 | - | 6 | 11 | 6 | 1 4 615 616 624 662 |
| ai0016 | 1472 | 325 | 1 3 | 4 | 6 | 2 | - | 1 | - | 1 | 5 | 2 | - |
| ai0017 | 1648 | 363 | 1 3 | 4 | 6 | 2 | - | 1 | - | 1 | 4 | 1 | 615 616 |
| ai0018 | 64 | 12 | - | - | 1 | - | - | - | - | - | - | - | - |
| ai0019 | 80 | 17 | - | - | 1 | - | - | - | - | - | - | - | 4 |
| ai0020 | 1712 | 386 | 1 | - | 5 | 3 | - | 3 | - | - | 4 | 2 | 615 616 620 662 663 66f 68f |
| ai0022 | 4448 | 1025 | 1 | - | 12 | 1 | 2 | 11 | - | 1 | 8 | 3 | 4 604 615 616 662 663 66f 68f 6a0 6af |
| ai0026 | 2768 | 618 | 3 | 4 | 6 | 4 | 1 | 7 | - | - | 4 | 2 | 620 662 66d 726 |
| ai0027 | 1856 | 431 | 1 3 | 4 | 7 | 4 | - | 4 | - | 2 | 2 | 1 | 615 616 662 66f |
| ai0028 | 2688 | 608 | 1 2 3 | 5 | 7 | 4 | 2 | 3 | - | 1 | 8 | 2 | 4 615 616 |
| ai0030 | 176 | 41 | - | - | 1 | 1 | - | - | - | - | - | - | 30 663 |
| ai0031 | 3248 | 748 | 1 3 | 5 | 8 | 4 | - | 8 | - | 2 | 6 | 1 | 4 615 616 620 662 66f 68f |
| ai0032 | 4848 | 1116 | 1 | - | 10 | 8 | 3 | 19 | - | - | 9 | 4 | 4 604 615 616 620 629 662 66f 68f |
| ai0033 | 3648 | 828 | 1 3 | 9 | 7 | 8 | 2 | 8 | - | 1 | 15 | 4 | 4 615 616 626 |
| ai0034 | 560 | 123 | 2 | 1 | 2 | - | 2 | - | - | 1 | - | - | 626 |
| ai0035 | 2912 | 648 | 1 | - | 8 | 5 | 3 | 3 | - | - | 1 | 2 | 4 662 66f 68f |
| ai0036 | 2512 | 585 | 1 | - | 7 | 3 | - | 8 | - | - | 6 | 1 | 4 615 616 620 662 66f 68f |
| ai0037 | 1840 | 402 | 2 | 3 | 4 | 3 | - | 1 | - | 1 | 2 | 2 | 1 662 66f |
| ai0038 | 3024 | 663 | 1 2 | 6 | 7 | 1 | 3 | 2 | - | 2 | 3 | 2 | 626 66f 68f |
| ai0039 | 1888 | 413 | 2 | 3 | 4 | 3 | - | 1 | - | 1 | 3 | 2 | 1 662 66f |
| ai0254 | 7296 | 1637 | 1 2 3 | 11 | 11 | 10 | 3 | 5 | - | 4 | 25 | 6 | 4 615 616 617 620 662 66f 68f |
| ai0255 | 10864 | 2389 | 1 2 3 8 | 10 | 9 | 9 | 5 | 9 | 1 | 4 | 34 | 6 | 4 615 616 617 620 662 663 66f 68f 6a0 6af |

Reading the table (each statement is a property of the bytecode):

- Facing only: ai0003 (keep the current facing), ai0018 (254), ai0019
  (random 0-3), ai0030 (ability 630 at (0, 0) when save flag 53 is set,
  then keep facing). ai0002 turns toward the nearest unit of list filter 2
  (Manhattan distance on tile positions) and never moves or acts.
- Act, never move (no 0x500): ai0012, ai0013, ai0020, ai0022, ai0032,
  ai0035, ai0036. ai0012: if `arg1 & 1`, build ability list filter 1,
  candidates for mode 3, score modes 0 and 7, select (6, 4, 1); if that
  gives code 2 act, else rescore mode 6 and try (6, 4, 255); finally face
  255.
- Move, never act (no 0x502): ai0001 and ai0034, both driven by unit
  lists (and grid queries in ai0001).
- Move and act: the rest. ai0000 is the minimal form: nothing allowed
  (`arg1 & 3` == 0) -> face toward a unit (0x571); ability list filter 2,
  candidates mode 3, score modes 0 and 6, select (8, 0, 4) and queue move
  and/or act by the result code; else, when moving is allowed (`arg1 & 2`),
  move to a reachable destination (0x572 with (0, -1)); face toward a unit.
- ai0254 and ai0255 are the general programs (largest, every native group).
  ai0255 is the one forced for units with flag 0x1d or 0x1e; it alone
  tests `arg1 & 8`. Its entry: no permissions -> face 255; move only ->
  0x572 (1, 3) then face; otherwise read the evaluation flags (0x563), with
  a 41 percent roll (`rand % 100 <= 40`) try one helper first, then choose
  a strategy by evaluation flag bits 4, 1 and 2 (bit 1 also needs property
  31 above 15 or a coin flip).

The control-flag bits as the programs use them: `arg1 & 1` gates every
ability selection and `arg1 & 2` every move in ai0000, ai0012 and ai0255;
the C names them from the command selection flags (Battle_SelectUnitCommand.c:41-43).
That bit 1 means "has not acted" and bit 2 "has not moved" is inferred.

## Open questions

- The meaning of filter, mode and selector constants: they are arguments
  of the C evaluators (`Battle_BuildFilteredAiAbilityList`,
  `Battle_ScoreAndSortAiActionCandidates`, `Battle_SelectAiActionAbilityAndPosition`)
  and need those functions read case by case.
- Directions 254/255 in `Battle_QueueAiUnitTurn` and their consumer.
- Which units carry which program id (battle slot property 0x39 comes from
  unit templates or event scripts; `types` owns the template tables).
- Program names are family-inferred (bucket + natives); ids 7-11, 21,
  23-25 and 29 have no file in a bucket that satisfies the checks.
