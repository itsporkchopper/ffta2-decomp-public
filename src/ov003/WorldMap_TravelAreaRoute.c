#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#include "pad.h"
#include "world_map_state.h"

typedef struct WorldMapRouteSegmentAccess { s16 endpointA, endpointB, firstPointIndex, lastPointIndex; } WorldMapRouteSegmentAccess;
typedef struct WorldMapPointAccess { s16 x, y; } WorldMapPointAccess;
typedef struct WorldMapNodeTravelDepthStrideView { s32 travelDrawDepth; u8 pad[0x2c]; } WorldMapNodeTravelDepthStrideView;
extern WorldMapState *gWorldMap;
extern void WorldMap_ProcessPendingActions(u32 *taskContext, u32 querySelector, u32 queryResult);
extern void WorldMap_ComputeCubicSpline(void *pointCoordinates, s32 pointCount, void *solveWorkspace, void *coefficients);
extern float WorldMap_EvalCubicSpline(float splineParameter, s32 pointCount, void *coefficients);
extern s32 WorldMap_GetDirectionSequence(float targetX, float targetY, float originX, float originY);
extern void WorldMap_ResetNodeEntryPositions(s32 selectedNodeIndex);
extern void WorldMap_PlaySound(u32 encodedSoundId);
extern void WorldMap_SetNodeSaveFlag4E0(s32 globalNodeIndex, u32 flagValue);
extern u32 WorldMap_ProcessNodeEventActions(u32 *taskContext, s32 nodeIndex, s32 allowActionSound);
extern u32 WorldMap_HideMenuButtonOnAuctionPhaseMismatch(void);
extern float _fsqrt(float value);
extern float _fdiv(float numerator, float denominator);

extern u32 Touch_GetFlags(void);
extern void SaveData_SetByteVariable(u32 variableIndex, u32 value);

u32 WorldMap_TravelAreaRoute(u32 *taskContext, s32 *routeHeader, s32 *routePayloadWords, s32 currentNodeIndex, s32 unused, u32 nodeIndexOffset)
{
    s32 routeStepIndex;
    WorldMapRouteSegmentAccess *routeSegments;
    float lastUpdateX, lastUpdateY, lastUpdateDistance;
    s32 stopRequested = 0;
    s32 j;
    WorldMapPointAccess *routePoints;
    routeSegments = (WorldMapRouteSegmentAccess *)(routePayloadWords + routeHeader[0]);
    routePoints = (WorldMapPointAccess *)(routeSegments + routeHeader[1]);
    routeStepIndex = 0;
    goto icond;
ibody:
    {
        s32 splineSegmentCount;
        s32 sourcePointIndex;
        WorldMapRouteSegmentAccess *routeSegment;
        WorldMapState *worldMap;
        float previousSampleX, previousSampleY, accumulatedDistance;
        s32 nodeEffectKind;
        s32 globalNodeIndex;
        WorldMap_ProcessPendingActions(taskContext, 7, 0);
        routeSegment = &routeSegments[gWorldMap->selectedRouteEdges[routeStepIndex]];
        j = 0;
        gWorldMap->splinePointCount = 0;
        if (routeSegment->endpointA == currentNodeIndex) {
            sourcePointIndex = routeSegment->firstPointIndex;
            for (;;) {
                gWorldMap->splinePointX[j] = routePoints[sourcePointIndex].x;
                gWorldMap->splinePointY[j] = routePoints[sourcePointIndex].y;
                if (sourcePointIndex == routeSegment->lastPointIndex) break;
                j++;
                sourcePointIndex++;
            }
            gWorldMap->splinePointCount = j + 1;
            currentNodeIndex = routeSegment->endpointB;
        } else if (routeSegment->endpointB == currentNodeIndex) {
            sourcePointIndex = routeSegment->lastPointIndex;
            for (;;) {
                gWorldMap->splinePointX[j] = routePoints[sourcePointIndex].x;
                gWorldMap->splinePointY[j] = routePoints[sourcePointIndex].y;
                if (sourcePointIndex == routeSegment->firstPointIndex) break;
                j++;
                sourcePointIndex--;
            }
            gWorldMap->splinePointCount = j + 1;
            currentNodeIndex = routeSegment->endpointA;
        }
        WorldMap_ComputeCubicSpline(gWorldMap->splinePointX, gWorldMap->splinePointCount, gWorldMap->splineSolveWorkspace, gWorldMap->xSplineCoefficients);
        WorldMap_ComputeCubicSpline(gWorldMap->splinePointY, gWorldMap->splinePointCount, gWorldMap->splineSolveWorkspace, gWorldMap->ySplineCoefficients);
        worldMap = gWorldMap;
        accumulatedDistance = 0;
        lastUpdateDistance = 0;
        splineSegmentCount = worldMap->splinePointCount - 1;
        previousSampleX = 4096.0f * (float)worldMap->splinePointX[0];
        lastUpdateX = previousSampleX;
        previousSampleY = 4096.0f * (float)worldMap->splinePointY[0];
        lastUpdateY = previousSampleY;
        { WorldMapEffectSlot *areaTravelSlot = worldMap->areaEffectSlots[0]; WorldMapNodeTravelDepthStrideView *nodeDrawDepthView = &((WorldMapNodeTravelDepthStrideView *)((s32)worldMap->nodeEntries + 0x24))[currentNodeIndex]; s32 previousDrawDepth = areaTravelSlot->depth; s32 targetNodeDrawDepth = nodeDrawDepthView->travelDrawDepth; if (previousDrawDepth < targetNodeDrawDepth) areaTravelSlot->depth = targetNodeDrawDepth; }
        j = 1;
        goto jcond;
jbody:
        {
            float splineParameter, samplePositionX, samplePositionY, sampleStepDistance;
            splineParameter = _fdiv((float)j, 240.0f);
            samplePositionX = 4096.0f * WorldMap_EvalCubicSpline(splineParameter, gWorldMap->splinePointCount, gWorldMap->xSplineCoefficients);
            samplePositionY = 4096.0f * WorldMap_EvalCubicSpline(splineParameter, gWorldMap->splinePointCount, gWorldMap->ySplineCoefficients);
            sampleStepDistance = _fsqrt((samplePositionX - previousSampleX) * (samplePositionX - previousSampleX) + (samplePositionY - previousSampleY) * (samplePositionY - previousSampleY));
            accumulatedDistance = accumulatedDistance + sampleStepDistance;
            previousSampleX = samplePositionX;
            previousSampleY = samplePositionY;
            if (!(accumulatedDistance - lastUpdateDistance < 4096.0f)) {
                WorldMapEffectSlot *areaTravelSlot;
                s32 pressedButtons;
                lastUpdateDistance = accumulatedDistance;
                gWorldMap->requestedMarkerSequence = WorldMap_GetDirectionSequence(samplePositionX, samplePositionY, lastUpdateX, lastUpdateY);
                lastUpdateX = samplePositionX;
                lastUpdateY = samplePositionY;
                areaTravelSlot = gWorldMap->areaEffectSlots[0];
                areaTravelSlot->positionX = (s32)samplePositionX;
                areaTravelSlot->positionY = (s32)samplePositionY;
                pressedButtons = Pad_GetPressed();
                if ((Touch_GetFlags() & 2) != 0) pressedButtons = 2;
                if ((pressedButtons & 2) != 0) {
                    WorldMap_PlaySound(4);
                    stopRequested = 1;
                }
                ((void (*)(u32))taskContext[3])(1);
            }
            j++;
        }
jcond:
        if (j < splineSegmentCount * 0xf0) goto jbody;
        globalNodeIndex = currentNodeIndex + nodeIndexOffset;
        gWorldMap->areaEffectSlots[0]->depth = gWorldMap->nodeEntries[currentNodeIndex].depth;
        gWorldMap->cursorNodeIndex = currentNodeIndex;
        SaveData_SetByteVariable(0x15, globalNodeIndex & 0xff);
        WorldMap_ResetNodeEntryPositions(gWorldMap->cursorNodeIndex);
        nodeEffectKind = gWorldMap->cachedNodeStates[currentNodeIndex];
        if (nodeEffectKind == 0) nodeEffectKind = gWorldMap->nodeEntries[currentNodeIndex].effectChoice;
        if (nodeEffectKind != 0xa && nodeEffectKind != 0xb) WorldMap_SetNodeSaveFlag4E0(globalNodeIndex, 1);
        if ((WorldMap_ProcessNodeEventActions(taskContext, currentNodeIndex, 0) & 1) != 0) {
            return WorldMap_HideMenuButtonOnAuctionPhaseMismatch();
        }
        if (stopRequested != 0) {
            gWorldMap->hoveredNodeIndex = gWorldMap->cursorNodeIndex;
            gWorldMap->infoNodeIndex = gWorldMap->cursorNodeIndex;
            gWorldMap->cachedInfoNodeIndex = -1;
            return 0;
        }
        routeStepIndex++;
    }
icond:
    if (routeStepIndex < gWorldMap->selectedRouteEdgeCount) goto ibody;
    return 0;
}
