#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off

typedef struct { s16 x, y; } WorldMapPointAccess;
typedef struct { u16 a; s16 b; s32 x; s32 y; s32 z; } WorldMapCursorSlotAccess;
typedef struct { u8 pad[0xd8]; u8 *pointData; u8 pad2[0x1bc - 0xdc]; WorldMapCursorSlotAccess *cursorSlot; } WorldMapCursorResetAccess;
extern WorldMapCursorResetAccess *gWorldMap;
extern const s8 gWorldMapAreaPointIndices[];

void WorldMap_ResetCursorToArea(u32 a, u32 areaIndex)
{
    WorldMapPointAccess *areaPoints;
    WorldMapCursorResetAccess *worldMap;
    s32 pointIndex;
    WorldMapCursorSlotAccess *cursorSlot;
    s32 zero;
    worldMap = gWorldMap;
    zero = 0;
    areaPoints = (WorldMapPointAccess *)(worldMap->pointData + 8);
    pointIndex = gWorldMapAreaPointIndices[areaIndex];
    cursorSlot = worldMap->cursorSlot;
    cursorSlot->b = zero;
    cursorSlot->x = areaPoints[pointIndex].x << 12;
    cursorSlot->y = areaPoints[pointIndex].y << 12;
    cursorSlot->z = zero;
}
