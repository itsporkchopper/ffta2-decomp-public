#include "world_map_state.h"
extern WorldMapState *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetByteVariable(u32 a);
extern void WorldMap_ClampScrollOffsetToCursorX(void);
extern void WorldMap_ClampScrollOffset(void);
void WorldMap_PrepareShipLineTravel(void)
{
    s32 selectedAreaId = (SaveData_GetByteVariable(0x16) == 9) ? 10 : 9;
    s32 pointIndex = gWorldMapAreaPointIndices[selectedAreaId];
    WorldMapPoint *areaPoints = (WorldMapPoint *)(gWorldMap->worldPointData + 8);
    gWorldMap->markerEffectSlot->positionX = areaPoints[pointIndex].x << 12;
    gWorldMap->cursorEffectSlot->positionX = gWorldMap->markerEffectSlot->positionX;
    gWorldMap->markerEffectSlot->positionY = areaPoints[pointIndex].y << 12;
    gWorldMap->cursorEffectSlot->positionY = gWorldMap->markerEffectSlot->positionY;
    gWorldMap->cursorEffectSlot->playbackAndDrawingEnabled = 0;
    gWorldMap->scrollX = (areaPoints[pointIndex].x + 0x80) << 12;
    gWorldMap->scrollY = 0;
    WorldMap_ClampScrollOffsetToCursorX();
    WorldMap_ClampScrollOffset();
}
