# SystemData tables (system/rom/sysdata.pak)

The 46 SystemData tables: where they come from, their record layouts and
the C types for them (`include/system_data.h` and the per-domain headers).
Our matched C is the authority. Field names come from what that C does
with a field. Anything it does not prove is named `unk_XX`, `flagNN` or
marked unproven.

## Loader

- Storage: 46 slots of 8 bytes at `gSystemDataTables` (0x02131458). Slot N
  holds the table pointer at +0 and the pending load request at +4
  (`gSystemDataPendingRequests`, 0x0213145c). Both arrays are declared
  with an 8-byte element in src/main/SystemDataTableLoads.c:5-8, :16-17.
- `SystemData_LoadTable(idx, heapMode)` (src/main/SystemDataTableLoads.c:27-52)
  clamps idx to 0x2d, returns if the slot is loaded or pending, and
  otherwise requests file idx of `gSystemDataPakPath`
  ("system/rom/sysdata.pak", 0x0211d4ec) through
  `FileEntry_LoadPackedAllocatedByMode` with the index from
  `gSystemDataArchiveIndex`. heapMode -1 means 6 for tables 8-15 and 7
  for every other table (lines 18-28).
- `SystemData_LoadInitialTables` (src/main/SystemDataTableLoads.c:95-107)
  loads the index "system/rom/sysdata_rom.idx" (`gSystemDataRomIndexPath`,
  0x0211d504), then tables 0, 1, 16, 17, 18, 4, 6, 7, 36, 24, 19, 32.
- `SystemData_GetTable(idx)` (src/main/SystemDataTableLoads.c:85-91) returns
  NULL while a load is pending, else the table pointer (NULL when
  unloaded). `SystemData_PollLoads` closes finished requests and returns
  1 once none is pending. `SystemData_FreeTable` frees and clears a slot.
- Every accessor returns NULL when its table is not loaded and clamps its
  index to the valid range (it never fails on a bad index).
- Tables are not compressed: every pak record is type 0 or 7
  (docs/formats/archive.md), so the file bytes are the records.

The string addresses come from `config/usa/arm9/symbols.txt`; their text
is the C string at that address in the original arm9.bin.

## Reproduce

Strides and counts below come from the file sizes and the accessor
clamps. Check them with `tools/ffta2fs.py` (on main since 94e96251d):

```
python3 -I -c 'import sys; sys.path.insert(0, "tools"); import ffta2fs
p = ffta2fs.open_rom().pak("system/rom/sysdata_rom.idx", "system/rom/sysdata.pak")
print(p.count(), [len(p.read(n)) for n in range(p.count())])'
```

It prints 46 and the sizes in the catalog. For every accessor,
size / stride equals the clamped range of its index, so each table holds
exactly the records its accessor can return. Table 20 is the one
exception, because three accessors share its 209 records (see below).
`sizeof` of every record type equals the stride: each header ends a
struct with `SYSTEM_DATA_ASSERT_SIZE(type, stride)`, which declares an
array of negative size when they differ, so a wrong layout fails to
compile. A field of the wrong width or signedness makes
`match.py check` fail on its readers.

## Catalog

Id ranges: item ids 1-411 index table 16, 412-430 table 17 and 431-634
table 18. Ability ids 0-821 index tables 4 and 5, 822-850 table 6 and
851-890 table 7.

| N | size | stride | count | index range | accessor | type (header) | loaded by |
|---|---|---|---|---|---|---|---|
| 0 | 3192 | 28 | 114 | 0-113 | UnitTemplate_GetData | UnitTemplateData (unit_data.h) | LoadInitialTables |
| 1 | 11736 | 72 | 163 | 0-162 | UnitType_GetData | UnitTypeData (unit_data.h) | LoadInitialTables |
| 2 | 1152 | 12 | 96 | 0-95 | AbilityGroup_GetData | AbilityGroupData (ability_data.h) | Scene_RequestCommonResources, Scene_BeginSharedResourceLoads, Setup_*, descriptors |
| 3 | 8664 | 12 | 722 | 0-721 | AbilityEntry_GetData | AbilityEntryData (ability_data.h) | as table 2 |
| 4 | 42744 | 52 | 822 | 0-821 | AbilityData_GetRecord | AbilityDataRecord (ability_data.h) | LoadInitialTables |
| 5 | 19728 | 24 | 822 | 0-821 | SystemData_GetAbilityVisualEntry | AbilityVisualEntry (ability_data.h) | Scene_RequestCommonResources |
| 6 | 116 | 4 | 29 | 822-850 | SystemData_GetRAbilityEntry | SPAbilityEntry (ability_data.h) | LoadInitialTables |
| 7 | 160 | 4 | 40 | 851-890 | SystemData_GetPAbilityEntry | SPAbilityEntry (ability_data.h) | LoadInitialTables |
| 8 | 168 | 8 | 21 | 0-20 | SystemData_GetWorldMapAreaNodeRange | WorldMapAreaNodeRange (world_map_data.h) | WorldMap_Init, descriptors |
| 9 | 3312 | 24 | 138 | 0-137 | SystemData_GetWorldMapNodeDefinition | WorldMapNodeDefinition (world_map_data.h) | WorldMap_Init, WorldMap_InitializeAreaRouteNodeFlags |
| 10 | 4096 | 8 | 512 | 0-511 | SystemData_GetEntryResourceRecord | EntryResourceRecord (entry_data.h) | WorldMap_Init, EventScript_ProcessSceneTransition, Setup_StepPostInitialEventScene, descriptors |
| 11 | 51200 | 100 | 512 | 0-511 | SystemData_GetMenuEntryDefinition | MenuEntryDefinition (entry_data.h) | as table 10, PartyMenu_HandleUnitRecordActionMessage |
| 12 | 2560 | 20 | 128 | 0-127 | SystemData_GetAdjustmentRecord | AdjustmentRecord (item_data.h) | ItemMenu_RunItemList, MenuUnitList_InitializeRuntime, descriptors |
| 13 | 1536 | 12 | 128 | 0-127 | SystemData_GetMenuTextContentRecord | MenuTextContentRecord (entry_data.h) | descriptors |
| 14 | 2048 | 16 | 128 | 0-127 | SystemData_GetMenuMessageImageRecord | MenuMessageImageRecord (entry_data.h) | descriptors |
| 15 | 2048 | 4 | 512 | 0-511 | SystemData_GetEntryGridCellRecord | EntryGridCellRecord (entry_data.h) | descriptors |
| 16 | 16480 | 40 | 412 | 0-411 | ItemData_GetRecord | ItemDataRecord (item_data.h) | LoadInitialTables |
| 17 | 152 | 8 | 19 | 412-430 | SystemData_GetShopItemEntry | ShopItemEntry (item_data.h) | LoadInitialTables |
| 18 | 1632 | 8 | 204 | 431-634 | SystemData_GetExtendedItemRecord | ExtendedItemRecord (item_data.h) | LoadInitialTables, descriptors |
| 19 | 792 | 12 | 66 | 0-65 | SystemData_GetUnitTypeRequirementRecord | UnitTypeRequirementRecord (unit_data.h) | LoadInitialTables |
| 20 | 4180 | 20 | 209 | see below | three accessors | SystemDataBitRecord (ability_data.h) | Scene_RequestCommonResources |
| 21 | 584 | 8 | 73 | 0-72 | SystemData_GetUnitFlagRecord | UnitFlagRecord (unit_data.h) | Scene_RequestCommonResources, Scene_BeginSharedResourceLoads |
| 22 | 760 | | | | none found | | none found |
| 23 | 108 | | | | none found | | none found |
| 24 | 968 | 8 | 121 | 0-120 | SystemData_GetUnitStockItemRecord | UnitStockItemRecord (item_data.h) | LoadInitialTables |
| 25 | 4664 | 44 | 106 | 0-105 | Shop_GetRecipeGroupData | ShopRecipeGroupData (item_data.h) | ItemMenu_LoadListResources |
| 26 | 3296 | 8 | 412 | 0-411 | ItemRecipe_GetData | ItemRecipeData (item_data.h) | ItemMenu_LoadListResources |
| 27 | 896 | 28 | 32 | 0-31 | Auction_GetGroupRecord | AuctionGroupRecord (auction_data.h) | Auction_RequestSharedDataTables, Auction_InitializeAssignedBiddersFromTable |
| 28 | 1536 | 48 | 32 | 0-31 | Auction_GetBidderData | AuctionBidderData (auction_data.h) | Auction_RequestSharedDataTables |
| 29 | 40 | 4 | 10 | 0-9 | Auction_GetProgressCounterData | AuctionByteRow (auction_data.h) | Auction_RequestSharedDataTables |
| 30 | 128 | 4 | 32 | 0-31 | Auction_GetAssignmentCountWeights | AuctionByteRow (auction_data.h) | Auction_RequestSharedDataTables |
| 31 | 24 | 4 | 6 | 0-5 | Auction_GetActionChoiceData | AuctionActionChoiceData (auction_data.h) | Auction_RequestSharedDataTables |
| 32 | 128 | 16 | 8 | 0-7 | Auction_GetAssignmentGroupData | AuctionAssignmentGroupData (auction_data.h) | LoadInitialTables |
| 33 | 672 | 32 | 21 | 0-20 | Auction_GetAreaRewardData | AuctionRewardTable (auction_data.h) | Auction_RequestSharedDataTables |
| 34 | 256 | 32 | 8 | 0-7 | Auction_GetRewardData | AuctionRewardTable (auction_data.h) | Auction_RequestSharedDataTables |
| 35 | 260 | 4 | 65 | 0-64 | SystemData_GetMessageIndexRecord | MessageIndexRecord (entry_data.h) | descriptors |
| 36 | 232 | 4 | 58 | 0-57 | JobLabel_GetUnitTypes | JobLabelUnitTypes (unit_data.h) | LoadInitialTables |
| 37 | 780 | 4 | 195 | 0-194 | SystemData_GetUnitEvaluationComparisonRow | UnitEvaluationComparisonRow (unit_data.h) | descriptors |
| 38-43 | 4096, 51200, 2560, 1536, 2048, 2048 | | | | none found | | none found |
| 44 | 432 | 16 | 27 | 0-26 | CharaMake_GetChoiceResultData | CharaMakeChoiceResultData (unit_data.h) | Setup_StepPostInitialEventScene |
| 45 | 400 | 8 | 50 | 0-49 | MenuWidget_GetItemRewardSelectionRecord | ItemRewardSelectionRecord (item_data.h) | descriptors |

"descriptors" means a `ResourceLoad` descriptor of type 4
(`UiWindowResourceLoadRuntime.c:713-720` loads table `descriptor->value`).
These come from a scan of every data symbol named `*Descriptor*` in arm9
and the overlays for 8-byte entries {type, heap, b2, b3, u32 f4} with
type 4:

| table | descriptor arrays |
|---|---|
| 35 | gUiWindowMessageIndexSelectionLoadDescriptors, gMenuWidgetGridContentFlowLoadDescriptors |
| 12 | gUiWindowSavedCounterLoadDescriptor, gMenuWidgetTimedEntryFlowLoadDescriptors, gMenuWidgetGridContentFlowLoadDescriptors, gClanPubResourceLoadDescriptors |
| 11, 13, 14 | gMenuWidgetTimedEntryFlowLoadDescriptors |
| 8 | gMenuWidgetTimedEntryFlowLoadDescriptors |
| 11, 2, 3, 10 | gUiWindowEntryResultSequenceLoadDescriptors |
| 10 | gUiWindowEntryGrowthAndRewardsLoadDescriptors |
| 11, 13, 14, 12, 18, 35, 8 | gMenuWidgetGridContentFlowLoadDescriptors |
| 45 | gUiWindowItemRewardListLoadDescriptors |
| 11, 10, 12, 8, 37 | gClanPubResourceLoadDescriptors (ov007) |
| 15 | gMenuWidgetEntryGridLoadDescriptors (ov007) |

Tables 22, 23 and 38-43 have no loader in the matched code: every
`SystemData_LoadTable` call site passes a constant (48 call relocations,
all in sources), and no descriptor array found by the scan names them.
Tables 38-43 have exactly the sizes of tables 10-15, but different bytes:
67, 10973, 847, 112, 500 and 804 bytes differ. Their use is unproven,
and descriptors built at run time or arrays without "Descriptor" in
their name are not excluded.

Table 20 holds 209 bit-array records shared by three accessors:
`SystemData_GetClampedTable20Record` (0-208), `SystemData_GetIndexedTwoBitRecord`
(0-179) and `SystemData_GetReactionAbilityFlagConstraints` (reaction
ability ids 822-850 map to records 180-208). `SystemData_TestTable20Record204EvenBit`
reads record 204. `Unit_AreFlagsAllowedForAbility` and
`Unit_ClearFlagsBlockedByReactionAbility` test unit flag bits against
the reaction records. What records 0-179 index is unproven.

## Field tables

Generated from the headers. "First matched reader" is the first source
file, in path order, that names the field (`->field` or `.field`) and
also names the record type or one of its accessors; "(+N)" counts the
other such files. "read by C" means a matched function reads the field
at that width and signedness, so `match.py check` proves the layout.
A name without evidence in its note is `unk_XX` (hex offset) or `flagNN`
(bit number). Bit-field rows have no offset of their own; they follow
the offset of the union or struct above them, low bit first.

### UnitTemplateData (unit_data.h)

Accessors: `UnitTemplate_GetData`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8 | unk_00 | property 0xb5 | src/main/UnitData_GetProperty.c:60 | read by C |
| 0x01 | u8 | unk_01 | property 0x59 | src/main/UnitData_GetProperty.c:32 | read by C |
| 0x02 | u16 | unk_02 | property 0x4f, 0x51 | src/main/UnitData_GetProperty.c:34 | read by C |
| 0x04 | u16 | unk_04 | property 0x50, 0x52 | src/main/UnitData_GetProperty.c:36 | read by C |
| 0x06 | u16 | unk_06 | property 0x53 | src/main/UnitData_GetProperty.c:42 | read by C |
| 0x08 | u16 | unk_08 | property 0x54 | src/main/UnitData_GetProperty.c:44 | read by C |
| 0x0a | u16 | unk_0a | property 0x55 | src/main/UnitData_GetProperty.c:46 | read by C |
| 0x0c | u16 | unk_0c | property 0x56 | src/main/UnitData_GetProperty.c:48 | read by C |
| 0x0e | u8 | unk_0e | property 0x57 | src/main/UnitData_GetProperty.c:50 | read by C |
| 0x0f | u8 | unk_0f | property 0x58 | src/main/UnitData_GetProperty.c:52 | read by C |
| 0x10 | u16 | nameMessageId |  | src/main/UnitTemplate_GetNameString.c:6 (+1) | read by C |
| 0x12 | u8 | unitType | table 1 index | src/main/Unit_InitRecord.c:44 | read by C |
| 0x13 | u8 | unk_13 | property 0x7d | src/main/UnitData_GetProperty.c:54 | read by C |
| 0x14 | u16 | labelMessageIdOverride |  | src/main/Unit_InitRecord.c:49 | read by C |
| 0x16 | u16 | helpContentKeyOverride |  | src/main/Unit_InitRecord.c:50 | read by C |
| 0x18 | u8 | unk_18 | property 0xb3 | src/main/UnitData_GetProperty.c:56 | read by C |
| 0x19 | u8 | unk_19 | property 0xb4 | src/main/UnitData_GetProperty.c:58 | read by C |
| 0x1a | u8 | unk_1a |  |  | unknown |
| 0x1b | u8 | unk_1b |  |  | unknown |

### Names

The record families keep the project's names. Decided 2026-11-28 for UnitType: its 163
records are not only jobs. Unit property 0x4d returns type + 1000
(UnitData_GetProperty.c:67-69), the message id of the type's name, and group 1 of
`JD_message_0.pak` names humanoid jobs and monster and boss types in the
same id space (`python3 tools/ffta2text.py dump` over the USA ROM; the
names are not reproduced here), so "Job" would mislabel most of them. The
other families were not renamed either; renaming them would need the same
kind of evidence per family.

### UnitTypeData (unit_data.h)

Accessors: `UnitType_GetData`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | unk_00 |  | src/main/UnitData_GetProperty.c:75 | read by C |
| 0x02 | u16 | unk_02 |  | src/main/UnitData_GetProperty.c:77 | read by C |
| 0x04 | u16 | unk_04 |  | src/main/UnitData_GetProperty.c:83 | read by C |
| 0x06 | u16 | unk_06 |  | src/main/UnitData_GetProperty.c:85 | read by C |
| 0x08 | u16 | unk_08 |  | src/main/UnitData_GetProperty.c:87 | read by C |
| 0x0a | u16 | unk_0a |  | src/main/UnitData_GetProperty.c:89 | read by C |
| 0x0c | u8 | unk_0c |  | src/main/UnitData_GetProperty.c:91 | read by C |
| 0x0d | u8 | unk_0d |  | src/main/UnitData_GetProperty.c:93 | read by C |
| 0x0e | u8 | unk_0e |  | src/main/UnitData_GetProperty.c:95 | read by C |
| 0x0f | u8 | unk_0f |  | src/main/UnitData_GetProperty.c:97 | read by C |
| 0x10 | u8 | unk_10 |  | src/main/UnitData_GetProperty.c:99 | read by C |
| 0x11 | u8 | unk_11 |  | src/main/UnitData_GetProperty.c:101 | read by C |
| 0x12 | u8 | unk_12 |  | src/main/UnitData_GetProperty.c:103 | read by C |
| 0x13 | u8 | unk_13 |  | src/main/UnitData_GetProperty.c:105 | read by C |
| 0x14 | u8 | unk_14 |  | src/main/UnitData_GetProperty.c:107 | read by C |
| 0x15 | u8 | unk_15 |  | src/main/UnitData_GetProperty.c:109 | read by C |
| 0x16 | u8 | unk_16 |  | src/main/UnitData_GetProperty.c:111 | read by C |
| 0x17 | u8 | unk_17 |  | src/main/UnitData_GetProperty.c:113 | read by C |
| 0x18 | u8 | unk_18 |  | src/main/UnitData_GetProperty.c:115 | read by C |
| 0x19 | u8 | unk_19 |  | src/main/UnitData_GetProperty.c:117 | read by C |
| 0x1a | u8 | unk_1a |  | src/main/UnitData_GetProperty.c:119 | read by C |
| 0x1b | u8 | unk_1b |  | src/main/UnitData_GetProperty.c:121 | read by C |
| 0x1c | u8 | unk_1c |  | src/main/UnitData_GetProperty.c:123 | read by C |
| 0x1d | u8 | unk_1d |  | src/main/UnitData_GetProperty.c:125 | read by C |
| 0x1e | u8 | unk_1e |  | src/main/UnitData_GetProperty.c:127 | read by C |
| 0x1f | u8 | unk_1f |  | src/main/UnitData_GetProperty.c:129 | read by C |
| 0x20 | u8 | unk_20 |  | src/main/UnitData_GetProperty.c:131 | read by C |
| 0x21 | u8[8] | elementResistance | fire, wind, earth, water, ice, thunder, holy, dark | src/main/UnitData_GetProperty.c:133 | read by C |
| 0x29 | u8 | unk_29 |  | src/main/UnitData_GetProperty.c:149 | read by C |
| 0x2a | u8 | unk_2a | read only as unit property 0x76, by a script native | UnitData_GetProperty.c:150 | unknown |
| 0x2b | u8 | unk_2b | read only as unit property 0x77, by a script native | UnitData_GetProperty.c:152 | unknown |
| 0x2c | u8 | unk_2c | read only as unit property 0x78, by a script native | UnitData_GetProperty.c:154 | unknown |
| 0x2d | u8 | unk_2d |  | src/main/UnitData_GetProperty.c:157 | read by C |
| 0x2e | u8 | abilityGroupId | table 2 index | src/main/UnitData_GetProperty.c:159 | read by C |
| 0x2f | u8 | unk_2f | read only as unit property 0x7b, by a script native | UnitData_GetProperty.c:160 | unknown |
| 0x30 | u8 | unk_30 |  | src/main/UnitData_GetProperty.c:163 | read by C |
| 0x31 | u8 | unk_31 |  |  | unknown |
| 0x32 | u8 | unk_32 |  |  | unknown |
| 0x33 | u8 | unk_33 |  | src/main/UnitData_GetProperty.c:173 | read by C |
| 0x34 | u8 | unk_34 | read only as unit property 0x80, by a script native | UnitData_GetProperty.c:174 | unknown |
| 0x35 | s8[6] | unk_35 | read signed |  | unknown |
| 0x3b | u8 | unk_3b |  |  | unknown |
| 0x3c | u8 | unk_3c |  |  | unknown |
| 0x3d | u8 | unk_3d |  |  | unknown |
| 0x3e | u8 | unk_3e |  |  | unknown |
| 0x3f | u8 | unk_3f |  | src/main/UnitData_GetProperty.c:167 | read by C |
| 0x40 | u8 | unk_40 |  | src/main/UnitData_GetProperty.c:169 | read by C |
| 0x41 | u8 | requirementIndex | property 0x87: table 19 index | src/main/UnitData_GetProperty.c:191 | read by C |
| 0x42 | u8 | typeFlags | bit flags | src/main/UnitData_GetProperty.c:193 | read by C |
| 0x43 | u8[5] | equipMask | bit flags | src/main/UnitData_GetProperty.c:209 | read by C |

### UnitTypeRequirementRecord (unit_data.h)

Accessors: `SystemData_GetUnitTypeRequirementRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | prerequisiteSaveFlagIndex |  | src/main/ItemInfoEquipmentPermissionView.c:94 (+1) | read by C |
| 0x02 | u8 | sortOrder |  | src/ov011/PartyMenu_CompareUnitTypeRows.c:13 | read by C |
| 0x03 | u8 | unitType | table 1 index | src/main/UnitType_FindForAbility.c:19 (+4) | read by C |
| 0x04 | u8 | firstAllowedTemplateId | table 0 index | src/main/ItemInfoEquipmentPermissionView.c:96 (+4) | read by C |
| 0x05 | u8 | secondAllowedTemplateId | table 0 index | src/main/UnitType_FindForAbility.c:21 (+3) | read by C |
| 0x06 | u8 | firstAbilityGroupId | table 2 index | src/ov011/PartyMenu_BuildUnitTypeRows.c:115 | read by C |
| 0x07 | u8 | firstGroupCountThreshold |  | src/ov011/PartyMenu_BuildUnitTypeRows.c:115 | read by C |
| 0x08 | u8 | secondAbilityGroupId |  | src/ov011/PartyMenu_BuildUnitTypeRows.c:120 | read by C |
| 0x09 | u8 | secondGroupCountThreshold |  | src/ov011/PartyMenu_BuildUnitTypeRows.c:120 | read by C |
| 0x0a | u8 | unk_0a |  |  | no reader found |
| 0x0b | u8 | unk_0b |  |  | no reader found |

### UnitFlagRecord (unit_data.h)

Accessors: `SystemData_GetUnitFlagRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8 | unk_00 |  |  | unknown |
| 0x01 | u8 | paletteEffectMode |  | src/main/UnitActor_RefreshPaletteEffectMode.c:19 | read by C |
| 0x02 | u16 | spriteResourceOverride |  | src/main/Unit_GetFlagSpriteResourceOverride.c:13 | read by C |
| 0x04 | u16 | animationId | < 0xff: flag-driven animation | src/main/Unit_GetFirstFlagAnimationId.c:18 (+1) | read by C |
| 0x06 | u8 | renderMode | low 7 bits; bit 7 is a separate flag | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1054 (+1) | read by C |
| 0x07 | u8 | counterIndex | 0xff = none | src/main/Battle_InitializeUnitOrderRecord.c:23 (+5) | read by C |

### JobLabelUnitTypes (unit_data.h)

Accessors: `JobLabel_GetUnitTypes`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8[4] | unitTypes | table 1 indexes | src/main/ItemInfoEquipmentPermissionView.c:91 (+2) | read by C |

### UnitEvaluationComparisonRow (unit_data.h)

Accessors: `SystemData_GetUnitEvaluationComparisonRow`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8[4] | values |  | src/ov007/ClanPub_GetUnitEvaluationComparisonValue.c:17 | read by C |

### CharaMakeChoiceResultData (unit_data.h)

Accessors: `CharaMake_GetChoiceResultData`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8 | key | choice digits a*100 + b*10 + c | src/ov012/CharaMakeRuntime.c:227 | read by C |
| 0x01 | u8 | counterTwoDelta |  | src/ov012/CharaMakeRuntime.c:230 | read by C |
| 0x02 | u8 | counterThreeDelta |  | src/ov012/CharaMakeRuntime.c:231 | read by C |
| 0x03 | u8 | counterZeroDelta |  | src/ov012/CharaMakeRuntime.c:228 | read by C |
| 0x04 | u8 | counterOneDelta |  | src/ov012/CharaMakeRuntime.c:229 | read by C |
| 0x05 | u8 | unk_05 |  |  | unknown |
| 0x06 | u16[5] | saveFlagIds |  | src/ov012/CharaMakeRuntime.c:232 | read by C |

### AbilityEffectEntry (ability_data.h)

Accessors: none (embedded)

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8 | eligibility | target eligibility | src/main/Ability_HasEffectType2A.c:6 (+6) | read by C |
| 0x01 | u8 | operation |  | src/main/Ability_HasBeyondUnitRelocationOperation.c:6 (+9) | read by C |
| 0x02 | u8 | hitChance |  | src/main/Battle_CalculateAbilityEffectResults.c:178 (+1) | read by C |
| 0x03 | u8 | effectValue |  | src/main/Ability_HasSelfEffectOperation0EWithZeroArgument.c:11 (+2) | read by C |

### AbilityLearnSlot (ability_data.h)

Accessors: none (embedded)

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8 | unk_00 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1547 (+2) | read by C |
| 0x01 | u8 | unk_01 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1560 (+2) | read by C |

### AbilityDataRecord (ability_data.h)

Accessors: `AbilityData_GetRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | helpMessageId |  | src/main/BattleMenuChoiceRuntime.c:71 (+2) | read by C |
| 0x02 | u8 | unk_02 | enum ElementKind | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1341 | read by C |
| 0x03 | u8 | baseCost | MP cost | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1346 (+2) | read by C |
| 0x04 | u8 | unk_04 |  |  | unknown |
| 0x05 | u8 | unk_05 |  |  | unknown |
| 0x06 | u16 | unk_06 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1356 | read by C |
| 0x08 | u16 | equipmentRequirement |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1361 (+2) | read by C |
| 0x0a | u8 | conditionCode |  | src/main/Ability_CheckTileRequirement.c:12 (+2) | read by C |
| 0x0b | u8 | areaKind | enum AbilityAreaKind | src/main/Ability_HasOperation0FWithTargetModeNineteen.c:7 (+19) | read by C |
| 0x0c | u8 | rangeTiles |  | src/main/DirPositionGroupAbilityTiles.c:210 (+3) | read by C |
| 0x0d | u8 | unk_0d |  | src/main/DirPositionGroupAbilityTiles.c:219 (+3) | read by C |
| 0x0e | u8 | unk_0e |  | src/main/DirPositionGroupAbilityTiles.c:332 (+1) | read by C |
| 0x0f | u8 | unk_0f | enum AbilityMenuKind | src/main/Ability_IsKindTen.c:4 (+8) | read by C |
| 0x10 | AbilityEffectEntry[4] | effects |  | src/main/Ability_HasBeyondUnitRelocationOperation.c:6 (+12) | read by C |
| 0x20 | union | (union) |  |  |  |
|  | u32 | word |  | src/main/Battle_SelectAiActionAbilityAndPosition.c:32 (+1) | read by C |
| bit 0 | u32:1 | flag00 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1444 (+1) | read by C |
| bit 1 | u32:1 | flag01 |  | src/main/DirPositionGroupAbilityTiles.c:210 (+9) | read by C |
| bit 2 | u32:1 | flag02 |  | src/main/BattleResult_BuildUnitPresentation.c:157 (+2) | read by C |
| bit 3 | u32:1 | flag03 |  | src/main/Battle_CheckReactionAbilityWithFlagSet.c:66 (+1) | read by C |
| bit 4 | u32:1 | flag04 |  | src/main/Ability_GetLearnedAbilityId.c:6 (+1) | read by C |
| bit 5 | u32:1 | flag05 |  | src/main/Ability_PassesRestrictedAiAbilityFilter.c:4 (+2) | read by C |
| bit 6 | u32:1 | flag06 |  | src/main/Battle_CheckReactionAbilityWithFlagSet.c:56 (+1) | read by C |
| bit 7 | u32:1 | flag07 |  | src/main/Ability_IsReflectable.c:4 (+2) | read by C |
| bit 8 | u32:1 | flag08 |  | src/main/Ability_AllowsAiReferenceAbilityComparison.c:3 (+2) | read by C |
| bit 9 | u32:1 | flag09 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1489 (+1) | read by C |
| bit 10 | u32:1 | flag10 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1494 (+1) | read by C |
| bit 11 | u32:1 | appliesTemporaryPositionOverrides | Battle_ApplyTemporaryUnitPositionOverrides | src/main/Battle_ApplyTemporaryUnitPositionOverrides.c:49 (+2) | read by C |
| bit 12 | u32:1 | flag12 |  | src/main/Battle_CheckReactionAbilityWithFlagSet.c:70 (+1) | read by C |
| bit 13 | u32:1 | flag13 |  | src/main/Battle_CheckReactionAbilityWithFlagSet.c:82 (+1) | read by C |
| bit 14 | u32:1 | flag14 |  | src/main/Battle_CheckReactionAbilityWithFlagSet.c:85 (+1) | read by C |
| bit 15 | u32:1 | flag15 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1519 | read by C |
| bit 16 | u32:1 | flag16 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1524 | read by C |
| bit 17 | u32:1 | flag17 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1529 | read by C |
| bit 18 | u32:1 | flag18 |  | src/main/Battle_CheckReactionAbilityWithFlagSet.c:111 (+1) | read by C |
| bit 19 | u32:1 | flag19 |  | src/main/Ability_SkipsTargetTileOccupantRequirement.c:7 (+2) | read by C |
| bit 20 | u32:1 | flag20 |  | src/main/BattleVisual_UsesActionAnimationEffects.c:11 | read by C |
| bit 21 | u32:1 | flag21 |  | src/main/Battle_ResolveActionResults.c:572 (+1) | read by C |
| bit 22 | u32:1 | flag22 |  | src/main/Unit_BuildAbilityRows.c:100 (+2) | read by C |
| bit 23 | u32:1 | unk_23 |  |  | unknown |
| bit 24 | u32:1 | unk_24 | Ability_PassesAiFilterModeOne |  | unknown |
| bit 25 | u32:1 | unk_25 | Ability_PassesAiFilterModeThree |  | unknown |
| bit 26 | u32:1 | unk_26 | Ability_PassesAiFilterModeFour |  | unknown |
| bit 27 | u32:1 | unk_27 | Ability_UsesNegatedTargetValueForAiSelfEvaluation |  | unknown |
| bit 28 | u32:1 | unk_28 |  |  | unknown |
| bit 29 | u32:1 | unk_29 |  |  | unknown |
| bit 30 | u32:1 | unk_30 |  |  | unknown |
| bit 31 | u32:1 | unk_31 |  |  | unknown |
| 0x24 | AbilityLearnSlot[6] | learning |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1547 (+2) | read by C |
| 0x30 | u8 | unk_30 |  |  | unknown |
| 0x31 | u8 | unk_31 |  |  | unknown |
| 0x32 | u16 | unk_32 |  | src/main/Ability_GetLearnedAbilityId.c:6 | read by C |

### AbilityVisualEntry (ability_data.h)

Accessors: `SystemData_GetAbilityVisualEntry`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | magicResourceId | 0 = none | src/main/Ability_PrefersTilePairTargetCamera.c:7 (+1) | read by C |
| 0x02 | u8 | magicResourceVariant |  | src/main/BattleVisual_PrepareAndPlayActionAnimations.c:208 | read by C |
| 0x03 | u8 | effectStartCue | animation event id, 0xff = none | src/main/BattleVisual_RunActionAnimationEffects.c:273 | read by C |
| 0x04 | u16 | weaponAnimationOperation | 0xffff, 0xfffd special | src/main/BattleVisual_PrepareAndPlayActionAnimations.c:147 (+4) | read by C |
| 0x06 | u8 | primaryStageCue | animation event id; 0xfe, 0xff special | src/main/BattleVisual_RunActionAnimationEffects.c:267 | read by C |
| 0x07 | u8 | primaryStageDelay | frames | src/main/BattleVisual_RunActionAnimationEffects.c:267 | read by C |
| 0x08 | u8 | secondaryPauseCue |  | src/main/BattleVisual_RunActionAnimationEffects.c:384 | read by C |
| 0x09 | u8 | secondaryPauseDelay |  | src/main/BattleVisual_RunActionAnimationEffects.c:386 | read by C |
| 0x0a | u8 | tertiaryPauseCue |  | src/main/BattleVisual_RunActionAnimationEffects.c:392 | read by C |
| 0x0b | u8 | tertiaryPauseDelay |  | src/main/BattleVisual_RunActionAnimationEffects.c:394 | read by C |
| 0x0c | u16 | resultAnimationId |  | src/main/Unit_GetAbilityEmptyResultAnimationId.c:10 | read by C |
| 0x0e | u16 | reactionAnimationId |  | src/main/Unit_GetAbilityResultAnimationId.c:15 | read by C |
| 0x10 | u8[4] | unk_10 |  |  | unknown |
| 0x14 | u16 | scriptId | battle script resource id | src/main/Ability_PrefersTilePairTargetCamera.c:6 (+4) | read by C |
| 0x16 bit 0 | u8:1 | unk_16_0 |  |  | unknown |
| 0x16 bit 1 | u8:1 | unk_16_1 |  |  | unknown |
| 0x16 bit 2 | u8:1 | unk_16_2 |  |  | unknown |
| 0x16 bit 3 | u8:1 | unk_16_3 | : actor instance request flag 1 |  | unknown |
| 0x16 bit 4 | u8:1 | hasItemEffect |  | src/main/BattleVisual_PrepareAndPlayActionAnimations.c:145 (+4) | read by C |
| 0x16 bit 5 | u8:1 | suppressesItemEffectCue |  | src/main/BattleVisual_RunActionAnimationEffects.c:331 | read by C |
| 0x16 bit 6 | u8:1 | unk_16_6 | : actor instance request flag 8 |  | unknown |
| 0x16 bit 7 | u8:1 | unk_16_7 |  |  | unknown |
| 0x17 | u8 | unk_17 |  |  | unknown |

### SPAbilityEntry (ability_data.h)

Accessors: `SystemData_GetRAbilityEntry`, `SystemData_GetPAbilityEntry`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8 | learnLimit | learning limit (Unit_ResolveAbilityProgressIndex) | src/main/Unit_ResolveAbilityProgressIndex.c:14 | read by C |
| 0x01 | u8 | progressIndex |  | src/main/Unit_BuildPAbilityRows.c:38 (+3) | read by C |
| 0x02 | u16 | unk_02 |  |  | unknown |

### AbilityGroupData (ability_data.h)

Accessors: `AbilityGroup_GetData`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | firstEntryIndex | index into table 3 | src/main/AbilityEntry_TestUnitCompatibility.c:50 (+2) | read by C |
| 0x02 | u16 | lastEntryIndex |  | src/main/AbilityGroup_FindEntryIndex.c:18 (+1) | read by C |
| 0x04 | u8[6] | groupMaskBytes | with 0x0a-0x0b copied as a 64-bit unit group mask | src/main/AbilityEntry_TestUnitCompatibility.c:45 (+2) | read by C |
| 0x0a | u8 | sortOrder | row sort key | src/ov011/PartyMenu_CompareAbilityGroupChoices.c:7 (+1) | read by C |
| 0x0b | u8 | unk_0b |  |  | unknown |

### AbilityEntryData (ability_data.h)

Accessors: `AbilityEntry_GetData`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | abilityId |  | src/main/AbilityGroup_FindEntryIndex.c:13 (+1) | read by C |
| 0x02 | u16 | castAnimationId |  | src/main/BattleVisual_RunActionAnimationEffects.c:108 (+1) | read by C |
| 0x04 | u8[5] | unk_04 |  |  | unknown |
| 0x09 | u8 | learnLimit | learning limit (Unit_ResolveAbilityProgressIndex) | src/main/Unit_ResolveAbilityProgressIndex.c:39 | read by C |
| 0x0a | u8 | unk_0a |  |  | unknown |
| 0x0b | u8 | unk_0b |  |  | unknown |

### SystemDataBitRecord (ability_data.h)

Accessors: `SystemData_GetClampedTable20Record`, `SystemData_GetIndexedTwoBitRecord`, `SystemData_GetReactionAbilityFlagConstraints`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8[20] | bits |  |  | no reader found |

### EntryResourceRecord (entry_data.h)

Accessors: `SystemData_GetEntryResourceRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | resourceId |  | src/main/UiWindowEntryResultFlowRuntime.c:194 (+2) | read by C |
| 0x02 | u16 | unk_02 |  |  | unknown |
| 0x04 | u16 | unk_04 |  |  | no reader found |
| 0x06 | u16 | unk_06 |  |  | no reader found |

### MenuEntrySaveOperation (entry_data.h)

Accessors: none (embedded)

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | a |  | src/main/MenuWidget_PackEntryGroupSaveOperations.c:28 (+1) | read by C |
| 0x02 | u16 | b |  | src/main/MenuWidget_PackEntryGroupSaveOperations.c:29 (+1) | read by C |
| 0x04 | u8 | c |  | src/main/MenuWidget_PackEntryGroupSaveOperations.c:30 (+1) | read by C |
| 0x05 | u8 | d |  | src/main/MenuWidget_PackEntryGroupSaveOperations.c:31 (+1) | read by C |

### MenuEntryDefinition (entry_data.h)

Accessors: `SystemData_GetMenuEntryDefinition`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8 | entryKind |  | src/main/MenuWidgetEntryFilteringRuntime.c:525 (+19) | read by C |
| 0x01 | u8 | groupId |  | src/main/MenuWidgetSavedEntryStateRuntime.c:163 (+1) | read by C |
| 0x02 | u8 | unk_02 | rank * scale / 100 | src/ov007/ClanPub_BuildEntryEvaluationSummary.c:76 (+6) | read by C |
| 0x03 | struct | (struct) |  |  |  |
|  | u8:1 | shownOnGrid |  | src/main/MenuWidget_GetEntryGridOrder.c:12 (+3) | read by C |
|  | u8:1 | bit1 |  | src/main/MenuWidgetEntryFilteringRuntime.c:428 | read by C |
|  | u8:1 | bit2 |  | src/main/MenuWidgetEntryFilteringRuntime.c:429 | read by C |
|  | u8:1 | bit3 |  | src/main/MenuWidgetEntryFilteringRuntime.c:430 | read by C |
|  | u8:1 | bit4 |  | src/main/MenuWidgetEntryFilteringRuntime.c:431 | read by C |
|  | u8:1 | bit5 |  | src/main/MenuWidgetEntryFilteringRuntime.c:432 | read by C |
|  | u8:1 | bit6 |  | src/main/MenuWidgetEntryFilteringRuntime.c:433 | read by C |
|  | u8:1 | bit7 |  |  | no reader found |
| 0x04 | u16 | requiredEventState | 0 = none | src/main/MenuWidgetEntryFilteringRuntime.c:397 | read by C |
| 0x06 | u16 | requiredSaveFlagId | 0 = none | src/main/MenuWidgetEntryFilteringRuntime.c:401 | read by C |
| 0x08 | u16 | requiredByteVariableId | 0 = none | src/main/MenuWidgetEntryFilteringRuntime.c:405 | read by C |
| 0x0a | u8 | requiredByteVariableMin |  | src/main/MenuWidgetEntryFilteringRuntime.c:406 | read by C |
| 0x0b | u8 | month | calendar month, 0 = any | src/main/MenuWidgetEntryFilteringRuntime.c:409 (+1) | read by C |
| 0x0c | u8 | day | calendar day, 0 = any | src/main/MenuWidgetEntryFilteringRuntime.c:413 (+1) | read by C |
| 0x0d | u8 | countdownStart | copied to the saved record counter | src/main/MenuWidgetEntryFilteringRuntime.c:461 (+2) | read by C |
| 0x0e | u16 | requiredAbilityId | 0 = none | src/main/MenuWidgetEntryFilteringRuntime.c:417 | read by C |
| 0x10 | u8 | durationDays |  | src/main/MenuWidget_StartEntryGroupDayCountdown.c:31 (+4) | read by C |
| 0x11 | u8 | unk_11 |  |  | unknown |
| 0x12 | u8 | unk_12 |  |  | unknown |
| 0x13 | u8 | requiredAmountUnits | gil fee / 100 (/ 10 for type 4) | src/main/MenuWidget_GetEntryRequiredAmount.c:18 (+1) | read by C |
| 0x14 | u16 | requiredItemId0 |  | src/ov007/MenuWidget_BuildEntryGroupDisplayData.c:46 | read by C |
| 0x16 | u8 | requiredItemCount0 |  | src/ov007/MenuWidget_BuildEntryGroupDisplayData.c:48 | read by C |
| 0x17 | u8 | unk_17 |  |  | unknown |
| 0x18 | u16 | requiredItemId1 |  | src/ov007/MenuWidget_BuildEntryGroupDisplayData.c:47 | read by C |
| 0x1a | u8 | requiredItemCount1 |  | src/ov007/MenuWidget_BuildEntryGroupDisplayData.c:49 | read by C |
| 0x1b | u8 | unk_1b |  |  | unknown |
| 0x1c | u8[4] | evaluationThresholds |  | src/ov007/ClanPub_BuildEntryEvaluationThresholds.c:9 (+1) | read by C |
| 0x20 | u8 | mappedByteValue | byte variable 0xe4 + mapped id | src/main/MenuWidget_UpdateEntryMappedFlagsAndBytes.c:50 | read by C |
| 0x21 | u8 | locationNodeId | world map node; table 8 ranges | src/main/MenuWidget_FindFirstEntryMappedToValue.c:22 (+4) | read by C |
| 0x22 | u16 | unk_22 |  |  | no reader found |
| 0x24 | u8[5] | unk_24 |  |  | unknown |
| 0x29 | u8 | indicatorCount |  | src/main/MenuWidget_ReadEntryPreviewSummaryByte.c:13 (+3) | read by C |
| 0x2a | u8 | dispatchAllowed |  | src/ov007/MenuWidget_IsEntryDispatchAllowed.c:9 | read by C |
| 0x2b | u8 | resultMessageOffset |  | src/main/UiWindow_EnterEntryResultFlowState.c:156 (+1) | read by C |
| 0x2c | u8 | messageImageId |  | src/main/UiWindow_ProcessEntryResultFlowState.c:185 | read by C |
| 0x2d | u8 | detailMessageOffset | message 0x428b + x | src/main/MenuWidgetCompositeListFlowRuntime.c:890 (+2) | read by C |
| 0x2e | u8 | unk_2e |  |  | unknown |
| 0x2f | u8[4] | evaluationGroupIds | 0-1 primary, 2-3 secondary match | src/ov007/ClanPub_ClassifyUnitEvaluationGroupMatch.c:14 (+1) | read by C |
| 0x33 | u8 | unk_33 |  |  | unknown |
| 0x34 | MenuEntrySaveOperation[4] | saveOperations |  | src/main/MenuWidget_PackEntryGroupSaveOperations.c:28 (+1) | read by C |
| 0x4c | u16 | unk_4c |  |  | no reader found |
| 0x4e | u8 | unk_4e |  |  | no reader found |
| 0x4f | u8 | unk_4f |  |  | no reader found |
| 0x50 | u16[4] | unk_50 |  |  | no reader found |
| 0x58 | u16 | resultSaveFlagId | 0 = none | src/main/MenuWidget_RefreshEntryConditionState.c:30 (+1) | read by C |
| 0x5a | u8[4] | unk_5a |  |  | unknown |
| 0x5e | u8 | baseGrowthGain |  | src/main/SaveData_PackSceneEntryParameters.c:79 (+1) | read by C |
| 0x5f | u8 | unk_5f |  |  | unknown |
| 0x60 | u16 | gridOrder |  | src/main/MenuWidget_GetEntryGridOrder.c:15 | read by C |
| 0x62 | u8 | unk_62 |  |  | unknown |
| 0x63 | u8 | initialDayCountdown |  | src/main/MenuWidget_GetEntryInitialDayCountdown.c:5 | read by C |

### MenuTextContentRecord (entry_data.h)

Accessors: `SystemData_GetMenuTextContentRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | unk_00 |  |  | unknown |
| 0x02 | u16 | setByteVariableId | 0 = none | src/main/MenuWidget_ApplyTextContentSaveUpdates.c:18 | read by C |
| 0x04 | u8 | setByteVariableValue |  | src/main/MenuWidget_ApplyTextContentSaveUpdates.c:21 | read by C |
| 0x05 | u8 | unk_05 |  |  | unknown |
| 0x06 | u16 | requiredEventState | 0 = none | src/main/MenuWidget_EvaluateTextContentConditions.c:10 | read by C |
| 0x08 | u16 | requiredByteVariableId | 0 = none | src/main/MenuWidget_EvaluateTextContentConditions.c:14 | read by C |
| 0x0a | u8 | requiredByteVariableMin |  | src/main/MenuWidget_EvaluateTextContentConditions.c:15 | read by C |
| 0x0b | u8 | category | sort key | src/ov007/MenuWidget_GetByteContentSortKey.c:23 | read by C |

### MenuMessageImageRecord (entry_data.h)

Accessors: `SystemData_GetMenuMessageImageRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | requiredSaveFlagId | 0 = none | src/main/MenuWidget_EvaluateMessageImageConditions.c:19 | read by C |
| 0x02 | u16 | unk_02 |  |  | unknown |
| 0x04 | u8 | category | sort key; 4 = filtered kind | src/main/MenuWidget_CollectFilteredMessageImageIds.c:25 (+3) | read by C |
| 0x05 | struct | (struct) |  |  |  |
|  | u8:1 | choice0 |  | src/main/MenuWidget_EvaluateMessageImageConditions.c:36 | read by C |
|  | u8:1 | choice1 |  | src/main/MenuWidget_EvaluateMessageImageConditions.c:37 | read by C |
|  | u8:1 | choice2 |  | src/main/MenuWidget_EvaluateMessageImageConditions.c:38 | read by C |
|  | u8:1 | choice3 |  | src/main/MenuWidget_EvaluateMessageImageConditions.c:39 | read by C |
|  | u8:1 | choice4 |  | src/main/MenuWidget_EvaluateMessageImageConditions.c:40 | read by C |
|  | u8:1 | choice5 |  | src/main/MenuWidget_EvaluateMessageImageConditions.c:41 | read by C |
|  | u8:1 | keepsDoneState |  | src/main/MenuWidget_GetMessageImageState.c:14 (+1) | read by C |
|  | u8:1 | unk_7 |  |  | unknown |
| 0x06 | u16 | requiredEventState | 0 = none | src/main/MenuWidget_EvaluateMessageImageConditions.c:15 | read by C |
| 0x08 | u16 | requiredByteVariableId | 0 = none | src/main/MenuWidget_EvaluateMessageImageConditions.c:23 | read by C |
| 0x0a | u8 | requiredByteVariableMin |  | src/main/MenuWidget_EvaluateMessageImageConditions.c:24 | read by C |
| 0x0b | u8 | month | 0 = any | src/main/MenuWidget_EvaluateMessageImageConditions.c:27 | read by C |
| 0x0c | u8 | day | 0 = any | src/main/MenuWidget_EvaluateMessageImageConditions.c:31 | read by C |
| 0x0d | u8[3] | unk_0d |  |  | unknown |

### EntryGridCellRecord (entry_data.h)

Accessors: `SystemData_GetEntryGridCellRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8 | column | 0xff = not placed | src/ov007/MenuWidget_PopulateEntryGridCell.c:29 | read by C |
| 0x01 | u8 | row | 0xff = not placed | src/ov007/MenuWidget_PopulateEntryGridCell.c:29 | read by C |
| 0x02 | struct | (struct) | one bit per neighbour direction |  |  |
|  | u8:1 | n0 |  | src/ov007/MenuWidget_PopulateEntryGridCell.c:58 | read by C |
|  | u8:1 | n1 |  | src/ov007/MenuWidget_PopulateEntryGridCell.c:59 | read by C |
|  | u8:1 | n2 |  | src/ov007/MenuWidget_PopulateEntryGridCell.c:60 | read by C |
|  | u8:1 | n3 |  | src/ov007/MenuWidget_PopulateEntryGridCell.c:61 | read by C |
|  | u8:1 | n4 |  | src/ov007/MenuWidget_PopulateEntryGridCell.c:62 | read by C |
|  | u8:1 | n5 |  | src/ov007/MenuWidget_PopulateEntryGridCell.c:63 | read by C |
|  | u8:1 | n6 |  | src/ov007/MenuWidget_PopulateEntryGridCell.c:64 | read by C |
|  | u8:1 | n7 |  | src/ov007/MenuWidget_PopulateEntryGridCell.c:65 | read by C |
| 0x03 | u8 | unk_03 |  |  | unknown |

### MessageIndexRecord (entry_data.h)

Accessors: `SystemData_GetMessageIndexRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | selectionRestriction | nonzero = restricted | src/main/MenuWidget_HasMessageIndexSelectionRestriction.c:6 | read by C |
| 0x02 | u16 | requiredSaveFlagId | 0 = none | src/main/MenuWidget_IsMessageIndexFlagEnabled.c:10 | read by C |

### WorldMapAreaNodeRange (world_map_data.h)

Accessors: `SystemData_GetWorldMapAreaNodeRange`; ov003 reads it through `WorldMapState.areaNodeRanges` (include/world_map_state.h).

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8 | unk_00 |  |  | unknown |
| 0x01 | u8 | firstNodeId | table 9 index | src/ov007/MenuWidget_FindEntryMessageOffset.c:17, src/ov003/WorldMap_BuildAreaJumpList.c:36 | read by C |
| 0x02 | u8 | lastNodeId | inclusive | src/ov007/MenuWidget_FindEntryMessageOffset.c:17, src/ov003/WorldMap_BuildAreaJumpList.c:52 | read by C |
| 0x03 | u8 | efxChancePercent | 0 = never; else the area effect plays when Rand_NextU32(0) % 101 <= x | src/ov003/WorldMap_UpdateAreaEfxChoiceCache.c:15 | read by C |
| 0x04 | u8 | efxChoice | copied to WorldMapState.areaEfxChoice when the roll passes | src/ov003/WorldMap_UpdateAreaEfxChoiceCache.c:16 | read by C |
| 0x05 | bits 0-2 | jumpGroup0-2 | the area jump list offers only areas sharing the current area's group bit | src/ov003/WorldMap_BuildAreaJumpList.c:27-33, :61-67 | read by C |
| 0x05 | bits 3-7 | unk_05 |  |  | unknown |
| 0x06 | u8[2] | unk_06 |  |  | unknown |

### WorldMapNodeDefinition (world_map_data.h)

Accessors: `SystemData_GetWorldMapNodeDefinition`; ov003 reads it through `WorldMapState.nodeDefinitions`.
The effect choice of a node (src/ov003/WorldMap_LoadAreaMap.c:191-215) starts at baseEffectChoice; each
conditional choice, when nonzero, replaces it if its event threshold is nonzero and <= the saved event
state, or its variable index is nonzero and that byte variable equals its value (second pair checked last).

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8[3] | unk_00 |  |  | unknown |
| 0x03 | u8 | linkedAreaId | 0 = none; area the node leads to | src/ov003/WorldMap_BuildAreaJumpList.c:40, src/ov003/WorldMap_TestReciprocalAreaLink.c:21 | read by C |
| 0x04 | u8 | baseEffectChoice |  | src/ov003/WorldMap_LoadAreaMap.c:191 | read by C |
| 0x05 | u8 | unk_05 |  |  | unknown |
| 0x06 | u16 | firstOverrideEventThreshold | 0 = none | src/ov003/WorldMap_LoadAreaMap.c:193-194 | read by C |
| 0x08 | u16 | firstOverrideVariableIndex | 0 = none | src/ov003/WorldMap_LoadAreaMap.c:198-199 | read by C |
| 0x0a | u8 | firstOverrideVariableValue |  | src/ov003/WorldMap_LoadAreaMap.c:199 | read by C |
| 0x0b | u8 | firstConditionalEffectChoice | 0 = none | src/ov003/WorldMap_LoadAreaMap.c:192, :195 | read by C |
| 0x0c | u16 | secondOverrideEventThreshold | 0 = none | src/ov003/WorldMap_LoadAreaMap.c:205-206 | read by C |
| 0x0e | u16 | secondOverrideVariableIndex | 0 = none | src/ov003/WorldMap_LoadAreaMap.c:210-211 | read by C |
| 0x10 | u8 | secondOverrideVariableValue |  | src/ov003/WorldMap_LoadAreaMap.c:211 | read by C |
| 0x11 | u8 | secondConditionalEffectChoice | 0 = none | src/ov003/WorldMap_LoadAreaMap.c:204, :207 | read by C |
| 0x12 | u8 | hiddenNode | 0: flag 0x6a + node set at start; nonzero: the kakusi image is drawn once that flag is set | src/main/WorldMap_InitializeAreaRouteNodeFlags.c:23, src/ov003/WorldMap_BlitNodeImages.c:23 | read by C |
| 0x13 | u8[5] | unk_13 |  |  | unknown |

### ItemDataRecord (item_data.h)

Accessors: `ItemData_GetRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | type | enum ItemEquipmentType | src/main/BattleVisual_PlayActorAnimationSoundsTask.c:28 (+20) | read by C |
| 0x02 | u16 | sortKey | compared by the item sort comparators | src/main/Inventory_CompareItemEntriesBySortKeyAndId.c:13 (+2) | read by C |
| 0x04 | u8 | unk_04 |  | src/main/HelpWindowRuntime.c:163 (+3) | read by C |
| 0x05 | u8 | unk_05 | attack range in tiles | src/main/BattleVisual_TryBuildItemArcBetweenUnits.c:17 (+4) | read by C |
| 0x06 | u8 | equipLocation | enum ItemEquipLocation | src/main/ItemData_IsCategoryOneExceptTypeTwentySix.c:8 (+5) | read by C |
| 0x07 | u8 | unk_07 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1176 (+2) | read by C |
| 0x08 | u16 | spriteId |  | src/main/BattleScriptNative_RequestCachedWeaponAnimationLayerChange.c:22 (+3) | read by C |
| 0x0a | u16 | attackEffectId |  | src/main/BattleVisual_RequestItemEffectResource.c:11 (+1) | read by C |
| 0x0c | u8 | hitEffectId |  | src/main/BattleVisual_RequestItemEffectResource.c:12 (+1) | read by C |
| 0x0d | u8 | hitSoundId |  | src/main/BattleVisual_RequestItemEffectResource.c:16 (+2) | read by C |
| 0x0e | u16 | buyPrice |  | src/main/ItemMenu_GetBuyPrice.c:17 (+1) | read by C |
| 0x10 | u16 | sellPrice |  | src/main/ItemMenu_GetSellPrice.c:13 (+1) | read by C |
| 0x12 | u8 | unk_12 |  | src/main/HelpWindowRuntime.c:169 (+8) | read by C |
| 0x13 | u8 | unk_13 |  | src/main/ItemInfo_DrawItemStats.c:67 (+4) | read by C |
| 0x14 | u8 | unk_14 |  | src/main/ItemInfo_DrawItemStats.c:74 (+4) | read by C |
| 0x15 | u8 | unk_15 |  | src/main/ItemInfo_DrawItemStats.c:81 (+3) | read by C |
| 0x16 | u8 | unk_16 |  | src/main/ItemInfo_DrawItemStats.c:84 (+3) | read by C |
| 0x17 | u8 | unk_17 |  | src/main/ItemInfo_DrawItemStats.c:64 (+2) | read by C |
| 0x18 | u8 | unk_18 |  | src/main/ItemInfo_DrawItemStats.c:61 (+3) | read by C |
| 0x19 | u8 | unk_19 |  | src/main/ItemInfo_DrawItemStats.c:55 (+2) | read by C |
| 0x1a | u8 | unk_1a |  | src/main/ItemInfo_DrawItemStats.c:58 (+2) | read by C |
| 0x1b | u8[3] | jobLabelIds |  | src/main/ItemAbility_BuildLearningRows.c:37 | read by C |
| 0x1e | u16[3] | abilityIds |  | src/main/ItemAbility_BuildLearningRows.c:34 (+1) | read by C |
| 0x24 | union | (union) |  |  |  |
|  | u8[4] | bytes |  |  | no reader found |
|  | u8:1 | flag00 |  | src/main/HelpWindowRuntime.c:157 (+4) | read by C |
|  | u8:1 | flag01 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1276 (+1) | read by C |
|  | u8:1 | flag02 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1281 (+1) | read by C |
|  | u8:1 | flag03 |  | src/main/ScriptBuiltin_DispatchGameDataOperations.c:1286 (+1) | read by C |
|  | u8:1 | flag04 |  | src/main/Inventory_BuildAvailableItemList.c:22 (+2) | read by C |
|  | u8:1 | flag05 |  | src/main/ItemMenu_DrawItemRow.c:125 (+2) | read by C |
|  | u8:1 | flag06 |  | src/main/ItemMenu_InitializeItemListingFlags.c:9 (+1) | read by C |
|  | u8:1 | flag07 |  | src/main/Inventory_MatchesItemSelectionFilter.c:7 (+3) | read by C |
|  | u8:1 | flag08 |  | src/main/Inventory_MatchesItemSelectionFilter.c:8 (+3) | read by C |
|  | u8:1 | flag09 |  | src/main/Inventory_MatchesItemSelectionFilter.c:9 (+3) | read by C |
|  | u8:1 | flag10 |  | src/main/Inventory_MatchesItemSelectionFilter.c:10 (+3) | read by C |
|  | u8:1 | flag11 |  | src/main/Inventory_MatchesItemSelectionFilter.c:11 (+3) | read by C |
|  | u8:1 | flag12 |  | src/main/Inventory_MatchesItemSelectionFilter.c:12 (+3) | read by C |
|  | u8:1 | flag13 |  | src/main/Unit_CheckEquipmentForTemplateAndType.c:76 | read by C |
|  | u8:1 | unk_25_6 |  |  | unknown |
|  | u8:1 | unk_25_7 |  |  | unknown |

### ShopItemEntry (item_data.h)

Accessors: `SystemData_GetShopItemEntry`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | buyPrice |  | src/main/ItemMenu_GetBuyPrice.c:27 | read by C |
| 0x02 | u16 | sellPrice |  | src/main/ItemMenu_GetSellPrice.c:19 | read by C |
| 0x04 | u16 | unk_04 |  |  | unknown |
| 0x06 | u16 | minEventState | 0 or <= EventScript_GetSavedEventState() | src/main/ItemMenu_IsItemListed.c:19 | read by C |

### ExtendedItemRecord (item_data.h)

Accessors: `SystemData_GetExtendedItemRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | buyPrice |  |  | no reader found |
| 0x02 | u16 | sellPrice |  | src/main/ItemMenu_CanSellItem.c:18 (+1) | read by C |
| 0x04 | u8 | unk_04 |  | src/main/ItemSelect_CollectOwnedItemsByCategory.c:17 (+2) | read by C |
| 0x05 | u8 | unk_05 |  | src/main/ItemMenu_CompareItemRowIndicatorCodeAndId.c:11 (+2) | read by C |
| 0x06 | u16 | unk_06 |  |  | unknown |

### AdjustmentRecord (item_data.h)

Accessors: `SystemData_GetAdjustmentRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8[9] | unk_00 |  |  | unknown |
| 0x09 | u8 | feeDiscountPercent | MenuWidget_GetEntryRequiredAmount: fee * (100 - x) / 100 | src/main/MenuWidget_GetEntryRequiredAmount.c:26 | read by C |
| 0x0a | u8 | priceDiscountPercent | ItemMenu_GetBuyPrice: price * (100 - x) / 100 | src/main/ItemMenu_GetBuyPrice.c:11 | read by C |
| 0x0b | u8[9] | unk_0b |  |  | unknown |

### UnitStockItemRecord (item_data.h)

Accessors: `SystemData_GetUnitStockItemRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16[4] | itemIds |  | src/main/Unit_GetStockRecordItemAtIndex.c:7 | read by C |

### ShopRecipeGroupEntry (item_data.h)

Accessors: none (embedded)

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | itemId |  | src/ov008/ShopSubDisplayPreview.c:463 (+2) | read by C |
| 0x02 | u8 | indicatorGroup | 1-based preview indicator group | src/ov008/ShopSubDisplayPreview.c:466 | read by C |
| 0x03 | u8 | unk_03 |  |  | unknown |

### ShopRecipeGroupData (item_data.h)

Accessors: `Shop_GetRecipeGroupData`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | unk_00 |  |  | no reader found |
| 0x02 | u16 | unk_02 |  |  | no reader found |
| 0x04 | ShopRecipeGroupEntry[10] | entries |  | src/ov008/ShopSubDisplayPreview.c:463 (+2) | read by C |

### ItemRecipeData (item_data.h)

Accessors: `ItemRecipe_GetData`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16[3] | ingredientIds | loot item ids, 0 = none | src/ov008/Shop_MarkSellConfirmationItems.c:26 (+1) | read by C |
| 0x06 | u16 | unk_06 |  |  | unknown |

### ItemRewardSelectionRecord (item_data.h)

Accessors: `MenuWidget_GetItemRewardSelectionRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16[4] | itemIds |  | src/main/UiWindow_SelectAndRequestItemRewards.c:47 | read by C |

### AuctionGroupRecord (auction_data.h)

Accessors: `Auction_GetGroupRecord`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8[2] | unk_00 |  |  | unknown |
| 0x02 | u8[4] | typeBytes | AuctionSub_ComputeTypeByteTotals sums 0x05, 0x04, 0x03, 0x02 | src/ov005/AuctionSub_ComputeTypeByteTotals.c:9 (+2) | read by C |
| 0x06 | u8 | assignedBidderId | Auction_InitializeAssignedBiddersFromTable | src/main/Auction_InitializeAssignedBiddersFromTable.c:23 (+1) | read by C |
| 0x07 | u8[3] | unk_07 |  |  | unknown |
| 0x0a | u8[8] | detailValues | AuctionSub_AddDetailValueSprites | src/ov005/AuctionSub_AddDetailValueSprites.c:22 (+1) | read by C |
| 0x12 | u8[10] | unk_12 |  |  | unknown |

### AuctionBidderData (auction_data.h)

Accessors: `Auction_GetBidderData`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | minEventState | 0 = any; else EventScript_GetSavedEventState() >= x | src/ov003/WorldMap_AddAuctionBidderCandidates.c:40 (+1) | read by C |
| 0x02 | u16 | requiredFlagOffset | 0 = none; else save flag x + 0x2e0 | src/ov003/WorldMap_AddAuctionBidderCandidates.c:41 (+1) | read by C |
| 0x04 | u8 | requiredAreaId | 0 = none; else WorldMap_IsAreaEntryEnabled(x) | src/ov003/WorldMap_AddAuctionBidderCandidates.c:42 (+1) | read by C |
| 0x05 | u8[5] | chanceByKind | percent for kinds 2, 5, 9, 10, 0x11 | src/ov003/WorldMap_AddAuctionBidderCandidates.c:46 (+2) | read by C |
| 0x0a | u8[3] | unk_0a |  |  | unknown |
| 0x0d | u8[20] | slotWeights |  | src/ov003/WorldMap_AssignAuctionBidders.c:80 | read by C |
| 0x21 | u8[9] | unk_21 |  |  | unknown |
| 0x2a | u16 | exclusionSaveFlagId |  | src/ov003/WorldMap_TryAddBidder.c:14 (+1) | read by C |
| 0x2c | u8[4] | unk_2c |  |  | unknown |

### AuctionByteRow (auction_data.h)

Accessors: `Auction_GetProgressCounterData`, `Auction_GetAssignmentCountWeights`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8[4] | values |  | src/ov003/WorldMap_AddAuctionBidderCandidates.c:84 (+3) | read by C |

### AuctionActionChoiceData (auction_data.h)

Accessors: `Auction_GetActionChoiceData`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8 | unk_00 |  |  | unknown |
| 0x01 | u8 | bidderSlot | compared with the first bidder slot value | src/ov005/AuctionSub_DrawActionChoiceRow.c:59 (+1) | read by C |
| 0x02 | u16 | threshold | compared with gAuctionSub + 0x158 | src/ov005/AuctionSub_DrawActionChoiceRow.c:53 (+1) | read by C |

### AuctionAssignmentGroupData (auction_data.h)

Accessors: `Auction_GetAssignmentGroupData`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u8 | areaId |  | src/main/Auction_GetAssignmentGroupIndex.c:9 (+7) | read by C |
| 0x01 | u8 | requiredAreaId | WorldMap_IsAreaEntryEnabled(x) | src/ov003/WorldMap_RefreshAuctionLineup.c:38 (+3) | read by C |
| 0x02 | u16 | minEventState |  | src/ov003/WorldMap_RefreshAuctionLineup.c:35 (+3) | read by C |
| 0x04 | u16 | chargeAmount |  | src/ov005/AuctionSub_InitializeTypeValueRows.c:52 | read by C |
| 0x06 | u8 | bidderCountTarget |  | src/ov003/WorldMap_SeedAuctionBidderList.c:10 (+2) | read by C |
| 0x07 | u8 | bidderCountLimit |  | src/ov003/WorldMap_SeedAuctionBidderList.c:11 (+2) | read by C |
| 0x08 | u8[5] | linkedAreaIds |  | src/main/Auction_GetAssignmentGroupIndex.c:10 (+8) | read by C |
| 0x0d | u8 | firstRelatedAreaId |  | src/ov003/WorldMap_AddAuctionBidderCandidates.c:56 (+1) | read by C |
| 0x0e | u8 | secondRelatedAreaId |  | src/ov003/WorldMap_AddAuctionBidderCandidates.c:72 (+1) | read by C |
| 0x0f | u8 | unk_0f |  |  | unknown |

### AuctionRewardEntry (auction_data.h)

Accessors: none (embedded)

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | u16 | itemId |  | src/ov003/WorldMap_RollAuctionAreaReward.c:10 (+1) | read by C |
| 0x02 | u16 | requiredSaveFlagId | 0 = always offered | src/ov003/WorldMap_RollAuctionAreaReward.c:9 (+1) | read by C |

### AuctionRewardTable (auction_data.h)

Accessors: `Auction_GetAreaRewardData`, `Auction_GetRewardData`

| offset | type | field | note | first matched reader | layout |
|---|---|---| --- |---|---|
| 0x00 | AuctionRewardEntry[8] | entries |  | src/ov003/WorldMap_RollAuctionAreaReward.c:25 (+1) | read by C |

## ROM statistics

From the original ROM, read through `ffta2fs.pak("system/rom/sysdata_rom.idx",
"system/rom/sysdata.pak")`. These are counts only.

- Table 16, per `type`: each type holds one contiguous id range, apart
  from type 35 (25 items in 241-411). Types 1-26 all have equipLocation
  1; 27-29 have 2, 30-32 have 3, 33 has 4, 34 has 5 and 35
  has 6.
  - `flag07` (0x24 bit 7) is set on every item of types 15 and 16, and on
    no other item.
  - `flag11` (0x25 bit 3) is set on every item of types 15, 16, 17,
    19, 20 and 24, and on no other item.
  - `flag00` (0x24 bit 0) is set on every item of types 7, 8, 15,
    16, 19, 20 and 22, and on no other item.
- Table 4 `unk_0f`: 779 records are 0. Values 2, 8 and 9 occur
  once each (ability ids 149, 413 and 313), value 10 on the 21
  contiguous ids 270-290, value 4 eleven times, value 1 four times,
  value 6 twice, and values 3 and 7 once each.
- Table 4 `areaKind`: kind 4 occurs 21 times, 0x12 once (id 816) and
  0x13 twice. Of the 4 records with an effect operation of 0x0f, 2 have
  areaKind 0x13.

## Reproducing the ROM facts

Run from the repository root with tools/ffta2fs.py (on main since
94e96251d); `ffta2fs.open_rom()` reads baserom.nds. The snippets print
the numbers quoted in this document.

Tables 38-43 against 10-15 (prints the differing byte counts):

```
python3 -I -c 'import sys; sys.path.insert(0, "tools"); import ffta2fs
p = ffta2fs.open_rom().pak("system/rom/sysdata_rom.idx", "system/rom/sysdata.pak")
print([sum(x != y for x, y in zip(p.read(a), p.read(a + 28))) for a in range(10, 16)])'
```

Item statistics (per type: count, id range, equipLocation values and how
many items set flag07, flag00 and flag11):

```
python3 -I -c 'import sys, collections; sys.path.insert(0, "tools"); import ffta2fs
d = ffta2fs.open_rom().pak("system/rom/sysdata_rom.idx", "system/rom/sysdata.pak").read(16)
by = collections.defaultdict(list)
for i in range(len(d) // 40): r = d[40 * i:40 * i + 40]; by[r[0] | r[1] << 8].append((i, r[6], r[0x24], r[0x25]))
for t, v in sorted(by.items()): print(t, len(v), v[0][0], v[-1][0], sorted({x[1] for x in v}), sum(x[2] >> 7 & 1 for x in v), sum(x[2] & 1 for x in v), sum(x[3] >> 3 & 1 for x in v))'
```

Ability statistics (unk_0f and areaKind counts, the ids with
unk_0f 2, 8, 9 and 10, and areaKind of records with effect operation
0x0f):

```
python3 -I -c 'import sys, collections; sys.path.insert(0, "tools"); import ffta2fs
d = ffta2fs.open_rom().pak("system/rom/sysdata_rom.idx", "system/rom/sysdata.pak").read(4)
R = [d[52 * i:52 * i + 52] for i in range(len(d) // 52)]
print(sorted(collections.Counter(r[15] for r in R).items()), sorted(collections.Counter(r[11] for r in R).items()))
print({k: [i for i, r in enumerate(R) if r[15] == k] for k in (2, 8, 9, 10)})
print([(i, r[11]) for i, r in enumerate(R) if 15 in r[17:32:4]])'
```

Descriptor scan (type-4 entries in data symbols named `*Descriptor*`;
needs extract/usa from tools/setup.sh):

```
python3 -I -c 'import re, glob, struct
E = "extract/usa"; base = {}; cur = None
for l in open(E + "/arm9_overlays/overlays.yaml"):
    m = re.match(r"\s*- id: (\d+)", l) or re.match(r"\s*base_address: (\d+)", l)
    if m and "id" in l: cur = "ov%03d" % int(m.group(1))
    elif m: base[cur] = int(m.group(1))
mods = [("main", "config/usa/arm9/symbols.txt")] + [(p.split("/")[-2], p) for p in sorted(glob.glob("config/usa/arm9/overlays/*/symbols.txt"))]
for mod, path in mods:
    b, data = (0x02000000, open(E + "/arm9/arm9.bin", "rb").read()) if mod == "main" else (base[mod], open(E + "/arm9_overlays/%s.bin" % mod, "rb").read())
    syms = sorted((int(m.group(3), 16), m.group(1), m.group(2)) for m in (re.match(r"(\S+) kind:(\S+) addr:(0x[0-9a-f]+)", l) for l in open(path)) if m)
    for i, (a, n, k) in enumerate(syms):
        if "Descriptor" not in n or not k.startswith("data") or not 0 <= a - b < len(data): continue
        end = (syms[i + 1][0] if i + 1 < len(syms) else a + 64) - b
        for e in range(a - b, min(end, len(data)) - 7, 8):
            t, f4 = data[e], struct.unpack_from("<I", data, e + 4)[0]
            if t == 4: print(mod, n, f4)'
```
