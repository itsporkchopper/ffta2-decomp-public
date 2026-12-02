#include "types.h"
extern void Dir_GetDelta(s32 direction, s8 *deltaX, s8 *deltaY);
extern void Unit_GetTilePosition(s32 unit, u8 *tileXOut, u8 *tileYOut);
extern void UnitActor_QueueWeaponTileAnimationByUnit(s32 unit, s32 targetTileX, s32 targetTileY);

void UnitActor_QueueWeaponAnimationInDirectionByUnit(s32 unit, s32 direction)
{
    s8 deltaX, deltaY;
    u8 targetTileX, targetTileY;
    Dir_GetDelta(direction, &deltaX, &deltaY);
    Unit_GetTilePosition(unit, &targetTileX, &targetTileY);
    targetTileX = targetTileX + deltaX;
    targetTileY = targetTileY + deltaY;
    UnitActor_QueueWeaponTileAnimationByUnit(unit, targetTileX, targetTileY);
}
