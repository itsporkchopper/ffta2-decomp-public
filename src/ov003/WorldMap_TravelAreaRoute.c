#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct WorldMapRouteSegmentAccess { s16 endpointA, endpointB, firstPointIndex, lastPointIndex; } WorldMapRouteSegmentAccess;
typedef struct WorldMapPointAccess { s16 x, y; } WorldMapPointAccess;
typedef struct WorldMapAreaNodeTravelAccess { u8 pad[0x14]; s32 kind; u8 pad2[0x24 - 0x18]; s32 w24; u8 pad3[0x30 - 0x28]; } WorldMapAreaNodeTravelAccess;
typedef struct WorldMapNodeWordAccess { s32 w; u8 pad[0x2c]; } WorldMapNodeWordAccess;
typedef struct WorldMapAreaTravelSlotAccess { u32 w0; s32 x; s32 y; u8 pad[0x48 - 0xc]; s32 w48; } WorldMapAreaTravelSlotAccess;
typedef struct WorldMapAreaTravelAccess {
    u8 p0[0x106]; s16 s106; s16 s108; s16 s10a; s16 s10c;
    u8 p1[0x1c4 - 0x10e]; WorldMapAreaTravelSlotAccess *areaTravelSlot;
    u8 p2[0x244 - 0x1c8]; s8 b244[0x2d8 - 0x244]; s32 w2d8;
    u8 p3[0x7df0 - 0x2dc]; s32 cnt; u8 p4[4]; u8 seq[0x7e38 - 0x7df8];
    s16 sx[32]; s16 sy[32]; u8 tmp[0x7f3c - 0x7eb8]; u8 tabA[0x814c - 0x7f3c];
    u8 tabB[0x835c - 0x814c]; s32 n; WorldMapAreaNodeTravelAccess *nodeEntries;
} WorldMapAreaTravelAccess;
extern WorldMapAreaTravelAccess *gWorldMap;
extern void WorldMap_ProcessPendingActions(u32 *a, u32 b, u32 c);
extern void WorldMap_ComputeCubicSpline(void *a, s32 b, void *c, void *d);
extern float WorldMap_EvalCubicSpline(float a, s32 b, void *c);
extern s32 WorldMap_GetDirectionSequence(float a, float b, float c, float d);
extern void WorldMap_ResetNodeEntryPositions(s32 a);
extern void WorldMap_PlaySound(u32 a);
extern void func_ov003_021337f4(u32 a, u32 b);
extern u32 WorldMap_ProcessNodeEventActions(u32 *a, s32 b, s32 c);
extern u32 WorldMap_HideMenuButtonOnAuctionPhaseMismatch(void);
extern float _fsqrt(float a);
extern float _fdiv(float a, float b);
extern s32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern void SaveData_SetByteVariable(u32 a, u32 b);

u32 WorldMap_TravelAreaRoute(u32 *context, s32 *hdr, s32 *base, s32 currentNodeIndex, s32 unused, u32 nodeIndexOffset)
{
    s32 i;
    WorldMapRouteSegmentAccess *routeSegments;
    float lx, ly, lastUpdateDistance;
    s32 stopRequested = 0;
    s32 j;
    WorldMapPointAccess *pts;
    routeSegments = (WorldMapRouteSegmentAccess *)(base + hdr[0]);
    pts = (WorldMapPointAccess *)(routeSegments + hdr[1]);
    i = 0;
    goto icond;
ibody:
    {
        s32 splineSegmentCount;
        s32 k;
        WorldMapRouteSegmentAccess *routeSegment;
        WorldMapAreaTravelAccess *worldMap;
        float px, py, accumulatedDistance;
        s32 nodeEffectKind;
        s32 globalNodeIndex;
        WorldMap_ProcessPendingActions(context, 7, 0);
        routeSegment = &routeSegments[gWorldMap->seq[i]];
        j = 0;
        gWorldMap->n = 0;
        if (routeSegment->endpointA == currentNodeIndex) {
            k = routeSegment->firstPointIndex;
            for (;;) {
                gWorldMap->sx[j] = pts[k].x;
                gWorldMap->sy[j] = pts[k].y;
                if (k == routeSegment->lastPointIndex) break;
                j++;
                k++;
            }
            gWorldMap->n = j + 1;
            currentNodeIndex = routeSegment->endpointB;
        } else if (routeSegment->endpointB == currentNodeIndex) {
            k = routeSegment->lastPointIndex;
            for (;;) {
                gWorldMap->sx[j] = pts[k].x;
                gWorldMap->sy[j] = pts[k].y;
                if (k == routeSegment->firstPointIndex) break;
                j++;
                k--;
            }
            gWorldMap->n = j + 1;
            currentNodeIndex = routeSegment->endpointA;
        }
        WorldMap_ComputeCubicSpline(gWorldMap->sx, gWorldMap->n, gWorldMap->tmp, gWorldMap->tabA);
        WorldMap_ComputeCubicSpline(gWorldMap->sy, gWorldMap->n, gWorldMap->tmp, gWorldMap->tabB);
        worldMap = gWorldMap;
        accumulatedDistance = 0;
        lastUpdateDistance = 0;
        splineSegmentCount = worldMap->n - 1;
        px = 4096.0f * (float)worldMap->sx[0];
        lx = px;
        py = 4096.0f * (float)worldMap->sy[0];
        ly = py;
        { WorldMapAreaTravelSlotAccess *areaTravelSlot = worldMap->areaTravelSlot; WorldMapNodeWordAccess *nodeWord = &((WorldMapNodeWordAccess *)((s32)worldMap->nodeEntries + 0x24))[currentNodeIndex]; s32 previousSlotValue = areaTravelSlot->w48; s32 nodeValue = nodeWord->w; if (previousSlotValue < nodeValue) areaTravelSlot->w48 = nodeValue; }
        j = 1;
        goto jcond;
jbody:
        {
            float t, fx, fy, d;
            t = _fdiv((float)j, 240.0f);
            fx = 4096.0f * WorldMap_EvalCubicSpline(t, gWorldMap->n, gWorldMap->tabA);
            fy = 4096.0f * WorldMap_EvalCubicSpline(t, gWorldMap->n, gWorldMap->tabB);
            d = _fsqrt((fx - px) * (fx - px) + (fy - py) * (fy - py));
            accumulatedDistance = accumulatedDistance + d;
            px = fx;
            py = fy;
            if (!(accumulatedDistance - lastUpdateDistance < 4096.0f)) {
                WorldMapAreaTravelSlotAccess *areaTravelSlot;
                s32 pressedButtons;
                lastUpdateDistance = accumulatedDistance;
                gWorldMap->w2d8 = WorldMap_GetDirectionSequence(fx, fy, lx, ly);
                lx = fx;
                ly = fy;
                areaTravelSlot = gWorldMap->areaTravelSlot;
                areaTravelSlot->x = (s32)fx;
                areaTravelSlot->y = (s32)fy;
                pressedButtons = Pad_GetPressed();
                if ((Touch_GetFlags() & 2) != 0) pressedButtons = 2;
                if ((pressedButtons & 2) != 0) {
                    WorldMap_PlaySound(4);
                    stopRequested = 1;
                }
                ((void (*)(u32))context[3])(1);
            }
            j++;
        }
jcond:
        if (j < splineSegmentCount * 0xf0) goto jbody;
        globalNodeIndex = currentNodeIndex + nodeIndexOffset;
        gWorldMap->areaTravelSlot->w48 = gWorldMap->nodeEntries[currentNodeIndex].w24;
        gWorldMap->s106 = currentNodeIndex;
        SaveData_SetByteVariable(0x15, globalNodeIndex & 0xff);
        WorldMap_ResetNodeEntryPositions(gWorldMap->s106);
        nodeEffectKind = gWorldMap->b244[currentNodeIndex];
        if (nodeEffectKind == 0) nodeEffectKind = gWorldMap->nodeEntries[currentNodeIndex].kind;
        if (nodeEffectKind != 0xa && nodeEffectKind != 0xb) func_ov003_021337f4(globalNodeIndex, 1);
        if ((WorldMap_ProcessNodeEventActions(context, currentNodeIndex, 0) & 1) != 0) {
            return WorldMap_HideMenuButtonOnAuctionPhaseMismatch();
        }
        if (stopRequested != 0) {
            gWorldMap->s10c = gWorldMap->s106;
            gWorldMap->s108 = gWorldMap->s106;
            gWorldMap->s10a = -1;
            return 0;
        }
        i++;
    }
icond:
    if (i < gWorldMap->cnt) goto ibody;
    return 0;
}
