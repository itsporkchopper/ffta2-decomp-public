#include "world_map_state.h"

typedef struct { u8 pad0[2]; s16 removalState; u8 pad[0x2c]; } WorldMapNodeRemovalAccess;
extern WorldMapState *gWorldMap;

#pragma opt_strength_reduction off
BOOL WorldMap_AreNodeRemovalTransitionsIdle(void)
{
    WorldMapState *worldMap = gWorldMap;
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
