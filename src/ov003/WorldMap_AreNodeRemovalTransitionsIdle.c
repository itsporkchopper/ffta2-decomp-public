#include "types.h"

typedef struct { u8 pad0[2]; s16 removalState; u8 pad[0x2c]; } WorldMapNodeRemovalAccess;
typedef struct { u8 pad[0x8000]; u8 pad2[0x360]; WorldMapNodeRemovalAccess *nodeEntries; s32 nodeCount; } WorldMapRemovalContextAccess;
extern WorldMapRemovalContextAccess *gWorldMap;

#pragma opt_strength_reduction off
BOOL WorldMap_AreNodeRemovalTransitionsIdle(void)
{
    WorldMapRemovalContextAccess *worldMap = gWorldMap;
    s32 i = 0;
    goto test;
body:
    if (worldMap->nodeEntries[i].removalState != 0) {
        return 0;
    }
    i++;
test:
    if (i < worldMap->nodeCount) goto body;
    return 1;
}
#pragma opt_strength_reduction reset
