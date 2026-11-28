#pragma opt_rotateloops off
#pragma opt_lifetimes off
#include "types.h"
typedef enum { K_MIN=(-2147483647-1), K_MAX=2147483647 } K;
typedef struct WorldMapRouteSearchNode { s16 edgeIndex; u8 firstStepPointId; u8 destinationReached; struct WorldMapRouteSearchNode *children[8]; struct WorldMapRouteSearchNode *parent; } WorldMapRouteSearchNode;
typedef struct { s16 endpointA; s16 endpointB; s32 pad; } WorldMapSearchEdgeView;
typedef struct { WorldMapRouteSearchNode nodes[0x200]; WorldMapRouteSearchNode *root; s32 allocatedNodeCount; WorldMapSearchEdgeView *edges; s32 edgeCount; } WorldMapRouteSearchPoolView;
extern u8 *gWorldMap;
extern u32 WorldMap_TestWorldRoutePointFlag(s32 worldRoutePointIndex);
extern u32 WorldMap_TestAreaRouteNodeFlag(s32 areaRouteNodeIndex);
extern u32 WorldMap_IsRouteEdgePassable(s32 fromPointIndex, s32 toPointIndex, s32 routeMode, s32 destinationPointIndex);
extern s32 WorldMap_BuildRouteTree(s32 currentPointIndex, s32 endPointIndex, WorldMapRouteSearchNode *parentNode, s32 routeMode, s32 areaNodeIndexOffset, s32 passabilityDestinationPointIndex);
extern void WorldMap_SelectShortestRoute(WorldMapRouteSearchNode *searchNode, s32 arg);

void WorldMap_SearchShortestRoute(s32 startPointIndex, s32 destinationPointIndex, s32 routeMode, s32 areaNodeIndexOffset) {
    WorldMapRouteSearchPoolView *searchPool;
    WorldMapSearchEdgeView *routeEdges;
    K childSlotIndex;
    s32 endpointsEnabled;
    signed long edgeIndex;
    s32 edgeCount;
    WorldMapRouteSearchNode *newSearchNode;
    searchPool = (WorldMapRouteSearchPoolView *)(gWorldMap + 0x2de0);
    routeEdges = searchPool->edges;
    edgeCount = searchPool->edgeCount;
    searchPool->root = &searchPool->nodes[0];
    searchPool->nodes[0].parent = 0;
    searchPool->nodes[0].destinationReached = 0;
    searchPool->nodes[0].firstStepPointId = 0xff;
    searchPool->nodes[0].edgeIndex = -1;
    childSlotIndex = 0;
    goto rc;
rb:
    searchPool->nodes[0].children[childSlotIndex] = 0;
    childSlotIndex++;
rc:
    if (childSlotIndex < 8) goto rb;
    searchPool->allocatedNodeCount = 1;
    edgeIndex = 0;
    goto mc;
mb:
    endpointsEnabled = 0;
    if (routeMode == 0) {
        if (WorldMap_TestWorldRoutePointFlag(routeEdges[edgeIndex].endpointA) != 0) {
            if (WorldMap_TestWorldRoutePointFlag(routeEdges[edgeIndex].endpointB) != 0) endpointsEnabled = 1;
        }
    } else {
        if (WorldMap_TestAreaRouteNodeFlag((s32)((u32)areaNodeIndexOffset + (u32)routeEdges[edgeIndex].endpointA)) != 0) {
            if (WorldMap_TestAreaRouteNodeFlag((s32)((u32)areaNodeIndexOffset + (u32)routeEdges[edgeIndex].endpointB)) != 0) endpointsEnabled = 1;
        }
    }
    if (endpointsEnabled == 0) goto next;
    if (WorldMap_IsRouteEdgePassable(routeEdges[edgeIndex].endpointA, routeEdges[edgeIndex].endpointB, routeMode, -1) == 0) goto next;
    if (startPointIndex == routeEdges[edgeIndex].endpointA) {
        {
            newSearchNode = &searchPool->nodes[searchPool->allocatedNodeCount];
            childSlotIndex = 0;
            goto node_a_cond;
        a2:
            newSearchNode->children[childSlotIndex] = 0;
            childSlotIndex++;
        node_a_cond:
            if (childSlotIndex < 8) goto a2;
            newSearchNode->parent = 0;
            newSearchNode->destinationReached = 0;
            searchPool->allocatedNodeCount = (s32)((u32)searchPool->allocatedNodeCount + 1u);
            newSearchNode->firstStepPointId = routeEdges[edgeIndex].endpointB;
            newSearchNode->edgeIndex = edgeIndex;
            childSlotIndex = 0;
            goto a3;
        a4:
            if (searchPool->nodes[0].children[childSlotIndex] == 0) { searchPool->nodes[0].children[childSlotIndex] = newSearchNode; goto next; }
            childSlotIndex++;
        a3:
            if (!(childSlotIndex < 8)) goto next; goto a4;
        }
    } else if (startPointIndex == routeEdges[edgeIndex].endpointB) {
        {
            newSearchNode = &searchPool->nodes[searchPool->allocatedNodeCount];
            childSlotIndex = 0;
            goto b1;
        b2:
            newSearchNode->children[childSlotIndex] = 0;
            childSlotIndex++;
        b1:
            if (childSlotIndex < 8) goto b2;
            newSearchNode->parent = 0;
            newSearchNode->destinationReached = 0;
            searchPool->allocatedNodeCount = (s32)((u32)searchPool->allocatedNodeCount + 1u);
            newSearchNode->firstStepPointId = routeEdges[edgeIndex].endpointA;
            newSearchNode->edgeIndex = edgeIndex;
            childSlotIndex = 0;
            goto b3;
        b4:
            if (searchPool->nodes[0].children[childSlotIndex] == 0) { searchPool->nodes[0].children[childSlotIndex] = newSearchNode; goto next; }
            childSlotIndex++;
        b3:
            if (childSlotIndex < 8) goto b4;
        }
    }
next:
    edgeIndex++;
mc:
    if (edgeIndex < edgeCount) goto mb;
    childSlotIndex = 0;
    goto empty_cond;
empty_body:
    childSlotIndex++;
empty_cond:
    if (childSlotIndex < 8) goto empty_body;
    childSlotIndex = 0;
    goto f1;
f0:
    if (searchPool->nodes[0].children[childSlotIndex] != 0) {
        WorldMap_BuildRouteTree(searchPool->nodes[0].children[childSlotIndex]->firstStepPointId, destinationPointIndex, searchPool->nodes[0].children[childSlotIndex], routeMode, areaNodeIndexOffset, destinationPointIndex);
    }
    childSlotIndex++;
f1:
    if (childSlotIndex < 8) goto f0;
    childSlotIndex = 0;
    goto g1;
g0:
    if (searchPool->nodes[0].children[childSlotIndex] != 0) {
        *(volatile s32 *)(gWorldMap + 0x7df4) = 1;
        gWorldMap[0x7e18] = searchPool->nodes[0].children[childSlotIndex]->edgeIndex;
        WorldMap_SelectShortestRoute(searchPool->nodes[0].children[childSlotIndex], destinationPointIndex);
    }
    childSlotIndex++;
g1:
    if (childSlotIndex < 8) goto g0;
}
