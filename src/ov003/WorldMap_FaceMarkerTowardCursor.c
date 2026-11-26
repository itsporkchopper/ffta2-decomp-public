#include "types.h"

typedef struct { u8 p0[4]; s32 x; s32 y; } WorldMapPositionAccess;
typedef struct { u8 pad[0x1bc]; WorldMapPositionAccess *cursor; WorldMapPositionAccess *marker; u8 pad2[0x2d8 - 0x1c4]; s32 directionSequence; } WorldMapMarkerFacingAccess;
extern WorldMapMarkerFacingAccess *gWorldMap;
extern s32 WorldMap_GetDirectionSequence(float a, float b, float c, float d);

void WorldMap_FaceMarkerTowardCursor(void)
{
    WorldMapPositionAccess *cursor = gWorldMap->cursor;
    WorldMapPositionAccess *marker = gWorldMap->marker;
    float cursorX = cursor->x;
    float cursorY = cursor->y;
    float markerX = marker->x;
    float markerY = marker->y;
    gWorldMap->directionSequence = WorldMap_GetDirectionSequence(cursorX, cursorY, markerX, markerY);
}
