#include "world_map_state.h"
typedef struct { s32 edgeOffsetWords; s32 edgeCount; } WorldMapRouteHeaderAccess;
extern WorldMapState *gWorldMap;
extern s32 WorldMap_TestWorldRoutePointFlag(s32 x);
extern u32 WorldMap_TestAreaRouteNodeFlag(s32 x);
extern BOOL WorldMap_TestReciprocalAreaLink(s32 firstAreaIndex, s32 secondAreaIndex);
extern void WorldMap_PlaySound(s32 x);
extern void WorldMap_SearchShortestRoute(void);
extern s32 Thread_CallWithTemporaryStack(void *callback, u32 *stackBase, u32 stackBytes, u32 arg0, u32 arg1, u32 arg2, u32 arg3);

s32 WorldMap_FindRoute(WorldMapRouteHeaderAccess *routeHeader, s32 endpointA, s32 endpointB, s32 mode, s32 areaNodeIndexOffset) {
    s32 nodeIndexOffset;
    WorldMapRouteEdge *routeEdges = (WorldMapRouteEdge *)((u8 *)routeHeader + 8 + routeHeader->edgeOffsetWords * 4);
    s32 i = 0;
    if (mode == 0) {
        goto c0;
    b0:
        if (WorldMap_TestWorldRoutePointFlag(routeEdges[i].endpointA) != 0 && WorldMap_TestWorldRoutePointFlag(routeEdges[i].endpointB) != 0) {
            if (endpointA == routeEdges[i].endpointA && endpointB == routeEdges[i].endpointB) {
                if (WorldMap_TestReciprocalAreaLink(endpointA, endpointB) != 0) goto done;
            }
            if (endpointB == routeEdges[i].endpointA && endpointA == routeEdges[i].endpointB) {
                if (WorldMap_TestReciprocalAreaLink(endpointA, endpointB) != 0) goto done;
            }
        }
        i++;
    c0:
        if (i < routeHeader->edgeCount) goto b0;
        nodeIndexOffset = 0;
        goto done;
    } else {
        nodeIndexOffset = areaNodeIndexOffset;
        goto c1;
    b1:
        if (WorldMap_TestAreaRouteNodeFlag(nodeIndexOffset + routeEdges[i].endpointA) != 0 && WorldMap_TestAreaRouteNodeFlag(nodeIndexOffset + routeEdges[i].endpointB) != 0) {
            if (endpointA == routeEdges[i].endpointA && endpointB == routeEdges[i].endpointB) goto done;
            if (endpointB == routeEdges[i].endpointA && endpointA == routeEdges[i].endpointB) goto done;
        }
        i++;
    c1:
        if (i < routeHeader->edgeCount) goto b1;
    }
done:
    if (i == routeHeader->edgeCount) {
        gWorldMap->selectedRouteEdgeCount = 0xffff;
        gWorldMap->routeSearch.edges = routeEdges;
        gWorldMap->routeSearch.edgeCount = routeHeader->edgeCount;
        Thread_CallWithTemporaryStack(WorldMap_SearchShortestRoute, gWorldMap->routeSearchStack, 0x2000, endpointA, endpointB, mode, *(volatile s32 *)&areaNodeIndexOffset);
    } else {
        gWorldMap->selectedRouteEdgeCount = 1;
        gWorldMap->selectedRouteEdges[0] = i;
    }
    if (gWorldMap->selectedRouteEdgeCount != 0xffff) return 1;
    WorldMap_PlaySound(0xa);
    return 0;
}
