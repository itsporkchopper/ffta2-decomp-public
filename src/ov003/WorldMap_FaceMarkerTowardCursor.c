#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern s32 WorldMap_GetDirectionSequence(float targetX, float targetY, float originX, float originY);

void WorldMap_FaceMarkerTowardCursor(void)
{
    WorldMapEffectSlot *cursor = gWorldMap->cursorEffectSlot;
    WorldMapEffectSlot *marker = gWorldMap->markerEffectSlot;
    float cursorX = cursor->positionX;
    float cursorY = cursor->positionY;
    float markerX = marker->positionX;
    float markerY = marker->positionY;
    gWorldMap->requestedMarkerSequence = WorldMap_GetDirectionSequence(cursorX, cursorY, markerX, markerY);
}
