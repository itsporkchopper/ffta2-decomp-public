#include "types.h"
typedef struct { s16 endpointA; s16 endpointB; s32 pad; } WorldMapRouteEdgeAccess;
typedef struct { s32 edgeOffsetWords; s32 edgeCount; } WorldMapRouteHeaderAccess;
typedef struct { u8 pad[0x7de8]; WorldMapRouteEdgeAccess *edges; s32 edgeCount; s32 res; s32 pad2; u8 idx; } WorldMapRouteSearchAccess;
extern WorldMapRouteSearchAccess *gWorldMap;
extern u32 WorldMap_TestWorldRoutePointFlag(s32 x);
extern u32 WorldMap_TestAreaRouteNodeFlag(s32 x);
extern BOOL WorldMap_TestReciprocalAreaLink(s32 a, s32 b);
extern void WorldMap_PlaySound(s32 x);
extern void WorldMap_SearchShortestRoute(void);
extern void Thread_CallWithTemporaryStack(void *fn, void *p, s32 sz, s32 a, s32 b, s32 m, s32 off);

s32 WorldMap_FindRoute(WorldMapRouteHeaderAccess *routeHeader, s32 endpointA, s32 endpointB, s32 mode, s32 off) {
    s32 o;
    WorldMapRouteEdgeAccess *routeEdges = (WorldMapRouteEdgeAccess *)((u8 *)routeHeader + 8 + routeHeader->edgeOffsetWords * 4);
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
        o = 0;
        goto done;
    } else {
        o = off;
        goto c1;
    b1:
        if (WorldMap_TestAreaRouteNodeFlag(o + routeEdges[i].endpointA) != 0 && WorldMap_TestAreaRouteNodeFlag(o + routeEdges[i].endpointB) != 0) {
            if (endpointA == routeEdges[i].endpointA && endpointB == routeEdges[i].endpointB) goto done;
            if (endpointB == routeEdges[i].endpointA && endpointA == routeEdges[i].endpointB) goto done;
        }
        i++;
    c1:
        if (i < routeHeader->edgeCount) goto b1;
    }
done:
    if (i == routeHeader->edgeCount) {
        gWorldMap->res = 0xffff;
        gWorldMap->edges = routeEdges;
        gWorldMap->edgeCount = routeHeader->edgeCount;
        Thread_CallWithTemporaryStack(WorldMap_SearchShortestRoute, (u8 *)gWorldMap + 0xde0, 0x2000, endpointA, endpointB, mode, *(volatile s32 *)&off);
    } else {
        gWorldMap->res = 1;
        gWorldMap->idx = i;
    }
    if (gWorldMap->res != 0xffff) return 1;
    WorldMap_PlaySound(0xa);
    return 0;
}
