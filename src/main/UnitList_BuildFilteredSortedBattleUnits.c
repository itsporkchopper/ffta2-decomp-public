#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"
typedef struct { u32 v; u32 randomSortKey; } BattleUnitSortRecordView;
typedef struct { u32 referenceUnit; u8 p[0x20]; u32 primaryResourceMeanAccumulator; u32 units[18]; s16 unitCount; } FilteredBattleUnitContextPrefixView;
extern u32 *Battle_GetUnitTable(void);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 observerUnit, u32 observedUnit);
extern s32 Unit_GetProperty(u32 unit, s32 propertyId);
extern s32 UnitActor_IsVisibleByUnit(u32 unit);
extern s32 Unit_TestStateFlagOne(u32 unit);
extern s32 Unit_HaveDifferentUnitFlagsBit0(u32 firstUnit, u32 secondUnit);
extern u32 Rand_NextU32(u32 a);
extern u32 _u32_div_f(u32 numerator, u32 denominator);
extern void Array_SortRecordsWithWorkspace(void *workspace, void *recordBase, s32 recordSize, s32 recordCount, u32 comparatorAddress);
extern u32 gUnitListBattleUnitSortComparators[];
static inline BOOL chk(u32 unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
s32 UnitList_BuildFilteredSortedBattleUnits(FilteredBattleUnitContextPrefixView *listContext, u32 filterFlags, u32 sortMode)
{
    u32 includeReferenceUnit;
    BattleUnitSortRecordView sortRecords[18];
    u32 f1;
    u8 sortWorkspace[0x68];
    u32 f2;
    u32 f4;
    u32 f40;
    s32 unitIndex;
    u32 scannedUnit;
    s32 unitCount;
    f2 = filterFlags & 2;
    includeReferenceUnit = filterFlags & 8;
    unitCount = 0;
    f1 = filterFlags & 1;
    unitIndex = unitCount;
    f4 = filterFlags & 4;
    f40 = filterFlags & 0x40;
    goto c1;
b1:
    scannedUnit = Battle_GetUnitTable()[unitIndex];
    if (scannedUnit == 0) goto nx;
    if (Unit_PassesObserverHiddenStateFilter(listContext->referenceUnit, scannedUnit) == 0) goto nx;
    if (chk(scannedUnit)) {
        if (f40 == 0) goto nx;
        if (UnitActor_IsVisibleByUnit(scannedUnit) == 0) goto nx;
    }
    if (Unit_TestStateFlagOne(scannedUnit) != 0) {
        if (f4 == 0) goto nx;
    }
    if (Unit_HaveDifferentUnitFlagsBit0(scannedUnit, listContext->referenceUnit) != 0) {
        if (f2 == 0) goto nx;
    } else {
        if (f1 == 0) goto nx;
    }
    if (listContext->referenceUnit == scannedUnit && includeReferenceUnit == 0) goto nx;
    listContext->units[unitCount] = scannedUnit;
    unitCount++;
nx:
    unitIndex++;
c1:
    if (unitIndex < 0x12) goto b1;
    if (unitCount != 0) {
        if (sortMode == 3) listContext->primaryResourceMeanAccumulator = 0;
        unitIndex = 0;
        goto c2;
    b2:
        switch (sortMode) {
        case 3:
            listContext->primaryResourceMeanAccumulator += Unit_GetProperty(listContext->units[unitIndex], 0x1d);
            break;
        case 4:
            ((BattleUnitSortRecordView *)&sortRecords[0].randomSortKey)[unitIndex].v = Rand_NextU32(0);
            break;
        }
        sortRecords[unitIndex].v = listContext->units[unitIndex];
        unitIndex++;
    c2:
        if (unitIndex < unitCount) goto b2;
        if (sortMode == 3) listContext->primaryResourceMeanAccumulator = _u32_div_f(listContext->primaryResourceMeanAccumulator, unitCount);
        Array_SortRecordsWithWorkspace(sortWorkspace, sortRecords, 8, unitCount, gUnitListBattleUnitSortComparators[sortMode]);
        unitIndex = 0;
        goto c3;
    b3:
        listContext->units[unitIndex] = sortRecords[unitIndex].v;
        unitIndex++;
    c3:
        if (unitIndex < unitCount) goto b3;
    }
    listContext->unitCount = unitCount;
    return unitCount;
}
