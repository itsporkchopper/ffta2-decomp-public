#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];

void WorldMap_MoveCursorToArea(s32 areaIndex)
{
    s32 pointIndex = gWorldMapAreaPointIndices[areaIndex];
    u8 *pointBytes = gWorldMap->worldPointData + 8;
    WorldMapEffectSlot *cursorSlot = gWorldMap->cursorEffectSlot;
    WorldMapPoint *areaPoint = (WorldMapPoint *)pointBytes + pointIndex;
    cursorSlot->positionX = *(s16 *)(pointBytes + (pointIndex << 2)) << 12;
    gWorldMap->cursorEffectSlot->positionY = areaPoint->y << 12;
}
