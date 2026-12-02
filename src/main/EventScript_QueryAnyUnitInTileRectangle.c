#include "types.h"
extern u32 SaveData_GetByteVariable(u32 variableIndex);
extern s32 EventScript_TestTileRectangleOccupancy(s32 unit, u32 x0, u32 y0, u32 x1, u32 y1);
s32 EventScript_QueryAnyUnitInTileRectangle(s32 firstCornerTile, s32 secondCornerTile)
{
    u32 firstCornerTileX = (firstCornerTile >> 8) & 0xff;
    u32 firstCornerTileY = firstCornerTile & 0xff;
    u32 secondCornerTileX = (secondCornerTile >> 8) & 0xff;
    u32 secondCornerTileY = secondCornerTile & 0xff;
    if (firstCornerTileX >= 0xc4) firstCornerTileX = SaveData_GetByteVariable(firstCornerTileX);
    if (firstCornerTileY >= 0xc4) firstCornerTileY = SaveData_GetByteVariable(firstCornerTileY);
    if (secondCornerTileX >= 0xc4) secondCornerTileX = SaveData_GetByteVariable(secondCornerTileX);
    if (secondCornerTileY >= 0xc4) secondCornerTileY = SaveData_GetByteVariable(secondCornerTileY);
    return EventScript_TestTileRectangleOccupancy(0, firstCornerTileX, firstCornerTileY, secondCornerTileX, secondCornerTileY);
}
