#include "types.h"
#include "unit.h"
extern s32 UnitList_CollectUnits(s32, s32, u32 *, s32);
extern u32 Unit_GetProperty(u32, s32);
extern void MATH_QSort(u32 *, s32, s32, void *, s32);
extern s32 BattleScript_CompareUnitPresence();
static inline BOOL fl(u32 unitKey)
{
    return (Unit_GetProperty(unitKey, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
}
#pragma opt_lifetimes off
s32 BattleScript_CollectLivingNonEnemyUnits(u32 *unitKeys, s32 capacity)
{
    s32 unitCount;
    s32 unitIndex;
    unitCount = UnitList_CollectUnits(5, 0, unitKeys, capacity);
    if (unitCount == 0) return 0;
    unitIndex = 0;
    goto c1;
b1:
    if (fl(unitKeys[unitIndex])) unitKeys[unitIndex] = 0;
    unitIndex++;
c1:
    if (unitIndex < unitCount) goto b1;
    unitIndex = 0;
    MATH_QSort(unitKeys, unitCount, 4, BattleScript_CompareUnitPresence, 0);
    goto c2;
b2:
    if (unitKeys[unitIndex] == 0) {
#ifdef BUGFIX
        unitCount = unitIndex;
#else
        //! @bug The returned count includes the first empty slot.
        unitCount = unitIndex + 1;
#endif
        goto out;
    }
    unitIndex++;
c2:
    if (unitIndex < unitCount) goto b2;
out:
    return unitCount;
}
