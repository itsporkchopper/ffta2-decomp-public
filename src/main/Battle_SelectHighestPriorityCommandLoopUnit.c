#include "types.h"
extern s32 UnitList_CollectUnits(s32 a, s32 b, u32 *c, s32 d);
extern void MATH_QSort(u32 *base, s32 n, s32 size, void *cmp, s32 e);
extern s32 Unit_IsEligibleForCommandLoopSelection(u32 a);
extern s32 Battle_CompareCommandLoopUnitPriority(u32 *a, u32 *b);
u32 Battle_SelectHighestPriorityCommandLoopUnit(void)
{
    u32 list[12];
    s32 n = UnitList_CollectUnits(5, 0, list, 12);
    if (n == 0)
        return 0;
    MATH_QSort(list, n, 4, Battle_CompareCommandLoopUnitPriority, 0);
    if (Unit_IsEligibleForCommandLoopSelection(list[0]) != 0)
        return list[0];
    return 0;
}
