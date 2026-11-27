#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#include "types.h"
typedef struct { s16 endpointA; s16 endpointB; s16 firstPointIndex; s16 lastPointIndex; } WorldMapRouteSegmentAccess;
typedef struct { s16 x; s16 y; } WorldMapPointAccess;
typedef struct { u8 pad0; u8 first; u8 last; u8 pad3[5]; } WorldMapAreaNodeRangeAccess;
typedef struct { u8 pad[3]; u8 link; u8 pad2[20]; } WorldMapNodeLinkAccess;
typedef struct { void *p0; void *p1; void *p2; void (*fn)(s32); } WorldMapTravelContextAccess;
extern u8 *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetByteVariable(s32 x);
extern void SaveData_SetByteVariable(s32 a, s32 b);
extern void WorldMap_ProcessPendingActions(WorldMapTravelContextAccess *c, s32 a, s32 b);
extern void WorldMap_ComputeCubicSpline(s16 *a, s32 n, void *scratch, void *table);
extern float WorldMap_EvalCubicSpline(float u, s32 n, s16 *arr);
extern s32 WorldMap_GetDirectionSequence(float x, float y, float px, float py);
extern float _fsqrt(float x);
extern s32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern void WorldMap_PlaySound(s32 x);
extern void SaveData_AdvanceCalendarDay(void);
extern void WorldMap_BuildAreaJumpList(void);
extern void WorldMap_UpdateAuctionState(WorldMapTravelContextAccess *c);
extern void WorldMap_ResetMarkerToCurrentArea(void);

#define G gWorldMap
#define W(o) (*(s32 *)(G + (o)))

BOOL WorldMap_TravelWorldRoute(WorldMapTravelContextAccess *ctx) {
    s32 splineSegmentCount;
    float y;
    float x;
    s32 k;
    WorldMapPointAccess *pts;
    float px;
    float py;
    float accumulatedDistance;
    s32 previousPointIndex;
    s32 currentPointIndex;
    signed long routeStepIndex;
    u8 *routeSegmentBytes;
    float pcx;
    float pcy;
    float lastUpdateDistance;
    s32 stopRequested;
    u32 *routeData;
    s32 pointIndex;
    WorldMapRouteSegmentAccess *routeSegment;
    currentPointIndex = SaveData_GetByteVariable(0x16);
    routeData = *(u32 **)(G + 0xd8);
    stopRequested = 0;
    routeStepIndex = 0;
    routeSegmentBytes = (u8 *)(routeData + 2) + routeData[0] * 4;
    pts = (WorldMapPointAccess *)(routeSegmentBytes + routeData[1] * 8);
    currentPointIndex = gWorldMapAreaPointIndices[currentPointIndex];
    goto oc;
ob:
    {
        WorldMap_ProcessPendingActions(ctx, 10, 0);
        k = 0;
        routeSegment = (WorldMapRouteSegmentAccess *)routeSegmentBytes + G[0x7df8 + routeStepIndex];
        W(0x835c) = k;
        if (routeSegment->endpointA == currentPointIndex) {
            pointIndex = routeSegment->firstPointIndex;
            for (;;) {
                *(s16 *)(G + 0x7e38 + k * 2) = pts[pointIndex].x;
                *(s16 *)(G + 0x7e78 + k * 2) = pts[pointIndex].y;
                if (pointIndex == routeSegment->lastPointIndex) break;
                k++;
                pointIndex++;
            }
            W(0x835c) = k + 1;
            currentPointIndex = routeSegment->endpointB;
            previousPointIndex = routeSegment->endpointA;
        } else if (routeSegment->endpointB == currentPointIndex) {
            pointIndex = routeSegment->lastPointIndex;
            for (;;) {
                *(s16 *)(G + 0x7e38 + k * 2) = pts[pointIndex].x;
                *(s16 *)(G + 0x7e78 + k * 2) = pts[pointIndex].y;
                if (pointIndex == routeSegment->firstPointIndex) break;
                k++;
                pointIndex--;
            }
            W(0x835c) = k + 1;
            currentPointIndex = routeSegment->endpointA;
            previousPointIndex = routeSegment->endpointB;
        }
        WorldMap_ComputeCubicSpline((s16 *)(G + 0x7e38), W(0x835c), G + 0x7eb8, G + 0x7f3c);
        WorldMap_ComputeCubicSpline((s16 *)(G + 0x7e78), W(0x835c), G + 0x7eb8, G + 0x814c);
        accumulatedDistance = 0;
        lastUpdateDistance = accumulatedDistance;
        splineSegmentCount = W(0x835c) - 1;
        px = 4096.0f * (float)*(s16 *)(G + 0x7e38);
        pcx = px;
        py = 4096.0f * (float)*(s16 *)(G + 0x7e78);
        pcy = py;
        k = 1;
        goto mc;
mb:
        {
            float u;
            float dist;
            u = (float)k / 240.0f;
            x = 4096.0f * WorldMap_EvalCubicSpline(u, W(0x835c), (s16 *)(G + 0x7f3c));
            y = 4096.0f * WorldMap_EvalCubicSpline(u, W(0x835c), (s16 *)(G + 0x814c));
            dist = _fsqrt((x - px) * (x - px) + (y - py) * (y - py));
            accumulatedDistance = accumulatedDistance + dist;
            px = x;
            py = y;
            if (!(accumulatedDistance - lastUpdateDistance < 4096.0f)) {
                s32 pressedButtons;
                lastUpdateDistance = accumulatedDistance;
                W(0x2d8) = WorldMap_GetDirectionSequence(x, y, pcx, pcy);
                pcx = x;
                pcy = y;
                *(s32 *)(*(u8 **)(G + 0x1c0) + 4) = (s32)x;
                *(s32 *)(*(u8 **)(G + 0x1c0) + 8) = (s32)y;
                pressedButtons = Pad_GetPressed();
                if (Touch_GetFlags() & 2) pressedButtons = 2;
                if (pressedButtons & 2) {
                    WorldMap_PlaySound(4);
                    stopRequested = 1;
                }
                ctx->fn(1);
            }
        }
        k++;
mc:
        if (k < splineSegmentCount * 0xf0) goto mb;
        {
            s32 reachedAreaId = currentPointIndex + 1;
            WorldMapNodeLinkAccess *nodeLinks;
            s32 nodeIndex;
            WorldMapAreaNodeRangeAccess *areaNodeRange;
            u8 *worldMap;
            SaveData_SetByteVariable(0x16, (u8)reachedAreaId);
            worldMap = G;
            areaNodeRange = (WorldMapAreaNodeRangeAccess *)(*(u8 **)(worldMap + 0x13c)) + reachedAreaId;
            nodeIndex = areaNodeRange->first;
            for (;;) {
                nodeLinks = (WorldMapNodeLinkAccess *)(*(u8 **)(worldMap + 0x140));
                if (previousPointIndex + 1 == nodeLinks[nodeIndex].link || nodeIndex == areaNodeRange->last) break;
                nodeIndex++;
            }
            SaveData_SetByteVariable(0x15, (u8)nodeIndex);
        }
        SaveData_AdvanceCalendarDay();
        WorldMap_ProcessPendingActions(ctx, 0xb, 0);
        WorldMap_BuildAreaJumpList();
        if (stopRequested != 0) goto end;
        WorldMap_UpdateAuctionState(ctx);
        routeStepIndex++;
    }
oc:
    if (routeStepIndex < W(0x7df0)) goto ob;
end:
    WorldMap_ResetMarkerToCurrentArea();
    return stopRequested == 0;
}
