#include "types.h"
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern u32 Unit_GetProperty(u32, u32);
extern void BattleSlot_UpdateDerivedProperties(u32);
void Battle_RefreshUnitDerivedProperties(void)
{
    u32 buf[12];
    s32 n = UnitList_CollectUnits(5, 0, buf, 0xc);
    s32 i = 0;
    goto cond;
body:
    BattleSlot_UpdateDerivedProperties(Unit_GetProperty(buf[i], 1));
    i++;
cond:
    if (i < n) goto body;
}
