#include "types.h"

typedef struct {
    s32 abilityGroupId : 8;
    s32 pad : 16;
    s32 b24 : 1;
    s32 b25 : 1;
    s32 buildRAbilityRows : 1;
    s32 buildPAbilityRows : 1;
    s32 b28 : 1;
} AbilityListQueryView;

typedef struct {
    u16 abilityId;
    u16 entryIndex;
    u8 costOrItemCount : 8;
    u8 hasBaseCost : 1;
    u8 f1 : 1;
    u8 showCostOrItemCount : 1;
    u8 f3 : 1;
    u8 disabled : 1;
    u8 f5 : 1;
    u8 pad5 : 2;
    u8 pad6[2];
} AbilityListRowView;

typedef struct {
    u16 firstEntryIndex;
    u16 lastEntryIndex;
} AbilityGroupBoundsView;

typedef struct {
    u16 abilityId;
    u8 pad[14];
} Ent;

typedef struct {
    u8 pad0[3];
    u8 baseCost;
    u8 pad4[4];
    u16 equipmentRequirement;
    u8 conditionCode;
    u8 pad11[0x15];
    u32 w0 : 9;
    u32 b9 : 1;
    u32 w1 : 12;
    u32 usesItemCount : 1;
    u32 b23 : 1;
    u32 w2 : 3;
    u32 b27 : 1;
} AbilityRecordView;

extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern u32 Unit_GetProperty(void *unit, s32 propertyId);
extern s32 Unit_BuildRAbilityRows(s32 clearRowCount, AbilityListRowView *outputRows, void *unit, AbilityListQueryView *query);
extern s32 Unit_BuildPAbilityRows(s32 clearRowCount, AbilityListRowView *outputRows, void *unit, AbilityListQueryView *query);
extern AbilityGroupBoundsView *AbilityGroup_GetData(s32);
extern Ent *AbilityEntry_GetData(s32 entryIndex);
extern AbilityRecordView *AbilityData_GetRecord(s32 abilityId);
extern s32 Unit_TestAbilityRowInclusion(void *unit, s32 abilityId, s32 abilityEntryIndex, AbilityListQueryView *query, s32 *rowDisabledOut);
extern s32 Unit_CheckAbilityEquipmentRequirement(void *unit, u32 equipmentRequirement, s32 a, s32 b);
extern s32 Unit_CheckAbilityCondition(void *unit, s32 conditionCode, s32 a, s32 b);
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
s32 Unit_BuildAbilityRows(s16 rowCapacity, AbilityListRowView *outputRows, void *unit, AbilityListQueryView *query)
{
    Ent *abilityEntry;
    AbilityRecordView *abilityRecord;
    u32 rowCount;
    s32 entryIndex;
    s32 s25;
    s32 s24;
    AbilityGroupBoundsView *groupBounds;
    s32 rowDisabled; u8 costOrItemCount; s32 showCostOrItemCount; s32 b0c;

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
        if (abilityRecord->b27 && s24 != 0 && s25 != 0) {
            if (Unit_TestFlagSafe(unit, 3) == 0) {
                rowDisabled = 1;
            }
        }
    }
    costOrItemCount = 0;
    showCostOrItemCount = 0;
    b0c = 1;
    if (abilityRecord->conditionCode >= 0xc) {
        if (Unit_CheckAbilityCondition(unit, abilityRecord->conditionCode, s24, s25) == 0) {
            rowDisabled = 1;
        }
    }
    if (abilityRecord->usesItemCount) {
        showCostOrItemCount = 1;
        costOrItemCount = Unit_GetAbilityItemCount(unit, abilityEntry->abilityId, s25);
        if (costOrItemCount == 0 && !abilityRecord->b23) goto next;
        b0c = 0;
    } else if (abilityRecord->baseCost != 0) {
        costOrItemCount = Unit_CalculateAbilityCost(unit, abilityEntry->abilityId) & 0xff;
        showCostOrItemCount = 1;
    }
    if (outputRows != 0) {
        outputRows[rowCount].abilityId = abilityEntry->abilityId;
        outputRows[rowCount].entryIndex = entryIndex;
        outputRows[rowCount].costOrItemCount = costOrItemCount;
        outputRows[rowCount].hasBaseCost = (abilityRecord->baseCost != 0);
        outputRows[rowCount].showCostOrItemCount = showCostOrItemCount;
        outputRows[rowCount].f1 = abilityRecord->b9;
        outputRows[rowCount].f3 = (abilityRecord->equipmentRequirement == 0x87);
        outputRows[rowCount].disabled = rowDisabled;
        outputRows[rowCount].f5 = b0c;
    }
    rowCount = (u16)(rowCount + 1);
next:
    entryIndex++;
cond:
    if (entryIndex <= groupBounds->lastEntryIndex) goto body;
done:
    return rowCount;
}
