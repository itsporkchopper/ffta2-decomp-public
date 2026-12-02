#include "world_map_state.h"
#pragma opt_propagation off
extern WorldMapState *gWorldMap;
extern void *memcpy(void *dst, void *src, u32 n);
#define D (gWorldMap->routeSearchDepth)
#define MX (gWorldMap->selectedRouteEdgeCount)
void WorldMap_SelectShortestRoute(WorldMapRouteSearchNode *node, s32 arg) {
    s32 i;
    s32 savedDepth;
    s32 found;
    found = 0;
    i = 0;
    savedDepth = D;
    goto cond;
body:
    {
        if (node->children[i] != 0) {
            gWorldMap->searchRouteEdges[D] = node->children[i]->edgeIndex;
            D++;
            WorldMap_SelectShortestRoute(node->children[i], arg);
            found = 1;
            D = savedDepth;
        }
    }
    i++;
cond:
    if (i < 8) goto body;
    if (found) return;
    if (node->destinationReached == 0) return;
    { s32 pathEdgeCount = D; if (MX > pathEdgeCount) {
        memcpy(gWorldMap->selectedRouteEdges, gWorldMap->searchRouteEdges, pathEdgeCount);
        MX = D;
    } }
}
