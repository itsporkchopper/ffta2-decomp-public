#include "battle_arrow_curve.h"
#include "map_projection.h"

typedef struct { s32 x, y, z; } V;

extern s32 BattleVisual_TracePolylineCollisions(s32 a, s32 b, V *arr, s32 n, V *e, s32 *f, s32 *g, s32 h);
extern s32 VEC_Distance(V *firstVector, V *secondVector);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern void VEC_Subtract(V *firstVector, V *secondVector, V *differenceOut);
extern void VEC_MultAdd(s32 k, V *scaledVector, V *baseVector, V *resultOut);

#pragma opt_strength_reduction off
/* Retain the separate indexed component loads in the two-point path. */
#pragma opt_loop_invariants off
void BattleVisual_BuildArrowCurveBetweenTiles(s32 a, s32 b, u32 startTileX, u32 startTileY, u8 endTileX, u8 endTileY, BattleArrowCurve *curve, s32 h)
{
    s32 traceResult, i;
    V collisionPoint;
    V endpoints[2];
    V delta;
    V controlPoints[3];
    s16 startWorldPosition[3];
    s16 endWorldPosition[3];
    s32 traceOutputs[2];

    Map_GetTileSurfaceWorldPosition(&startWorldPosition[0], &startWorldPosition[1], &startWorldPosition[2], startTileX, startTileY);
    Map_GetTileSurfaceWorldPosition(&endWorldPosition[0], &endWorldPosition[1], &endWorldPosition[2], endTileX, endTileY);
    endpoints[0].x = startWorldPosition[0] << 12;
    endpoints[0].y = (startWorldPosition[1] + 0x18) << 12;
    endpoints[0].z = startWorldPosition[2] << 12;
    endpoints[1].x = endWorldPosition[0] << 12;
    endpoints[1].y = (endWorldPosition[1] + 0x18) << 12;
    endpoints[1].z = endWorldPosition[2] << 12;
    traceResult = BattleVisual_TracePolylineCollisions(a, b, endpoints, 2, &collisionPoint, &traceOutputs[0], &traceOutputs[1], 0);
    if (b == traceOutputs[0]) {
        s32 distanceRatio, inverseDistanceRatio;
        distanceRatio = FX_Div(VEC_Distance(&endpoints[1], &endpoints[0]), 0x8000);
        inverseDistanceRatio = FX_Div(0x1000, distanceRatio);
        curve->parameterLimit = (float)traceResult / 4096.0f;
        curve->parameterStep = (float)inverseDistanceRatio / 4096.0f;
        curve->parameterLimit = curve->parameterLimit + curve->parameterStep;
        curve->parameterLimit = curve->parameterLimit + curve->parameterStep;
        curve->pointCount = 2;
        if (curve->parameterLimit >= 1.0f) curve->parameterLimit = 1.0f;
        i = 0;
        goto cond;
body:
        curve->points[i].x = (float)endpoints[i].x / 4096.0f / 100.0f;
        curve->points[i].y = (float)endpoints[i].y / 4096.0f / 100.0f;
        curve->points[i].z = (float)endpoints[i].z / 4096.0f / 100.0f;
        i++;
cond:
        if (i < 2) goto body;
        return;
    }
    VEC_Subtract(&endpoints[1], &endpoints[0], &delta);
    VEC_MultAdd(0x99a, &delta, &endpoints[0], &controlPoints[2]);
    VEC_MultAdd(0x4cd, &delta, &endpoints[0], &controlPoints[1]);
    VEC_MultAdd(0x19a, &delta, &endpoints[0], &controlPoints[0]);
    controlPoints[2].y += 0x30000;
    controlPoints[0].y += 0x50000;
    controlPoints[1].y += 0x80000;
    curve->points[0].x = (float)endpoints[0].x / 4096.0f / 100.0f;
    curve->points[0].y = (float)endpoints[0].y / 4096.0f / 100.0f;
    curve->points[0].z = (float)endpoints[0].z / 4096.0f / 100.0f;
    curve->points[1].x = (float)controlPoints[2].x / 4096.0f / 100.0f;
    curve->points[1].y = (float)controlPoints[2].y / 4096.0f / 100.0f;
    curve->points[1].z = (float)controlPoints[2].z / 4096.0f / 100.0f;
    curve->points[2].x = (float)controlPoints[1].x / 4096.0f / 100.0f;
    curve->points[2].y = (float)controlPoints[1].y / 4096.0f / 100.0f;
    curve->points[2].z = (float)controlPoints[1].z / 4096.0f / 100.0f;
    curve->points[3].x = (float)controlPoints[0].x / 4096.0f / 100.0f;
    curve->points[3].y = (float)controlPoints[0].y / 4096.0f / 100.0f;
    curve->points[3].z = (float)controlPoints[0].z / 4096.0f / 100.0f;
    curve->points[4].x = (float)endpoints[1].x / 4096.0f / 100.0f;
    curve->points[4].y = (float)endpoints[1].y / 4096.0f / 100.0f;
    curve->points[4].z = (float)endpoints[1].z / 4096.0f / 100.0f;
    curve->parameterLimit = 4.0f;
    curve->pointCount = 5;
#ifndef __MWERKS__
    /* Five-point interpolation reads each control point's fourth float. */
    for (i = 0; i < curve->pointCount; ++i) {
        curve->points[i].w = 0.0f;
    }
#endif
    {
        s32 pathLength, pathLengthRatio;
        pathLength = VEC_Distance(&controlPoints[2], &endpoints[0]);
        pathLength += VEC_Distance(&controlPoints[1], &controlPoints[2]);
        pathLength += VEC_Distance(&controlPoints[0], &controlPoints[1]);
        pathLengthRatio = FX_Div(pathLength + VEC_Distance(&endpoints[1], &controlPoints[0]), 0x8000);
        curve->parameterStep = (float)FX_Div(0x5000, pathLengthRatio) / 4096.0f;
    }
}
