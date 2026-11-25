#include "types.h"

typedef struct { s16 x, y; } WorldMapPointAccess;
typedef struct { u8 pad[4]; s32 x, y; } WorldMapCursorSlotAccess;
typedef struct WorldMapCursorMoveAccess {
    u8 pad0[0xd8]; u8 *pointData;
    u8 pad1[0x1bc - 0xdc]; WorldMapCursorSlotAccess *cursorSlot;
} WorldMapCursorMoveAccess;
extern WorldMapCursorMoveAccess *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];

void WorldMap_MoveCursorToArea(s32 areaIndex)
{
    s32 pointIndex = gWorldMapAreaPointIndices[areaIndex];
    u8 *pointBytes = gWorldMap->pointData + 8;
    WorldMapCursorSlotAccess *cursorSlot = gWorldMap->cursorSlot;
    WorldMapPointAccess *areaPoint = (WorldMapPointAccess *)pointBytes + pointIndex;
    cursorSlot->x = *(s16 *)(pointBytes + (pointIndex << 2)) << 12;
    gWorldMap->cursorSlot->y = areaPoint->y << 12;
}
