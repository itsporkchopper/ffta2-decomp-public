#include "types.h"
extern u32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern s32 Battle_CollectRadiusSixteenDiamondTiles(u32 unit, u32 centerTileX, u32 centerTileY, s32 tilePairsOut);
s32 Battle_CollectUnitCenteredDiamondTiles(u32 unit, s32 tilePairsOut)
{
    u32 x = (u8)Unit_GetBattleSlotProperty(unit, 0x2e);
    u32 y = (u8)Unit_GetBattleSlotProperty(unit, 0x2f);
    return Battle_CollectRadiusSixteenDiamondTiles(unit, x, y, tilePairsOut);
}
