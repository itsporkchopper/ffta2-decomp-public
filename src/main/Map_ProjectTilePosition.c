#include "types.h"
extern void Map_ProjectWorldPosition(s16 *, s16 *, s16 *, s16, s16, s16);
void Map_ProjectTilePosition(s16 *screenXOut, s16 *screenYOut, s16 *depthOut, s16 tileX, s16 tileHeight, s16 tileY)
{
    Map_ProjectWorldPosition(screenXOut, screenYOut, depthOut, tileX * 32 + 16, tileHeight * 16, tileY * 32 + 16);
}
