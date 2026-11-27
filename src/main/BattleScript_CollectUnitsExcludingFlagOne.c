#include "types.h"
extern s32 UnitList_CollectUnits(s32, s32, u32 *, s32);
extern u32 Unit_GetProperty(u32, s32);
extern void MATH_QSort(u32 *, s32, s32, void *, s32);
extern s32 BattleScript_CompareUnitPresence();
static inline BOOL fl(u32 e)
{
    return (Unit_GetProperty(e, 8) & 1) != 0;
}
#pragma opt_lifetimes off
s32 BattleScript_CollectUnitsExcludingFlagOne(u32 *a, s32 b)
{
    s32 n;
    s32 i;
    n = UnitList_CollectUnits(5, 0, a, b);
    if (n == 0) return 0;
    i = 0;
    goto c1;
b1:
    if (fl(a[i])) a[i] = 0;
    i++;
c1:
    if (i < n) goto b1;
    i = 0;
    MATH_QSort(a, n, 4, BattleScript_CompareUnitPresence, 0);
    goto c2;
b2:
    if (a[i] == 0) { n = i + 1; goto out; }
    i++;
c2:
    if (i < n) goto b2;
out:
    return n;
}
