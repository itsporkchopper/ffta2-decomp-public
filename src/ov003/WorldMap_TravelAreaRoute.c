#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct WorldMapRouteSegmentAccess { s16 endpointA, endpointB, firstPointIndex, lastPointIndex; } WorldMapRouteSegmentAccess;
typedef struct WorldMapPointAccess { s16 x, y; } WorldMapPointAccess;
typedef struct WorldMapAreaNodeTravelAccess { u8 pad[0x14]; s32 kind; u8 pad2[0x24 - 0x18]; s32 travelDrawDepth; u8 pad3[0x30 - 0x28]; } WorldMapAreaNodeTravelAccess;
typedef struct WorldMapNodeTravelDepthStrideView { s32 travelDrawDepth; u8 pad[0x2c]; } WorldMapNodeTravelDepthStrideView;
typedef struct WorldMapAreaTravelSlotAccess { u32 w0; s32 x; s32 y; u8 pad[0x48 - 0xc]; s32 drawDepth; } WorldMapAreaTravelSlotAccess;
typedef struct WorldMapAreaTravelAccess {
    u8 p0[0x106]; s16 cursorNodeIndex; s16 infoNodeIndex; s16 cachedInfoNodeIndex; s16 s10c;
    u8 p1[0x1c4 - 0x10e]; WorldMapAreaTravelSlotAccess *areaTravelSlot;
    u8 p2[0x244 - 0x1c8]; s8 b244[0x2d8 - 0x244]; s32 requestedMarkerSequence;
    u8 p3[0x7df0 - 0x2dc]; s32 selectedRouteEdgeCount; u8 p4[4]; u8 selectedAndSearchRouteEdgeIndices[0x7e38 - 0x7df8];
    s16 splinePointXCoordinates[32]; s16 splinePointYCoordinates[32]; u8 splineSolveWorkspace[0x7f3c - 0x7eb8]; u8 xSplineCoefficients[0x814c - 0x7f3c];
    u8 ySplineCoefficients[0x835c - 0x814c]; s32 splinePointCount; WorldMapAreaNodeTravelAccess *nodeEntries;
} WorldMapAreaTravelAccess;
extern WorldMapAreaTravelAccess *gWorldMap;
extern void WorldMap_ProcessPendingActions(u32 *taskContext, u32 querySelector, u32 queryResult);
extern void WorldMap_ComputeCubicSpline(void *pointCoordinates, s32 pointCount, void *solveWorkspace, void *coefficients);
extern float WorldMap_EvalCubicSpline(float splineParameter, s32 pointCount, void *coefficients);
extern s32 WorldMap_GetDirectionSequence(float targetX, float targetY, float originX, float originY);
extern void WorldMap_ResetNodeEntryPositions(s32 selectedNodeIndex);
extern void WorldMap_PlaySound(u32 encodedSoundId);
extern void WorldMap_SetNodeSaveFlag4E0(u32 globalNodeIndex, u32 b);
extern u32 WorldMap_ProcessNodeEventActions(u32 *taskContext, s32 nodeIndex, s32 allowActionSound);
extern u32 WorldMap_HideMenuButtonOnAuctionPhaseMismatch(void);
extern float _fsqrt(float value);
extern float _fdiv(float numerator, float denominator);
extern s32 Pad_GetPressed(void);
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
        WorldMapAreaTravelAccess *worldMap;
        float previousSampleX, previousSampleY, accumulatedDistance;
        s32 nodeEffectKind;
        s32 globalNodeIndex;
        WorldMap_ProcessPendingActions(taskContext, 7, 0);
        routeSegment = &routeSegments[gWorldMap->selectedAndSearchRouteEdgeIndices[routeStepIndex]];
        j = 0;
        gWorldMap->splinePointCount = 0;
        if (routeSegment->endpointA == currentNodeIndex) {
            sourcePointIndex = routeSegment->firstPointIndex;
            for (;;) {
                gWorldMap->splinePointXCoordinates[j] = routePoints[sourcePointIndex].x;
                gWorldMap->splinePointYCoordinates[j] = routePoints[sourcePointIndex].y;
                if (sourcePointIndex == routeSegment->lastPointIndex) break;
                j++;
                sourcePointIndex++;
            }
            gWorldMap->splinePointCount = j + 1;
            currentNodeIndex = routeSegment->endpointB;
        } else if (routeSegment->endpointB == currentNodeIndex) {
            sourcePointIndex = routeSegment->lastPointIndex;
            for (;;) {
                gWorldMap->splinePointXCoordinates[j] = routePoints[sourcePointIndex].x;
                gWorldMap->splinePointYCoordinates[j] = routePoints[sourcePointIndex].y;
                if (sourcePointIndex == routeSegment->firstPointIndex) break;
                j++;
                sourcePointIndex--;
            }
            gWorldMap->splinePointCount = j + 1;
            currentNodeIndex = routeSegment->endpointA;
        }
        WorldMap_ComputeCubicSpline(gWorldMap->splinePointXCoordinates, gWorldMap->splinePointCount, gWorldMap->splineSolveWorkspace, gWorldMap->xSplineCoefficients);
        WorldMap_ComputeCubicSpline(gWorldMap->splinePointYCoordinates, gWorldMap->splinePointCount, gWorldMap->splineSolveWorkspace, gWorldMap->ySplineCoefficients);
        worldMap = gWorldMap;
        accumulatedDistance = 0;
        lastUpdateDistance = 0;
        splineSegmentCount = worldMap->splinePointCount - 1;
        previousSampleX = 4096.0f * (float)worldMap->splinePointXCoordinates[0];
        lastUpdateX = previousSampleX;
        previousSampleY = 4096.0f * (float)worldMap->splinePointYCoordinates[0];
        lastUpdateY = previousSampleY;
        { WorldMapAreaTravelSlotAccess *areaTravelSlot = worldMap->areaTravelSlot; WorldMapNodeTravelDepthStrideView *nodeDrawDepthView = &((WorldMapNodeTravelDepthStrideView *)((s32)worldMap->nodeEntries + 0x24))[currentNodeIndex]; s32 previousDrawDepth = areaTravelSlot->drawDepth; s32 targetNodeDrawDepth = nodeDrawDepthView->travelDrawDepth; if (previousDrawDepth < targetNodeDrawDepth) areaTravelSlot->drawDepth = targetNodeDrawDepth; }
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
                WorldMapAreaTravelSlotAccess *areaTravelSlot;
                s32 pressedButtons;
                lastUpdateDistance = accumulatedDistance;
                gWorldMap->requestedMarkerSequence = WorldMap_GetDirectionSequence(samplePositionX, samplePositionY, lastUpdateX, lastUpdateY);
                lastUpdateX = samplePositionX;
                lastUpdateY = samplePositionY;
                areaTravelSlot = gWorldMap->areaTravelSlot;
                areaTravelSlot->x = (s32)samplePositionX;
                areaTravelSlot->y = (s32)samplePositionY;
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
        gWorldMap->areaTravelSlot->drawDepth = gWorldMap->nodeEntries[currentNodeIndex].travelDrawDepth;
        gWorldMap->cursorNodeIndex = currentNodeIndex;
        SaveData_SetByteVariable(0x15, globalNodeIndex & 0xff);
        WorldMap_ResetNodeEntryPositions(gWorldMap->cursorNodeIndex);
        nodeEffectKind = gWorldMap->b244[currentNodeIndex];
        if (nodeEffectKind == 0) nodeEffectKind = gWorldMap->nodeEntries[currentNodeIndex].kind;
        if (nodeEffectKind != 0xa && nodeEffectKind != 0xb) WorldMap_SetNodeSaveFlag4E0(globalNodeIndex, 1);
        if ((WorldMap_ProcessNodeEventActions(taskContext, currentNodeIndex, 0) & 1) != 0) {
            return WorldMap_HideMenuButtonOnAuctionPhaseMismatch();
        }
        if (stopRequested != 0) {
            gWorldMap->s10c = gWorldMap->cursorNodeIndex;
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
