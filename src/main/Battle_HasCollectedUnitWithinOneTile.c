#include "types.h"
extern s32 UnitList_CollectUnits(s32 mode, s32 selectionArgument, u32 *unitsOut, s32 max);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 abs(s32 x);
#pragma opt_lifetimes off
#pragma opt_propagation off
BOOL Battle_HasCollectedUnitWithinOneTile(u32 unit)
{
    u32 self;
    s32 collectedUnitCount;
    u32 collectedUnits[12];
    s32 i;
    s32 x;
    s32 y;
    s32 ox;
    s32 oy;
    u32 otherUnit;
    self = unit;
    collectedUnitCount = UnitList_CollectUnits(5, 0, collectedUnits, 12);
    x = (u8)Unit_GetBattleSlotProperty(self, 0x2e);
    y = (u8)Unit_GetBattleSlotProperty(self, 0x2f);
    i = 0;
    goto cond;
body:
    otherUnit = collectedUnits[i];
    if (otherUnit != self) {
        ox = (u8)Unit_GetBattleSlotProperty(otherUnit, 0x2e);
        oy = (u8)Unit_GetBattleSlotProperty(otherUnit, 0x2f);
        ox = abs(ox - x);
        oy = abs(oy - y);
        if (ox + oy <= 1)
            return 1;
    }
    i++;
cond:
    if (i < collectedUnitCount) goto body;
    return 0;
}
