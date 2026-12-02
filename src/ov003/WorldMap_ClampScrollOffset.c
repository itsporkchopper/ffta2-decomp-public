#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern void WorldMap_GetScrollBounds(s32 *minXOut, s32 *maxXOut, s32 *minYOut, s32 *maxYOut);

void WorldMap_ClampScrollOffset(void)
{
    s32 minX, maxX, minY, maxY;
    WorldMap_GetScrollBounds(&minX, &maxX, &minY, &maxY);
    if (gWorldMap->scrollX < minX) {
        gWorldMap->scrollX = minX;
    } else if (gWorldMap->scrollX > maxX) {
        gWorldMap->scrollX = maxX;
    }
    if (gWorldMap->scrollY < minY) {
        gWorldMap->scrollY = minY;
    } else if (gWorldMap->scrollY > maxY) {
        gWorldMap->scrollY = maxY;
    }
}
