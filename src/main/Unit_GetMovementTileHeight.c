#include "types.h"

extern void Map_GetTileInfo(void *b);
extern void *Unit_GetBattleSlotProperty(void *a, s32 b);
extern s32 Map_GetTileHeightForMovementProfile(void *a, void *b);

s32 Unit_GetMovementTileHeight(void *a)
{
    u32 buf[3];
    Map_GetTileInfo(buf);
    return Map_GetTileHeightForMovementProfile(Unit_GetBattleSlotProperty(a, 0x45), buf);
}
