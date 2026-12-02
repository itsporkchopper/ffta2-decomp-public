#include "world_map_state.h"
extern WorldMapState *gWorldMap;
#pragma opt_loop_invariants off
u32 WorldMap_IsAreaNotInJumpList(s32 areaId)
{
    s32 i = 0;
    WorldMapState *worldMap = gWorldMap;
    goto cond;
body:
    if (areaId == worldMap->areaSelectionList[i]) {
        return 0;
    }
    i++;
cond:
    if (i < worldMap->areaSelectionCount) goto body;
    return 1;
}
