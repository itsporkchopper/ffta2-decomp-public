#include "types.h"

extern void Map_GetTileInfo(void *tileInfo, s32 tileX, s32 tileY);
extern void *Unit_GetBattleSlotProperty(void *unit, s32 propertyId);
extern s32 Map_GetTileHeightForMovementProfile(void *movementProfile, void *tileInfo);

s32 Unit_GetMovementTileHeight(void *unit, s32 tileX, s32 tileY)
{
    u32 buf[3];
    Map_GetTileInfo(buf, tileX, tileY);
    return Map_GetTileHeightForMovementProfile(Unit_GetBattleSlotProperty(unit, 0x45), buf);
}
