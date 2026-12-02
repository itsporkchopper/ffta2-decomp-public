#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetByteVariable(s32 n);

void WorldMap_ResetMarkerToCurrentArea(void)
{
    s32 pointIndex = gWorldMapAreaPointIndices[SaveData_GetByteVariable(0x16)];
    WorldMapState *worldMap = gWorldMap;
    WorldMapEffectSlot *markerSlot = worldMap->markerEffectSlot;
    WorldMapPoint *worldPoints = (WorldMapPoint *)(worldMap->worldPointData + 8);
    WorldMapPoint *areaPoint;
    markerSlot->positionX = worldPoints[pointIndex].x << 12;
    areaPoint = &worldPoints[pointIndex];
    gWorldMap->markerEffectSlot->positionY = areaPoint->y << 12;
}
