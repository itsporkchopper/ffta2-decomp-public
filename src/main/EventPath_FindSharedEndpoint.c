#include "event_path.h"
#pragma opt_strength_reduction off
s32 EventPath_FindSharedEndpoint(EventPathEndpointIndices *endpointIndices, EventPathPoint *firstPath, EventPathPoint *secondPath)
{
    u32 firstX, firstY, secondX, secondY;
    s32 i;
    EventPathPoint *point;
    endpointIndices->firstPathIndex = 0;
    endpointIndices->secondPathIndex = 0;
    firstX = firstPath[0].destinationTileX;
    secondX = secondPath[0].destinationTileX;
    firstY = firstPath[0].destinationTileY;
    secondY = secondPath[0].destinationTileY;
    if (firstX == secondX && firstY == secondY) return 1;
    i = 0;
    goto c1;
b1:
    point = &secondPath[i];
    if (point->opcode == 0xff) {
        secondX = point->destinationTileX;
        secondY = point->destinationTileY;
        endpointIndices->secondPathIndex = i;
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
    if (point->opcode == 0xff) {
        firstX = point->destinationTileX;
        firstY = point->destinationTileY;
        endpointIndices->firstPathIndex = i;
        goto d2;
    }
    i++;
c2:
    if (i < 0x10) goto b2;
d2:
    if (firstX == secondX && firstY == secondY) return 3;
    secondX = secondPath[0].destinationTileX;
    secondY = secondPath[0].destinationTileY;
    endpointIndices->secondPathIndex = 0;
    if (firstX == secondX && firstY == secondY) return 4;
    return 0;
}
