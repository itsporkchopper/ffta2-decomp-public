#include "types.h"
#pragma opt_strength_reduction off


typedef struct { s16 x, y, w, h; } R;
typedef struct { u8 pad[0xf4]; s32 maxScrollX; s32 maxScrollY; u8 pad2[0x83a0 - 0xfc]; R rectangles[21]; } G;
extern G *gWorldMap;
extern u32 WorldMap_IsAreaEntryEnabled(u32 i);

void WorldMap_GetScrollBounds(s32 *minXOut, s32 *maxXOut, s32 *minYOut, s32 *maxYOut)
{
    u32 rectangleIndex;
    s32 minX, maxX, minY, maxY;
    G *worldMap;
    s32 maxScrollX, maxScrollY;

    s32 zero = 0;
    maxX = 0x80000001;
    minX = maxX - 2;
    *minXOut = zero;
    *maxXOut = zero;
    *minYOut = zero;
    *maxYOut = zero;
    maxY = maxX;
    minY = minX;
    rectangleIndex = 1;
    goto test;
body:
    {
        if (WorldMap_IsAreaEntryEnabled(rectangleIndex) == 1) {
            R *rectangle = &gWorldMap->rectangles[rectangleIndex];
            s32 x = rectangle->x;
            s32 endX = x + rectangle->w;
            s32 y;
            s32 endY;
            if (maxX < endX) maxX = endX;
            if (minX > x) minX = x;
            y = rectangle->y;
            endY = y + rectangle->h;
            if (maxY < endY) maxY = endY;
            if (minY > y) minY = y;
        }
    }
    rectangleIndex++;
test:
    if (rectangleIndex < 0x15) goto body;
    if (maxY == 0x80000001 || maxX == 0x80000001) return;
    if (minY == 0x7fffffff || minX == 0x7fffffff) return;
    worldMap = gWorldMap;
    minX -= 0x30;
    if (minX < 0) minX = 0;
    maxScrollX = worldMap->maxScrollX;
    if (minX > maxScrollX) minX = maxScrollX;
    maxX -= 0xd0;
    if (maxX < minX) maxX = minX;
    if (maxX > maxScrollX) maxX = maxScrollX;
    minY -= 0x30;
    maxScrollY = worldMap->maxScrollY;
    if (minY < 0) minY = 0;
    if (minY > maxScrollY) minY = maxScrollY;
    maxY -= 0x80;
    if (maxY < minY) maxY = minY;
    if (maxY > maxScrollY) maxY = maxScrollY;
    *minXOut = minX << 12;
    *maxXOut = maxX << 12;
    *minYOut = minY << 12;
    *maxYOut = maxY << 12;
}
