#include "world_map_state.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off

typedef struct { u16 active; s16 transformMode; s32 x; s32 y; s32 verticalOffset; } WorldMapCursorSlotAccess;
extern WorldMapState *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];

void WorldMap_ResetCursorToArea(u32 a, u32 areaIndex)
{
    WorldMapPoint *areaPoints;
    WorldMapState *worldMap;
    s32 pointIndex;
    WorldMapCursorSlotAccess *cursorSlot;
    s32 zero;
    worldMap = gWorldMap;
    zero = 0;
    areaPoints = (WorldMapPoint *)(worldMap->worldPointData + 8);
    pointIndex = gWorldMapAreaPointIndices[areaIndex];
    cursorSlot = (WorldMapCursorSlotAccess *)worldMap->cursorEffectSlot;
    cursorSlot->transformMode = zero;
    cursorSlot->x = areaPoints[pointIndex].x << 12;
    cursorSlot->y = areaPoints[pointIndex].y << 12;
    cursorSlot->verticalOffset = zero;
}
