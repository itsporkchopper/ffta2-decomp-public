#include "types.h"

typedef struct WorldMapPointAccess { s16 x; s16 y; } WorldMapPointAccess;
typedef struct WorldMapMarkerSlotAccess { u32 pad; s32 x; s32 y; } WorldMapMarkerSlotAccess;
typedef struct WorldMapPointDataAccess { u8 pad[8]; WorldMapPointAccess pts[1]; } WorldMapPointDataAccess;
typedef struct WorldMapMarkerResetAccess { u8 pad0[0xd8]; WorldMapPointDataAccess *pointData; u8 pad1[0x1c0 - 0xdc]; WorldMapMarkerSlotAccess *markerSlot; } WorldMapMarkerResetAccess;
extern WorldMapMarkerResetAccess *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetByteVariable(s32 n);

void WorldMap_ResetMarkerToCurrentArea(void)
{
    s32 pointIndex = gWorldMapAreaPointIndices[SaveData_GetByteVariable(0x16)];
    WorldMapMarkerResetAccess *worldMap = gWorldMap;
    WorldMapMarkerSlotAccess *markerSlot = worldMap->markerSlot;
    WorldMapPointAccess *pts = worldMap->pointData->pts;
    WorldMapPointAccess *areaPoint;
    markerSlot->x = pts[pointIndex].x << 12;
    areaPoint = &pts[pointIndex];
    gWorldMap->markerSlot->y = areaPoint->y << 12;
}
