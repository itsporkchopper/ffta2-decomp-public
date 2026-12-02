#include "world_map_state.h"
#pragma opt_lifetimes off
extern WorldMapState *gWorldMap;
extern s32 WorldMap_TestWorldRoutePointFlag(s32 worldRoutePointIndex);
extern u32 WorldMap_TestAreaRouteNodeFlag(s32 areaRouteNodeIndex);
extern u32 WorldMap_IsRouteEdgePassable(s32 fromPointIndex, s32 toPointIndex, s32 routeMode, s32 destinationPointIndex);
extern s32 WorldMap_BuildRouteTree(s32 currentPointIndex, s32 endPointIndex, WorldMapRouteSearchNode *parentNode, s32 routeMode, s32 areaNodeIndexOffset, s32 passabilityDestinationPointIndex);

#define NEWNODE(NODE, IDX, OTHER, L1, L2, L3, L4) \
    { \
        NODE = &searchPool->nodes[searchPool->allocatedNodeCount]; \
        childSlotIndex = 0; \
        goto L1; \
    L2: \
        NODE->children[childSlotIndex] = 0; \
        childSlotIndex++; \
    L1: \
        if (childSlotIndex < 8) goto L2; \
        NODE->destinationReached = 0; \
        searchPool->allocatedNodeCount++; \
        NODE->parent = parentNode; \
        childSlotIndex = 0; \
        goto L3; \
    L4: \
        if (parentNode->children[childSlotIndex] == 0) { parentNode->children[childSlotIndex] = NODE; goto L5_##L1; } \
        childSlotIndex++; \
    L3: \
        if (childSlotIndex < 8) goto L4; \
    L5_##L1: \
        NODE->firstStepPointId = 0xff; \
        NODE->edgeIndex = IDX; \
        if (endPointIndex == OTHER) { \
            NODE->destinationReached = 1; \
            return 1; \
        } \
        WorldMap_BuildRouteTree(OTHER, endPointIndex, NODE, routeMode, areaNodeIndexOffset, passabilityDestinationPointIndex); \
    }

s32 WorldMap_BuildRouteTree(s32 currentPointIndex, s32 endPointIndex, WorldMapRouteSearchNode *parentNode, s32 routeMode, s32 areaNodeIndexOffset, s32 passabilityDestinationPointIndex) {
    s32 endpointsEnabled;
    WorldMapRouteSearchPool *searchPool = &gWorldMap->routeSearch;
    WorldMapRouteEdge *routeEdges = searchPool->edges;
    s32 edgeCount = searchPool->edgeCount;
    s32 edgeIndex = 0;
    s32 childSlotIndex;
    WorldMapRouteSearchNode *node;
    goto cond;
body:
    {
        node = parentNode;
        goto pc;
    pb:
        if (node->edgeIndex == edgeIndex) goto pd;
        node = node->parent;
    pc:
        if (node != 0) goto pb;
    pd:
        if (node != 0) goto next;
        endpointsEnabled = 0;
        if (routeMode == 0) {
            if (WorldMap_TestWorldRoutePointFlag(routeEdges[edgeIndex].endpointA) != 0) {
                if (WorldMap_TestWorldRoutePointFlag(routeEdges[edgeIndex].endpointB) != 0) endpointsEnabled = 1;
            }
        } else {
            if (WorldMap_TestAreaRouteNodeFlag(areaNodeIndexOffset + routeEdges[edgeIndex].endpointA) != 0) {
                if (WorldMap_TestAreaRouteNodeFlag(areaNodeIndexOffset + routeEdges[edgeIndex].endpointB) != 0) endpointsEnabled = 1;
            }
        }
        if (endpointsEnabled == 0) goto next;
        if (currentPointIndex == routeEdges[edgeIndex].endpointA && WorldMap_IsRouteEdgePassable(currentPointIndex, routeEdges[edgeIndex].endpointB, routeMode, passabilityDestinationPointIndex) != 0) {
            NEWNODE(node, edgeIndex, routeEdges[edgeIndex].endpointB, a1, a2, a3, a4)
        } else if (currentPointIndex == routeEdges[edgeIndex].endpointB && WorldMap_IsRouteEdgePassable(currentPointIndex, routeEdges[edgeIndex].endpointA, routeMode, passabilityDestinationPointIndex) != 0) {
            NEWNODE(node, edgeIndex, routeEdges[edgeIndex].endpointA, b1, b2, b3, b4)
        }
    }
next:
    edgeIndex++;
cond:
    if (edgeIndex < edgeCount) goto body;
    return 0;
}
