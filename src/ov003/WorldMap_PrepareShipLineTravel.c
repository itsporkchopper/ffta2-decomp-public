#include "types.h"
typedef struct { s16 x; s16 y; } WorldMapPointAccess;
typedef struct { u8 pad0[4]; s32 x; s32 y; u8 pad1[0x50 - 0xc]; s32 z; } WorldMapTravelSlotAccess;
typedef struct {
    u8 pad0[0xd8 - 0x0]; u8 *pointData;
    u8 pad1[0xec - 0xdc]; s32 scrollX; s32 scrollY;
    u8 pad2[0x1bc - 0xf4]; WorldMapTravelSlotAccess *cursorSlot; WorldMapTravelSlotAccess *markerSlot;
} WorldMapShipPreparationAccess;
extern WorldMapShipPreparationAccess *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetByteVariable(u32 a);
extern void WorldMap_ClampScrollOffsetToCursorX(void);
extern void WorldMap_ClampScrollOffset(void);
void WorldMap_PrepareShipLineTravel(void)
{
    s32 selectedAreaId = (SaveData_GetByteVariable(0x16) == 9) ? 10 : 9;
    s32 pointIndex = gWorldMapAreaPointIndices[selectedAreaId];
    WorldMapPointAccess *areaPoints = (WorldMapPointAccess *)(gWorldMap->pointData + 8);
    gWorldMap->markerSlot->x = areaPoints[pointIndex].x << 12;
    gWorldMap->cursorSlot->x = gWorldMap->markerSlot->x;
    gWorldMap->markerSlot->y = areaPoints[pointIndex].y << 12;
    gWorldMap->cursorSlot->y = gWorldMap->markerSlot->y;
    gWorldMap->cursorSlot->z = 0;
    gWorldMap->scrollX = (areaPoints[pointIndex].x + 0x80) << 12;
    gWorldMap->scrollY = 0;
    WorldMap_ClampScrollOffsetToCursorX();
    WorldMap_ClampScrollOffset();
}
