#include "ability_data.h"
#include "battle_menu_choice.h"

typedef struct {
    s32 abilityGroupId : 8;
    s32 pad : 16;
    s32 b24 : 1;
    s32 b25 : 1;
    s32 buildRAbilityRows : 1;
    s32 buildPAbilityRows : 1;
    s32 b28 : 1;
} AbilityListQueryView;

extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern u32 Unit_GetProperty(void *unit, s32 propertyId);
extern s32 Unit_BuildRAbilityRows(s32 clearRowCount, BattleMenuAbilityChoiceRow *outputRows, void *unit, AbilityListQueryView *query);
extern s32 Unit_BuildPAbilityRows(s32 clearRowCount, BattleMenuAbilityChoiceRow *outputRows, void *unit, AbilityListQueryView *query);
extern s32 Unit_TestAbilityRowInclusion(void *unit, s32 abilityId, s32 abilityEntryIndex, AbilityListQueryView *query, s32 *rowDisabledOut);
extern s32 Unit_CheckAbilityEquipmentRequirement(void *unit, u32 equipmentRequirement, s32 a, s32 b);
extern s32 Unit_CheckAbilityCondition(void *unit, s32 conditionCode, s32 flag, s32 z);
extern s32 Unit_TestFlagSafe(void *unit, u32 flagId);
extern u8 Unit_GetAbilityItemCount(void *unit, u32 abilityId, s32 a);
extern u32 Unit_CalculateAbilityCost(void *unit, u32 abilityId);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL c20(void *unit)
{
    return (Unit_GetProperty(unit, 8) & 0x20) != 0;
}

#pragma opt_common_subs off
s32 Unit_BuildAbilityRows(s16 rowCapacity, BattleMenuAbilityChoiceRow *outputRows, void *unit, AbilityListQueryView *query)
{
    AbilityEntryData *abilityEntry;
    AbilityDataRecord *abilityRecord;
    u32 rowCount;
    s32 entryIndex;
    s32 s25;
    s32 s24;
    AbilityGroupData *groupBounds;
    s32 rowDisabled; u8 costOrItemCount; s32 showCostOrItemCount; s32 nonItemAbility;

    rowCount = 0;
    if (rowCapacity <= 0) {
        return 0;
    }
    if (isz(unit) || c20(unit)) {
        return 0;
    }
    if (query->buildRAbilityRows) {
        return Unit_BuildRAbilityRows(rowCapacity, outputRows, unit, query);
    }
    if (query->buildPAbilityRows) {
        return Unit_BuildPAbilityRows(rowCapacity, outputRows, unit, query);
    }
    if (outputRows != 0) {
        MI_CpuFill8(outputRows, 0, rowCapacity << 3);
    }
    if (query->abilityGroupId == 0) {
        return 0;
    }
    groupBounds = AbilityGroup_GetData(query->abilityGroupId);
    s25 = query->b25;
    s24 = query->b24;
    entryIndex = groupBounds->firstEntryIndex;
    goto cond;
body:
    abilityEntry = AbilityEntry_GetData(entryIndex);
    if (rowCount == rowCapacity) goto done;
    rowDisabled = 0;
    if (Unit_TestAbilityRowInclusion(unit, abilityEntry->abilityId, entryIndex, query, &rowDisabled) == 0) goto next;
    abilityRecord = AbilityData_GetRecord(abilityEntry->abilityId);
    if (abilityEntry->abilityId >= 1 && abilityEntry->abilityId <= 0x335) {
        if (Unit_CheckAbilityEquipmentRequirement(unit, abilityRecord->equipmentRequirement, s25, s24) == 0) {
            rowDisabled = 1;
        }
        if (abilityRecord->conditionCode < 0xc) {
            if (Unit_CheckAbilityCondition(unit, abilityRecord->conditionCode, s24, s25) == 0) {
                rowDisabled = 1;
            }
        }
        if (abilityRecord->flags.bits.unk_27 && s24 != 0 && s25 != 0) {
            if (Unit_TestFlagSafe(unit, 3) == 0) {
                rowDisabled = 1;
            }
        }
    }
    costOrItemCount = 0;
    showCostOrItemCount = 0;
    nonItemAbility = 1;
    if (abilityRecord->conditionCode >= 0xc) {
        if (Unit_CheckAbilityCondition(unit, abilityRecord->conditionCode, s24, s25) == 0) {
            rowDisabled = 1;
        }
    }
    if (abilityRecord->flags.bits.flag22) {
        showCostOrItemCount = 1;
        costOrItemCount = Unit_GetAbilityItemCount(unit, abilityEntry->abilityId, s25);
        if (costOrItemCount == 0 && !abilityRecord->flags.bits.unk_23) goto next;
        nonItemAbility = 0;
    } else if (abilityRecord->baseCost != 0) {
        costOrItemCount = Unit_CalculateAbilityCost(unit, abilityEntry->abilityId) & 0xff;
        showCostOrItemCount = 1;
    }
    if (outputRows != 0) {
        outputRows[rowCount].abilityId = abilityEntry->abilityId;
        outputRows[rowCount].abilityEntryIndex = entryIndex;
        outputRows[rowCount].costOrItemCount = costOrItemCount;
        outputRows[rowCount].hasBaseCost = (abilityRecord->baseCost != 0);
        outputRows[rowCount].showCostOrItemCount = showCostOrItemCount;
        outputRows[rowCount].abilityFlag09 = abilityRecord->flags.bits.flag09;
        outputRows[rowCount].checksBattleSlotAbilityMask = (abilityRecord->equipmentRequirement == 0x87);
        outputRows[rowCount].disabled = rowDisabled;
        outputRows[rowCount].nonItemAbility = nonItemAbility;
    }
    rowCount = (u16)(rowCount + 1);
next:
    entryIndex++;
cond:
    if (entryIndex <= groupBounds->lastEntryIndex) goto body;
done:
    return rowCount;
}
