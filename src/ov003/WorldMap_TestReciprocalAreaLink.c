#include "world_map_state.h"
#pragma opt_loop_invariants off
extern WorldMapState *gWorldMap;
extern u32 WorldMap_GetNodeSaveFlag4E0(u32 x);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
BOOL WorldMap_TestReciprocalAreaLink(s32 firstAreaIndex, s32 secondAreaIndex) {
    s32 secondAreaId;
    s32 firstAreaId;
    volatile WorldMapAreaNodeRange *firstAreaRange;
    s32 firstAreaNodeId;
    firstAreaId = firstAreaIndex + 1;
    secondAreaId = secondAreaIndex + 1;
    firstAreaRange = &gWorldMap->areaNodeRanges[firstAreaId];
    firstAreaNodeId = firstAreaRange->firstNodeId;
    goto cond;
body:
    {
        if (WorldMap_GetNodeSaveFlag4E0(firstAreaNodeId) != 0) {
            WorldMapNodeDefinition *nodeLinks = gWorldMap->nodeDefinitions;
            u32 outgoingAreaId = nodeLinks[firstAreaNodeId].linkedAreaId;
            if (outgoingAreaId != 0 && outgoingAreaId == secondAreaId) {
                volatile WorldMapAreaNodeRange *returnAreaRange = &gWorldMap->areaNodeRanges[outgoingAreaId];
                s32 returnAreaNodeId;
                returnAreaNodeId = returnAreaRange->firstNodeId;
                goto cond2;
            body2:
                {
                    u32 returnAreaId = nodeLinks[returnAreaNodeId].linkedAreaId;
                    if (returnAreaId != 0 && firstAreaId == returnAreaId) return 1;
                }
                returnAreaNodeId++;
            cond2:
                if (returnAreaNodeId <= returnAreaRange->lastNodeId) goto body2;
            }
        }
    }
    firstAreaNodeId++;
cond:
    if (firstAreaNodeId <= firstAreaRange->lastNodeId) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
