#include "types.h"
extern u32 Unit_TestFlag(u32, u32);
extern void Battle_GetDirectionTowardNearestFilteredUnitOrRandom(u32, u32, u32);
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern u32 Unit_GetProperty(u32, u32);
extern u32 func_02062228(u32, u32);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern void Dir_FromDelta(s32, s32);
void Battle_GetPreferredUnitFacingDirection(u32 a, s32 b, s32 c)
{
    u32 buf[12];
    u32 found;
    s32 n, i;
    s32 dx, dy;
    if (Unit_TestFlag(a, 0x1d) != 0 || Unit_TestFlag(a, 0x1e) != 0) {
        Battle_GetDirectionTowardNearestFilteredUnitOrRandom(a, b, c);
        return;
    }
    n = UnitList_CollectUnits(5, 0, buf, 0xc);
    found = 0;
    i = 0;
    goto cond;
body:
    {
        u32 flag = (Unit_GetProperty(buf[i], 8) & 2) != 0 ? 1 : 0;
        if (flag != 0) {
            if (func_02062228(a, buf[i]) == 0) {
                found = buf[i];
                goto done;
            }
        }
    }
    if (func_02062228(a, buf[i]) == 0 && found == 0) found = buf[i];
    i++;
cond:
    if (i < n) goto body;
done:
    if (found == 0) {
        Battle_GetDirectionTowardNearestFilteredUnitOrRandom(a, b, c);
        return;
    }
    if (found == a) {
        Battle_GetDirectionTowardNearestFilteredUnitOrRandom(a, b, c);
        return;
    }
    dx = (s8)((s8)Unit_GetBattleSlotProperty(found, 0x2e) - (s8)b);
    dy = (s8)((s8)Unit_GetBattleSlotProperty(found, 0x2f) - (s8)c);
    Dir_FromDelta(dx, dy);
}
