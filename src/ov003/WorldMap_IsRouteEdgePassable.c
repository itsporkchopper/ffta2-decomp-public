#include "world_map_state.h"
extern WorldMapState *gWorldMap;
extern u32 WorldMap_GetNodeSaveFlag4E0(u32 x);
#pragma opt_strength_reduction off
BOOL WorldMap_IsRouteEdgePassable(s32 fromPointIndex, s32 toPointIndex, s32 routeMode, s32 destinationPointIndex) {
    WorldMapAreaNodeRange *fromAreaRange, *toAreaRange;
    s32 fromNodeId, toNodeId;
    if (routeMode != 0) return 1;
    fromPointIndex = fromPointIndex + 1;
    toPointIndex = toPointIndex + 1;
    destinationPointIndex = destinationPointIndex + 1;
    fromAreaRange = &gWorldMap->areaNodeRanges[fromPointIndex];
    toAreaRange = &gWorldMap->areaNodeRanges[toPointIndex];
    fromNodeId = fromAreaRange->firstNodeId;
    for (;;) {
        if (toPointIndex == gWorldMap->nodeDefinitions[fromNodeId].linkedAreaId && WorldMap_GetNodeSaveFlag4E0(fromNodeId) != 0) {
            toNodeId = toAreaRange->firstNodeId;
            for (;;) {
                if (fromPointIndex == gWorldMap->nodeDefinitions[toNodeId].linkedAreaId) {
                    if (destinationPointIndex == toPointIndex) return 1;
                    if (WorldMap_GetNodeSaveFlag4E0(toNodeId) != 0) return 1;
                }
                if (toNodeId == toAreaRange->lastNodeId) break;
                toNodeId++;
            }
        }
        if (fromNodeId == fromAreaRange->lastNodeId) break;
        fromNodeId++;
    }
    return 0;
}
#pragma opt_strength_reduction reset
