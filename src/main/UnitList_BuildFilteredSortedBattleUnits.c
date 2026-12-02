#pragma opt_lifetimes off
#pragma opt_propagation off
#include "battle_unit_sort_comparators.h"
typedef struct { u32 v; u32 randomSortKey; } BattleUnitSortRecordView;
#include "battle_action.h"
extern u32 *Battle_GetUnitTable(void);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 observerUnit, u32 observedUnit);
extern s32 Unit_GetProperty(u32 unit, s32 propertyId);
extern s32 UnitActor_IsVisibleByUnit(u32 unit);
extern s32 Unit_TestKoStatus(u32 unit);
extern s32 Unit_AreOnOpposingSides(u32 firstUnit, u32 secondUnit);
extern u32 Rand_NextU32(u32 a);
extern u32 _u32_div_f(u32 numerator, u32 denominator);
extern void Array_SortRecordsWithWorkspace(s32 *workspace, u8 *recordBase, s32 recordSize, s32 recordCount, BattleUnitSortComparator compare);
static inline BOOL chk(u32 unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
s32 UnitList_BuildFilteredSortedBattleUnits(UnitAiRuntime *listContext, u32 filterFlags, u32 sortMode)
{
    u32 includeReferenceUnit;
    BattleUnitSortRecordView sortRecords[18];
    u32 includeSameSideUnits;
    u8 sortWorkspace[0x68];
    u32 includeOpposingSideUnits;
    u32 includeKoUnits;
    u32 f40;
    s32 unitIndex;
    u32 scannedUnit;
    s32 unitCount;
    includeOpposingSideUnits = filterFlags & 2;
    includeReferenceUnit = filterFlags & 8;
    unitCount = 0;
    includeSameSideUnits = filterFlags & 1;
    unitIndex = unitCount;
    includeKoUnits = filterFlags & 4;
    f40 = filterFlags & 0x40;
    goto c1;
b1:
    scannedUnit = Battle_GetUnitTable()[unitIndex];
    if (scannedUnit == 0) goto nx;
    if (Unit_PassesObserverHiddenStateFilter(listContext->actingUnit, scannedUnit) == 0) goto nx;
    if (chk(scannedUnit)) {
        if (f40 == 0) goto nx;
        if (UnitActor_IsVisibleByUnit(scannedUnit) == 0) goto nx;
    }
    if (Unit_TestKoStatus(scannedUnit) != 0) {
        if (includeKoUnits == 0) goto nx;
    }
    if (Unit_AreOnOpposingSides(scannedUnit, listContext->actingUnit) != 0) {
        if (includeOpposingSideUnits == 0) goto nx;
    } else {
        if (includeSameSideUnits == 0) goto nx;
    }
    if (listContext->actingUnit == scannedUnit && includeReferenceUnit == 0) goto nx;
    listContext->filteredUnits[unitCount] = scannedUnit;
    unitCount++;
nx:
    unitIndex++;
c1:
    if (unitIndex < 0x12) goto b1;
    if (unitCount != 0) {
        if (sortMode == 3) listContext->meanPrimaryResource = 0;
        unitIndex = 0;
        goto c2;
    b2:
        switch (sortMode) {
        case 3:
            listContext->meanPrimaryResource += Unit_GetProperty(listContext->filteredUnits[unitIndex], 0x1d);
            break;
        case 4:
            ((BattleUnitSortRecordView *)&sortRecords[0].randomSortKey)[unitIndex].v = Rand_NextU32(0);
            break;
        }
        sortRecords[unitIndex].v = listContext->filteredUnits[unitIndex];
        unitIndex++;
    c2:
        if (unitIndex < unitCount) goto b2;
        if (sortMode == 3) listContext->meanPrimaryResource = _u32_div_f(listContext->meanPrimaryResource, unitCount);
        Array_SortRecordsWithWorkspace((s32 *)sortWorkspace, (u8 *)sortRecords, 8, unitCount, gUnitListBattleUnitSortComparators[sortMode]);
        unitIndex = 0;
        goto c3;
    b3:
        listContext->filteredUnits[unitIndex] = sortRecords[unitIndex].v;
        unitIndex++;
    c3:
        if (unitIndex < unitCount) goto b3;
    }
    listContext->filteredUnitCount = unitCount;
    return unitCount;
}
