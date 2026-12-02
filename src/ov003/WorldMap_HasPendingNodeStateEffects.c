#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern s32 SaveData_GetByteVariable(u32 a);
extern s32 SaveData_GetFlag(u16 a);

BOOL WorldMap_HasPendingNodeStateEffects(void)
{
    s32 nodeId;
    WorldMapAreaNodeRange *currentAreaRange = &gWorldMap->areaNodeRanges[SaveData_GetByteVariable(0x16)];
    nodeId = currentAreaRange->firstNodeId;
    goto test;
body:
    if (SaveData_GetFlag(nodeId + 0x58d) != 0) {
        return 1;
    }
    nodeId++;
test:
    if (nodeId <= currentAreaRange->lastNodeId) goto body;
    return 0;
}
