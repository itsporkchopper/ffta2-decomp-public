#include "types.h"
extern s32 UnitList_CollectUnits(s32 mode, s32 selectionArgument, u32 *unitsOut, s32 max);
extern void MATH_QSort(u32 *base, s32 elementCount, s32 elementSize, void *comparator, s32 workBuffer);
extern s32 Unit_IsEligibleForCommandLoopSelection(u32 unit);
extern s32 Battle_CompareCommandLoopUnitPriority(u32 *leftUnitEntry, u32 *rightUnitEntry);
u32 Battle_SelectHighestPriorityCommandLoopUnit(void)
{
    u32 collectedUnits[12];
    s32 collectedUnitCount = UnitList_CollectUnits(5, 0, collectedUnits, 12);
    if (collectedUnitCount == 0)
        return 0;
    MATH_QSort(collectedUnits, collectedUnitCount, 4, Battle_CompareCommandLoopUnitPriority, 0);
    if (Unit_IsEligibleForCommandLoopSelection(collectedUnits[0]) != 0)
        return collectedUnits[0];
    return 0;
}
