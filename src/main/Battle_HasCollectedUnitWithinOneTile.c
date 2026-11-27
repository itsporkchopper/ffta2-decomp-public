#include "types.h"
extern s32 UnitList_CollectUnits(s32 a, s32 b, u32 *c, s32 d);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern s32 abs(s32 a);
#pragma opt_lifetimes off
#pragma opt_propagation off
BOOL Battle_HasCollectedUnitWithinOneTile(u32 a)
{
    u32 self;
    s32 n;
    u32 list[12];
    s32 i;
    s32 x;
    s32 y;
    s32 ox;
    s32 oy;
    u32 o;
    self = a;
    n = UnitList_CollectUnits(5, 0, list, 12);
    x = (u8)Unit_GetBattleSlotProperty(self, 0x2e);
    y = (u8)Unit_GetBattleSlotProperty(self, 0x2f);
    i = 0;
    goto cond;
body:
    o = list[i];
    if (o != self) {
        ox = (u8)Unit_GetBattleSlotProperty(o, 0x2e);
        oy = (u8)Unit_GetBattleSlotProperty(o, 0x2f);
        ox = abs(ox - x);
        oy = abs(oy - y);
        if (ox + oy <= 1)
            return 1;
    }
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
