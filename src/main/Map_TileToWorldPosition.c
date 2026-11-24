#include "types.h"
void Map_TileToWorldPosition(s16 *worldXOut, s16 *worldHeightOut, s16 *worldZOut, s32 tileX, s16 tileHeight, s16 tileY)
{
    if (worldXOut != 0) *worldXOut = tileX * 32 + 16;
    if (worldHeightOut != 0) *worldHeightOut = tileHeight * 16;
    if (worldZOut != 0) *worldZOut = tileY * 32 + 16;
}
