#include "world_map_state.h"

extern WorldMapState *gWorldMap;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void WorldMap_ResetNodeEntryPositions(s32 selectedNodeIndex)
{
    s32 i;
    s32 nodeEntryCount;
    u8 *nodeEntries;
    WorldMapEffectSlot *cursorSlot;
    nodeEntries = (u8 *)gWorldMap->nodeEntries;
    cursorSlot = gWorldMap->cursorEffectSlot;
    nodeEntryCount = gWorldMap->nodeCount;
    i = 0;
    goto test;
body:
    *(s32 *)(nodeEntries + 4 + i * 0x30) = *(s32 *)(nodeEntries + i * 0x30 + 0xc);
    if (selectedNodeIndex != i) {
        *(s32 *)(nodeEntries + i * 0x30 + 8) = *(s32 *)(nodeEntries + i * 0x30 + 0x10);
    } else {
        *(s32 *)(nodeEntries + 8 + i * 0x30) = *(s32 *)(nodeEntries + i * 0x30 + 0x10);
        cursorSlot->positionX = *(s32 *)(nodeEntries + 4 + i * 0x30) << 12;
        cursorSlot->positionY = *(s32 *)(nodeEntries + 8 + i * 0x30) << 12;
    }
    i++;
test:
    if (i < nodeEntryCount) goto body;
}
