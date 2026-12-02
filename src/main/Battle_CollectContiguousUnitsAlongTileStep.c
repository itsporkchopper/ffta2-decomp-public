#include "battle_context.h"

extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 UnitActor_FindUnitAtTile(u8 *, u32, u32);

s32 Battle_CollectContiguousUnitsAlongTileStep(BattleContext *battleContext, s32 originUnit, s32 *unitsOut, s32 unused, s32 dx, s32 dy)
{
    s8 x = Unit_GetBattleSlotProperty(originUnit, 0x2e) + *(s8 *)&dx;
    s8 y = Unit_GetBattleSlotProperty(originUnit, 0x2f) + *(s8 *)&dy;
    s32 collectedUnitCount = 0;
    s32 tileUnit;
    s32 i;
    s32 isNewUnit;
    s32 collectedUnit;
    for (;;) {
        tileUnit = UnitActor_FindUnitAtTile((u8 *)&battleContext->actorManager, (u8)x, (u8)y);
        if (tileUnit == 0) break;
        if (tileUnit != originUnit) {
            isNewUnit = 1;
            i = 0;
            goto cond;
        body:
            collectedUnit = unitsOut[i];
            if (collectedUnit == tileUnit) {
                isNewUnit = 0;
                goto done;
            }
            i++;
        cond:
            if (i < collectedUnitCount) goto body;
        done:
            if (isNewUnit) {
                unitsOut[collectedUnitCount] = tileUnit;
                collectedUnitCount++;
            }
        }
        x += *(s8 *)&dx;
        y += *(s8 *)&dy;
    }
    return collectedUnitCount;
}
