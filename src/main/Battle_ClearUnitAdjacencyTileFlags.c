#include "types.h"
extern void Map_GetTileDimensions(u8 *widthTilesOut, u8 *heightTilesOut);
extern void SaveData_UpdateTileFlagRectangle(s32 tileFlagField, s32 setNotClear, s32 flagValue, s32 x0, s32 y0, s32 x1, s32 y1);
extern void Unit_MarkAllBattleSlotAdjacentTileCodes(void);
void Battle_ClearUnitAdjacencyTileFlags(void)
{
    u8 mapWidthTiles, mapHeightTiles;
    Map_GetTileDimensions(&mapWidthTiles, &mapHeightTiles);
    SaveData_UpdateTileFlagRectangle(2, 0, 0, 0, 0, mapWidthTiles, mapHeightTiles);
    Unit_MarkAllBattleSlotAdjacentTileCodes();
}
