#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 a, endMarker, tileX, tileY; } E;
s32 EventPath_FindSharedEndpoint(u8 *endpointIndices, E *firstPath, E *secondPath)
{
    u32 firstX, firstY, secondX, secondY;
    s32 i;
    E *point;
    endpointIndices[0] = 0;
    endpointIndices[1] = 0;
    firstX = firstPath[0].tileX;
    secondX = secondPath[0].tileX;
    firstY = firstPath[0].tileY;
    secondY = secondPath[0].tileY;
    if (firstX == secondX && firstY == secondY) return 1;
    i = 0;
    goto c1;
b1:
    point = &secondPath[i];
    if (point->endMarker == 0xff) {
        secondX = point->tileX;
        secondY = point->tileY;
        endpointIndices[1] = i;
        goto d1;
    }
    i++;
c1:
    if (i < 0x10) goto b1;
d1:
    if (firstX == secondX && firstY == secondY) return 2;
    i = 0;
    goto c2;
b2:
    point = &firstPath[i];
    if (point->endMarker == 0xff) {
        firstX = point->tileX;
        firstY = point->tileY;
        endpointIndices[0] = i;
        goto d2;
    }
    i++;
c2:
    if (i < 0x10) goto b2;
d2:
    if (firstX == secondX && firstY == secondY) return 3;
    secondX = secondPath[0].tileX;
    secondY = secondPath[0].tileY;
    endpointIndices[1] = 0;
    if (firstX == secondX && firstY == secondY) return 4;
    return 0;
}
