#include "types.h"

typedef struct { u8 pad[0xec]; s32 scrollX; s32 scrollY; } G;
extern G *gWorldMap;
extern void WorldMap_GetScrollBounds(s32 *a, s32 *b, s32 *c, s32 *d);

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
