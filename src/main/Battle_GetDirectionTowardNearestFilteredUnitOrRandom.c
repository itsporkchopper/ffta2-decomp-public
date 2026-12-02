#include "types.h"
extern s32 Unit_TestFlag(u32, s32);
extern s32 Rand_NextU16(void);
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern BOOL Unit_AreOnOpposingSides(u32, u32);
extern s32 Unit_GetBattleSlotProperty(u32, u32);
extern s32 abs(s32);
extern u8 Dir_FromDelta(s32, s32);
/* best lives in the unused fourth argument register slot (r3 is never read) */
u8 Battle_GetDirectionTowardNearestFilteredUnitOrRandom(u32 unit, s32 originTileX, s32 originTileY, s32 best)
{
    u32 unitList[12];
    s32 unitCount;
    s32 flag0x1eSet;
    s32 i;
    s8 nearestDeltaX;
    s8 nearestDeltaY;
    s8 dx;
    s8 dy;
    s32 distance;
    if ((i = Unit_TestFlag(unit, 0x1d)) != 0) return Rand_NextU16() % 4;
    flag0x1eSet = Unit_TestFlag(unit, 0x1e);
    nearestDeltaY = 0;
    nearestDeltaX = 0;
    best = 0x400;
    unitCount = UnitList_CollectUnits(5, 0, unitList, 12);
    i = 0;
    goto cond;
body:
    if (unit != unitList[i]) {
        if (flag0x1eSet) {
            if (Unit_AreOnOpposingSides(unit, unitList[i])) goto next;
        } else {
            if (!Unit_AreOnOpposingSides(unit, unitList[i])) goto next;
        }
        {
            dx = Unit_GetBattleSlotProperty(unitList[i], 0x2e);
            dy = Unit_GetBattleSlotProperty(unitList[i], 0x2f);
            dx = dx - originTileX;
            dy = dy - originTileY;
            distance = abs(dx) + abs(dy);
            if (distance < best) { nearestDeltaX = dx; best = distance; nearestDeltaY = dy; }
        }
    }
next:
    i++;
cond:
    if (i < unitCount) goto body;
    if (nearestDeltaX != 0 || nearestDeltaY != 0) return Dir_FromDelta(nearestDeltaX, nearestDeltaY);
    return Rand_NextU16() % 4;
}
