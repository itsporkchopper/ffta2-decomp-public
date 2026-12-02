#include "unit.h"
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern u32 Unit_GetProperty(Unit *unit, s32 propertyId);
extern void BattleSlot_UpdateDerivedProperties(struct BattleSlot *slot);
void Battle_RefreshUnitDerivedProperties(void)
{
    u32 nonKoUnits[12];
    s32 nonKoUnitCount = UnitList_CollectUnits(5, 0, nonKoUnits, 0xc);
    s32 i = 0;
    goto cond;
body:
    BattleSlot_UpdateDerivedProperties((struct BattleSlot *)Unit_GetProperty((Unit *)nonKoUnits[i], 1));
    i++;
cond:
    if (i < nonKoUnitCount) goto body;
}
