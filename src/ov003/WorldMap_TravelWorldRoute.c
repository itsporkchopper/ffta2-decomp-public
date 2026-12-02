#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#include "pad.h"
#include "world_map_state.h"
typedef struct { s16 endpointA; s16 endpointB; s16 firstPointIndex; s16 lastPointIndex; } WorldMapRouteSegmentAccess;
typedef struct { s16 x; s16 y; } WorldMapPointAccess;
typedef struct { void *p0; void *p1; void *p2; void (*yieldFrames)(s32); } WorldMapTravelContextAccess;
extern WorldMapState *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetByteVariable(s32 variableIndex);
extern void SaveData_SetByteVariable(s32 variableIndex, s32 value);
extern void WorldMap_ProcessPendingActions(WorldMapTravelContextAccess *context, s32 querySelector, s32 queryResult);
extern void WorldMap_ComputeCubicSpline(s16 *pointCoordinates, s32 pointCount, void *scratch, void *table);
extern float WorldMap_EvalCubicSpline(float splineParameter, s32 pointCount, s16 *coefficients);
extern s32 WorldMap_GetDirectionSequence(float x, float y, float originX, float originY);
extern float _fsqrt(float x);

extern u32 Touch_GetFlags(void);
extern void WorldMap_PlaySound(s32 soundId);
extern void SaveData_AdvanceCalendarDay(void);
extern void WorldMap_BuildAreaJumpList(void);
extern void WorldMap_UpdateAuctionState(WorldMapTravelContextAccess *taskContext);
extern void WorldMap_ResetMarkerToCurrentArea(void);

#define G gWorldMap

BOOL WorldMap_TravelWorldRoute(WorldMapTravelContextAccess *taskContext) {
    s32 splineSegmentCount;
    float y;
    float x;
    s32 k;
    WorldMapPointAccess *routePoints;
    float previousX;
    float previousY;
    float accumulatedDistance;
    s32 previousPointIndex;
    s32 currentPointIndex;
    signed long routeStepIndex;
    u8 *routeSegmentBytes;
    float directionOriginX;
    float directionOriginY;
    float lastUpdateDistance;
    s32 stopRequested;
    u32 *routeData;
    s32 pointIndex;
    WorldMapRouteSegmentAccess *routeSegment;
    currentPointIndex = SaveData_GetByteVariable(0x16);
    routeData = ((u32 *)G->worldPointData);
    stopRequested = 0;
    routeStepIndex = 0;
    routeSegmentBytes = (u8 *)(routeData + 2) + routeData[0] * 4;
    routePoints = (WorldMapPointAccess *)(routeSegmentBytes + routeData[1] * 8);
    currentPointIndex = gWorldMapAreaPointIndices[currentPointIndex];
    goto oc;
ob:
    {
        WorldMap_ProcessPendingActions(taskContext, 10, 0);
        k = 0;
        routeSegment = (WorldMapRouteSegmentAccess *)routeSegmentBytes + G->selectedRouteEdges[routeStepIndex];
        G->splinePointCount = k;
        if (routeSegment->endpointA == currentPointIndex) {
            pointIndex = routeSegment->firstPointIndex;
            for (;;) {
                G->splinePointX[k] = routePoints[pointIndex].x;
                G->splinePointY[k] = routePoints[pointIndex].y;
                if (pointIndex == routeSegment->lastPointIndex) break;
                k++;
                pointIndex++;
            }
            G->splinePointCount = k + 1;
            currentPointIndex = routeSegment->endpointB;
            previousPointIndex = routeSegment->endpointA;
        } else if (routeSegment->endpointB == currentPointIndex) {
            pointIndex = routeSegment->lastPointIndex;
            for (;;) {
                G->splinePointX[k] = routePoints[pointIndex].x;
                G->splinePointY[k] = routePoints[pointIndex].y;
                if (pointIndex == routeSegment->firstPointIndex) break;
                k++;
                pointIndex--;
            }
            G->splinePointCount = k + 1;
            currentPointIndex = routeSegment->endpointA;
            previousPointIndex = routeSegment->endpointB;
        }
        WorldMap_ComputeCubicSpline(G->splinePointX, G->splinePointCount, G->splineSolveWorkspace, G->xSplineCoefficients);
        WorldMap_ComputeCubicSpline(G->splinePointY, G->splinePointCount, G->splineSolveWorkspace, G->ySplineCoefficients);
        accumulatedDistance = 0;
        lastUpdateDistance = accumulatedDistance;
        splineSegmentCount = G->splinePointCount - 1;
        previousX = 4096.0f * (float)G->splinePointX[0];
        directionOriginX = previousX;
        previousY = 4096.0f * (float)G->splinePointY[0];
        directionOriginY = previousY;
        k = 1;
        goto mc;
mb:
        {
            float u;
            float dist;
            u = (float)k / 240.0f;
            x = 4096.0f * WorldMap_EvalCubicSpline(u, G->splinePointCount, (s16 *)(G->xSplineCoefficients));
            y = 4096.0f * WorldMap_EvalCubicSpline(u, G->splinePointCount, (s16 *)(G->ySplineCoefficients));
            dist = _fsqrt((x - previousX) * (x - previousX) + (y - previousY) * (y - previousY));
            accumulatedDistance = accumulatedDistance + dist;
            previousX = x;
            previousY = y;
            if (!(accumulatedDistance - lastUpdateDistance < 4096.0f)) {
                s32 pressedButtons;
                lastUpdateDistance = accumulatedDistance;
                G->requestedMarkerSequence = WorldMap_GetDirectionSequence(x, y, directionOriginX, directionOriginY);
                directionOriginX = x;
                directionOriginY = y;
                G->markerEffectSlot->positionX = (s32)x;
                G->markerEffectSlot->positionY = (s32)y;
                pressedButtons = Pad_GetPressed();
                if (Touch_GetFlags() & 2) pressedButtons = 2;
                if (pressedButtons & 2) {
                    WorldMap_PlaySound(4);
                    stopRequested = 1;
                }
                taskContext->yieldFrames(1);
            }
        }
        k++;
mc:
        if (k < splineSegmentCount * 0xf0) goto mb;
        {
            s32 reachedAreaId = currentPointIndex + 1;
            WorldMapNodeDefinition *nodeLinks;
            s32 nodeIndex;
            WorldMapAreaNodeRange *areaNodeRange;
            WorldMapState *worldMap;
            SaveData_SetByteVariable(0x16, (u8)reachedAreaId);
            worldMap = G;
            areaNodeRange = worldMap->areaNodeRanges + reachedAreaId;
            nodeIndex = areaNodeRange->firstNodeId;
            for (;;) {
                nodeLinks = worldMap->nodeDefinitions;
                if (previousPointIndex + 1 == nodeLinks[nodeIndex].linkedAreaId || nodeIndex == areaNodeRange->lastNodeId) break;
                nodeIndex++;
            }
            SaveData_SetByteVariable(0x15, (u8)nodeIndex);
        }
        SaveData_AdvanceCalendarDay();
        WorldMap_ProcessPendingActions(taskContext, 0xb, 0);
        WorldMap_BuildAreaJumpList();
        if (stopRequested != 0) goto end;
        WorldMap_UpdateAuctionState(taskContext);
        routeStepIndex++;
    }
oc:
    if (routeStepIndex < G->selectedRouteEdgeCount) goto ob;
end:
    WorldMap_ResetMarkerToCurrentArea();
    return stopRequested == 0;
}
