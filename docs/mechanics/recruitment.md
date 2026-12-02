# Recruitment (how units enter the roster)

The C has three ways to put a record in the 24-slot unit roster at `gMainSaveBlock+0x80`:
setup-time creation from entry templates, an event-script menu that builds one unit from
an entry template and copies it in when the player confirms, and restoring the one-slot
backup. The C has no joining-chance roll. Whether a unit is offered, and from which
template, is decided by event-script commands (`EventScript_Op*` operands) and data. The
RNG (`Rand_NextU32`) only picks the generated name, the growth-stage jitter and the stat growth.

## Functions

| Function | Address | Role |
|---|---|---|
| `EventScript_OpPrepareTemplateUnitMenu` | main 0x0209f3a0 | event opcode 0x8e (4 bytes): template index = `cmd[3]`, party-menu entry mode 1 |
| `MenuUnitList_InitializeTemplateUnit` | ov011 0x02142f60 | builds the offered unit into `gMenuConstructedUnit` |
| `MenuUnitList_BuildEntries` | ov011 0x02142ffc | mode 1: adds the constructed unit as an extra, pre-selected list entry |
| `PartyMenu_HandleUnitRecordActionMessage` | ov011 0x02133140 | the confirm/dismiss state machine; calls the copy |
| `PartyMenu_CopySelectedUnitToRoster` | ov011 0x02140700 | capacity check, then copies 0x11c bytes into a free roster record |
| `EventScript_QueryPartyMenuRosterCopyComplete` | main 0x02113acc | event value query 0x1a: did the copy happen |
| `EventScript_PlaceTemplateUnitsAndObjects` | main 0x020966f0 | setup-time roster creation when called with `a=1` |
| `Setup_RunInitialEventSequence` | main 0x020da914 | caller with `a=1`; also `Setup_SequenceStep` ov002 0x02132fc0 |
| `Unit_FindOrCreateFromEventTemplate` | main 0x0209648c | template -> placement config; `b&0x3f != 0` -> roster |
| `UnitRoster_CreateUnit` | main 0x020ba924 | free pool-0 record, init, name reroll, equipment, number |
| `Unit_FindFreeRecord` | main 0x020b98a0 | pool 0 = roster (24 x 0x11c), 1 = aux (12 x 0x11c), 2 = compact (6 x 0x14) |
| `Unit_InitRecord` | main 0x020b9360 | fills a record from config + data tables, runs N growth steps |
| `Unit_GenerateNameMessageId` | main 0x020b92f4 | random generic name message id |
| `Unit_RerollDuplicateName` | main 0x020b96c0 | up to 0x2a rerolls against roster (and battle) names |
| `UnitRoster_CalculateBiasedGrowthAverage` | main 0x020b8c88 | mean roster growth stage + flag bias |
| `Unit_AdjustGeneratedGrowthStage` | main 0x020b8d64 | random -1/0/+1 jitter |
| `Unit_AdvanceGrowthStage` / `Unit_CalculateGrowthProperty` | main 0x020b9054 / 0x020b8ee0 | one growth step with random stat gains |
| `Unit_AssignNumber` | main 0x020ba740 | lowest unused roster number 1..24 |
| `EventScript_OpRemoveUnitToBackup` / `EventScript_OpRestoreUnitFromBackup` | main 0x0209f37c / 0x0209f390 | event opcodes 0x8c / 0x8d |
| `UnitRoster_RemoveUnitToBackup` / `UnitRoster_RestoreUnitFromBackup` | main 0x02098f4c / 0x02098fec | move one record to and from the backup slot |
| `Rand_NextU32` / `Rand_Init` | main 0x0201eb88 / 0x0201eb38 | the only RNG in the recruitment paths |

Opcode numbers come from the `{size, handler}` pairs at `gEventScriptOpcodeTable` (main 0x0211a33c;
`gEventScriptOpcodeHandlers` 0x0211a340 = the handler word). The handler for opcode `id` is at
0x0211a340+8*id, as read by `EventScriptDispatch.c:10`. relocs.txt: 0x0211a7b0 -> 0x0209f3a0 (0x8e),
0x0211a7a8 -> 0x0209f390 (0x8d), 0x0211a7a0 -> 0x0209f37c (0x8c). Value query 0x1a:
`gEventScriptValueQueries` (main 0x0211b8e0) +0x68 -> 0x02113acc, dispatched by
`EventScript_DispatchValueQuery.c:93`.

## State variables

| Symbol / address | What the C does with it |
|---|---|
| roster: `gMainSaveBlock` (0x0212b0a0) +0x80 = 0x0212b120, 24 x 0x11c | `UnitRoster_GetArray`; a slot is free when `Unit_GetProperty(u,6)` (record +6) == 0 |
| backup slot: 0x0212b120+0x1aa0 = 0x0212cbc0 | `UnitRoster_RestoreUnitFromBackup.c:23`, `UnitRoster_RemoveUnitToBackup.c:31,34` |
| `gMenuConstructedUnit` ov011 0x02143ccc | equals `gMenuUnitListRuntimeHeader` (ov011 0x02143ca8) +0x24, the `b24` extra entry in `MenuUnitListRuntime.c:649` |
| `gEventScriptState` (0x0212eed0) +0x1c = 0x0212eeec | menu template index (`EventScript_SetMenuUnitTemplateIndex.c`) |
| `gEventScriptState`+0x28 bit 0 = 0x0212eef8 | roster-copy-complete flag (`EventScript_SetPartyMenuRosterCopyComplete.c:2`) |
| `gPartyMenuEntryModeAndInitialUnitStorage` (0x0212ee9c) byte 0 | party menu entry mode; 1 = template offer |
| save flag 0x36 (`SaveData_GetFlag`) | when set, roster capacity is 23 instead of 24 |
| `gRngState` (0x02126004) | u64 s, m, a; `RandState.c:15-17` seeds s from u32 at 0x027ffc3c, m=0x5d588b656c078965, a=0x269ec3 |
| `gResourceLoadEntryDataPayloads` (0x02131448) [1] | entry template array, 0x3c-byte records (loaded from `gEntryDataPakPath` 0x0211d540 by `ResourceLoad_BeginEntryDataPairLoads(0,7)`) |

Record fields used here (from `Unit_GetProperty.c:22-32` and `Unit_InitRecord.c`): +5 template id (prop 4),
+6 unit type (prop 6), +9 number, +0xa flags u16 (prop 8), +0xc name message, bit 15 = fixed name (prop 9 = low 15 bits),
+0x1a growth stage (prop 0xe), +0x1c byte initialised to 0x32.

## Data tables

- Entry templates (above), fields used: +0 template id, +1 unit type, +2/+3 min/max growth stage,
  +4/+6/+8 name/label/help message overrides, +0xa/+0xb/+0xc tile x/y/direction, +0x1a byte,
  +0x24.. two ability ids and five equipment ids (`Unit_BuildPlacementConfigFromEventTemplate.c:14`).
  +0x3a bits: 0 -> unit flag 2, 1 -> creation mode 2 (else 1), 2 = skipped at battle placement,
  3 = created at setup (`EventScript_PlaceTemplateUnitsAndObjects.c:39-43`).
- `UnitTemplate_GetData` (main 0x020caff0): `SystemData_GetTable(0)`, 28-byte records, index = record
  template id clamped 0..0x71 (the asm at 0x020b93cc passes `ldrb r0,[r7,#5]`).
- `UnitType_GetData` (main 0x020cafb4): `SystemData_GetTable(1)`, 72-byte records, index clamped
  0..0xa2. `UnitData_GetProperty` maps property `p` to type-record offset `(p-0x4d)+1` for
  0x5a..0x7f, e.g. 0x7f (name pool) -> +0x33, 0x5f/0x60 -> +0x13/+0x14, 0x8c/0x8d -> +0x42 bits 4/5.

## Decision logic

Template offer (event opcode 0x8e), `EventScript_OpPrepareTemplateUnitMenu.c:6-9`:
```
menuUnitTemplateIndex = cmd[3]; rosterCopyComplete = 0; partyMenuEntryMode = 1
```
On the party-menu scene, state 12 (`MenuUnitListRuntime.c:826-834`) loads entry data (0,7) and calls
`MenuUnitList_InitializeTemplateUnit` (`MenuUnitListRuntime.c:578-586`):
```
t = entryTemplates[menuUnitTemplateIndex]
config = BuildPlacementConfigFromEventTemplate(t)
config.growthAdvanceCount = clamp(BiasedGrowthAverage(0), t[2], t[3])
InitRecord(gMenuConstructedUnit, config); RerollDuplicateName(gMenuConstructedUnit, 0)
LearnTemplateAbilities(gMenuConstructedUnit, t)
```
`MenuUnitListRuntime.c:646-652`: in mode 1 the constructed unit becomes the last list entry and is selected.
Confirm path, `PartyMenu_HandleUnitRecordActionMessage.c:202-219` and `PartyMenu_CopySelectedUnitToRoster.c:15-29`:
```
cap = 24; full = 2
if SaveData_GetFlag(0x36): cap = 23; full = 1
if UnitRoster_CountUnits() >= cap: msg = (full==1) ? 0xcb9d : 0xcb7c; actionRequestCode = 0xc
else: copy 0x11c bytes from selected entry unit into Unit_FindFreeRecord(0)
      Inventory_RegisterUnitEquipment(u,1); Unit_AssignNumber(u); rosterCopyComplete = 1
      msg = 0xcb7d; actionRequestCode = 0xa
```
With action code 0xc the handler first removes the selected roster unit (`:163`, phase 6) and then loops back to
phase 12 (`:238`). That is a dismiss-then-retry path. Its farewell message id is `0xbb80 + typeOrTemplate[0xb5] +
Rand_NextU32()%3` (`:145-147`).

Setup creation, `EventScript_PlaceTemplateUnitsAndObjects.c:38-50` with `a=1` (`Setup_RunInitialEventSequence.c:36`):
```
for i in 0..entryHeader[2]-1: if template[i].bit3: Unit_FindOrCreateFromEventTemplate(i, 1, x, y, dir)
```
`Unit_FindOrCreateFromEventTemplate.c:127-133`, branch for `b&0x3f != 0`:
```
cfg.growthStage = clamp(BiasedGrowthAverage(0), t.min, t.max)   // no jitter on this branch
u = UnitRoster_CreateUnit(cfg); LearnTemplateAbilities(u, t)
```
`UnitRoster_CreateUnit.c:13-20`: FindFreeRecord(0) (fails -> 0), InitRecord, RerollDuplicateName(u,0),
RegisterUnitEquipment(u,1), AssignNumber(u).

Biased average, `UnitRoster_CalculateBiasedGrowthAverage.c:24-52`: the mean of prop 0xe over occupied roster
records without flag 0x20 (1 if none), then +2 if flag 4, else +3 if flag 2, else +1 if flag 1; capped at 99.

`Unit_InitRecord.c:29-84`: clear 0x11c bytes (0x14 if flag 0x40) unless config flag 0x8000. If template id != 0,
type, name (|0x8000, fixed), label and help come from the template table. Otherwise type = config type and the
name is `Unit_GenerateNameMessageId`. Then `growthAdvanceCount` x `Unit_AdvanceGrowthStage` (stops when one returns 0),
`Unit_CopyConfigurationLoadout`, and bytes +0x1e..+0x25 from type props 0x6d..0x74.

Generic name, `Unit_GenerateNameMessageId.c:11-26`: `base + Rand_NextU32()%count`, with (base,count) =
(0x44,0xc6) for type prop 0x7f == 0 or other values, (0x119,0x95) for 1, and (0x1bd,0xcc) for 2.
Duplicate names, `Unit_RerollDuplicateName.c:38-99`: skipped for an empty record, a templated record, or a fixed
name. If another generic roster name (and battle-slot name when the argument is set) matches, the code draws up to
0x2a candidates and takes the first not in the collected list. Otherwise it keeps one more fresh draw.

Growth step, `Unit_AdvanceGrowthStage.c:19-45` and `Unit_CalculateGrowthProperty.c:17-59`: the stage goes +1 (cap 99).
Each of 7 stats is recomputed from type props (initial, growth): r = Rand%3; at stage 1 the gain is
`initial*10 + 0`, later it is `growth*10`, plus `growth` (plus 10 more when `growth%10 != 0`) when r==0, minus `growth` when r==1.
That sum /10 is added to the stat. Prop 0x11 (with 0x63/0x64) instead adds `initial` (stage 1, 100%) or 1 with
probability `growth`% (`Rand%100 < growth`). Clamps: primary 0..999 or 0..9999 (999 when unit flags 1 and 4 are clear
and flag 0x20 is clear), secondary 0..999, four stats 1..999, prop 0x11 0x32..0x95.

Battle-only creation (not roster; records go to pool 1 or 2 and are cleared by `Unit_RemoveFromBattle`):
`Unit_FindOrCreateAndPlaceFromConfig` (main 0x02093ea4) modes 1-3 -> pool 1, mode 4 -> pool 2. Mode 0 reuses a roster
unit of the same type. Callers: event opcode 0x24 `EventScript_OpCreateAndPlaceUnit`, 0x2f
`EventScript_OpPlaceTemplateUnitsAndObjectsAndWait` (`a` = 0 or 0x40), and `Battle_ResolveActionResults.c:829-842`
(ability effect op 0x0F, random template via `EventScript_ResolvePlacementTemplateIndex(0x7f)`, `Rand_NextU32()%count`).
That path adds `Unit_AdjustGeneratedGrowthStage` (`Rand%3`: 0 -> +1, 2 -> -1; +1 fixed when flags 1 and 2 are set).

## Rand callers in these paths

All of them use `Rand_NextU32`: `Unit_GenerateNameMessageId`, `Unit_CalculateGrowthProperty` (two draws),
`Unit_AdjustGeneratedGrowthStage`, `EventScript_ResolvePlacementTemplateIndex`, `PartyMenu_HandleUnitRecordActionMessage`
(dismiss message) and `UnitActor_GetOrCreate` (actor only). No other `Rand_*` function (`Rand_NextBelow`,
`Rand_NextModulo`, `Rand_NextU16`, ...) is reachable within 5 calls of any creation function (src call graph).

## Not recruitment

`Unit_CloneRecord` (main 0x02066eb0) copies 0x11c bytes into a pool-1 record, not a roster record (`Unit_CloneRecord.c:6-9`). Its only caller is `UnitActor_CreateForClonedUnit`.
`Unit_ChangeType` (main 0x020b89a0) re-runs `Unit_InitRecord` on an existing record (`Unit_ChangeType.c:21,51`). Its only caller is `PartyMenu_CommitUnitTypeChangeAndRefreshSprite`.
ov012 (`cha_make`) creates no unit. `CharaMakeRuntime.c:220-237` matches a key built from three choices
against 0x1b result records, adjusts the four save byte counters (`SaveData_AdjustByteCounterZero..Three`) and sets up
to five save flags. `ScriptBuiltin_OpenPartyMenuForUnit` (main 0x0206b250, battle native 0x164 in
`gBattleScriptBuiltinDispatchTable` 0x02119d20+0x2b8) opens the menu in mode 3, not mode 1.

## Open questions

- Which event scripts issue opcode 0x8e, and with which template indices and conditions: unknown. That is
  event bytecode (`event/rom/ev_all.pak`); settle it with the event-script disassembler.
- What sets `actionRequestCode` (8, 0xc or other) before phase 12: unknown. Trace the writers of
  `PartyMenuRecordActionWindowAccess+0x8c` in ov011.
- What save flag 0x36 means (it reserves one roster slot): unknown. `tools/play.py read` of the flag array, or
  find its setter.
- Whether prop 0xe "growth stage" is the displayed level: unknown. Read record +0x1a of a roster unit live
  (0x0212b120 + 0x11c*n + 0x1a).
- Only `.c` files containing the literal 0x11c were searched for record copies. A whole-struct
  assignment or a `.s` source would be missed; a relocs.txt sweep for writers into 0x0212b120..0x0212cbc0 settles it.
