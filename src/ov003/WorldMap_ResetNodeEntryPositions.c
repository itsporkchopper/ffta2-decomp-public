#include "types.h"

typedef struct { u8 p0[4]; s32 x; s32 y; } WorldMapCursorSlotAccess;
typedef struct { u8 pad[0x1bc]; WorldMapCursorSlotAccess *cursorSlot; u8 pad2[0x8360 - 0x1c0]; u8 *nodeEntries; s32 nodeEntryCount; } WorldMapNodePositionAccess;
extern WorldMapNodePositionAccess *gWorldMap;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void WorldMap_ResetNodeEntryPositions(s32 selectedNodeIndex)
{
    s32 i;
    s32 n;
    u8 *nodeEntries;
    WorldMapCursorSlotAccess *cursorSlot;
    nodeEntries = gWorldMap->nodeEntries;
    cursorSlot = gWorldMap->cursorSlot;
    n = gWorldMap->nodeEntryCount;
    i = 0;
    goto test;
body:
    *(s32 *)(nodeEntries + 4 + i * 0x30) = *(s32 *)(nodeEntries + i * 0x30 + 0xc);
    if (selectedNodeIndex != i) {
        *(s32 *)(nodeEntries + i * 0x30 + 8) = *(s32 *)(nodeEntries + i * 0x30 + 0x10);
    } else {
        *(s32 *)(nodeEntries + 8 + i * 0x30) = *(s32 *)(nodeEntries + i * 0x30 + 0x10);
        cursorSlot->x = *(s32 *)(nodeEntries + 4 + i * 0x30) << 12;
        cursorSlot->y = *(s32 *)(nodeEntries + 8 + i * 0x30) << 12;
    }
    i++;
test:
    if (i < n) goto body;
}
