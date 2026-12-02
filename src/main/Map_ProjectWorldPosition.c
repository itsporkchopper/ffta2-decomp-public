#include "map_projection.h"
void Map_ProjectWorldPosition(s16 *screenXOut, s16 *screenYOut, s16 *depthOut, s16 worldX, s16 worldHeight, s16 worldZ)
{
    if (screenXOut != 0) {
        *screenXOut = (worldX - worldZ) >> 1;
        *screenXOut += 0x200;
    }
    if (screenYOut != 0) {
        *screenYOut = ((worldX + worldZ) >> 2) - (worldHeight >> 1);
        *screenYOut += 0x100;
    }
    if (depthOut != 0) {
        *depthOut = worldX + worldZ;
        *depthOut += 0x80;
    }
}
