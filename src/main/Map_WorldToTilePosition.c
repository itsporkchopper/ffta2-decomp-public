#include "types.h"
void Map_WorldToTilePosition(s16 *tileXOut, s16 *tileHeightOut, s16 *tileYOut, s32 worldX, s16 worldHeight, s16 worldZ)
{
    if (tileXOut != 0) *tileXOut = worldX / 32;
    if (tileHeightOut != 0) *tileHeightOut = worldHeight / 16;
    if (tileYOut != 0) *tileYOut = worldZ / 32;
}
