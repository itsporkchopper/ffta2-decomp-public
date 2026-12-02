#include "battle_arrow_curve.h"
#include "map_projection.h"

typedef struct { s32 x, y, z; } WorldVector;

extern s32 abs(s32 x);
extern s32 BattleVisual_TracePolylineCollisions(s32 a, s32 b, WorldVector *arr, s32 n, WorldVector *e, s32 *f, s32 *g, s32 h);
extern s32 VEC_Distance(WorldVector *firstVector, WorldVector *secondVector);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern void Curve_EvaluatePointF32(BattleArrowCurvePoint *out, BattleArrowCurvePoint *controlPoints, s32 pointCount, float parameter);

#pragma opt_strength_reduction off
/* Retain the separate indexed component loads in the arc output loop. */
#pragma opt_loop_invariants off
#pragma opt_propagation off
s32 BattleVisual_BuildTileToTileArc(s32 sourceUnit, s32 targetUnit, u32 sourceTileX, u32 sourceTileY, u8 targetTileX, u8 targetTileY, u8 rangeTiles, BattleTileArcResult *arcResultOut, s32 h)
{
    WorldVector hitPoint;
    WorldVector polylinePoints[5];
    BattleArrowCurvePoint controlPoints[3];
    BattleArrowCurvePoint sampledCurvePoint;
    WorldVector savedMidPoint;
    WorldVector retryHitPoint;
    s32 fl[2];
    s16 sourceWorldPosition[3];
    s16 targetWorldPosition[3];
    s32 retryHitUnit;
    s32 hitPathPositionFx12;
    s32 n;
    s32 r5;
    s32 i;
    s32 k;
    s16 ymid;

    n = abs(targetTileX - sourceTileX) + abs(targetTileY - sourceTileY);
    n &= 0xff;
    if (n == 0) return 0;
    if (n > rangeTiles) n = rangeTiles;
    r5 = (s16)((s16)(rangeTiles * 2 - n) << 4);
    arcResultOut->parameterStep = 12.0f / (float)(s16)(n * 32 + 0x10);
    Map_GetTileSurfaceWorldPosition(&sourceWorldPosition[0], &sourceWorldPosition[1], &sourceWorldPosition[2], sourceTileX, sourceTileY);
    polylinePoints[0].x = sourceWorldPosition[0] << 12;
    polylinePoints[0].y = (sourceWorldPosition[1] + 0x18) << 12;
    polylinePoints[0].z = sourceWorldPosition[2] << 12;
    Map_GetTileSurfaceWorldPosition(&targetWorldPosition[0], &targetWorldPosition[1], &targetWorldPosition[2],
#ifdef __MWERKS__
        /* Reload X from the original byte argument slot. */
        *(const u8 *)&targetTileX,
#else
        targetTileX,
#endif
        targetTileY);
    polylinePoints[4].x = targetWorldPosition[0] << 12;
    polylinePoints[4].y = (targetWorldPosition[1] + 0x18) << 12;
    polylinePoints[4].z = targetWorldPosition[2] << 12;
    ymid = sourceWorldPosition[1] + ((targetWorldPosition[1] - sourceWorldPosition[1]) >> 1);
    polylinePoints[2].x = (s16)(sourceWorldPosition[0] + ((targetWorldPosition[0] - sourceWorldPosition[0]) >> 1)) << 12;
    polylinePoints[2].y = ((s16)(n << 4) + ymid + 0x18) << 12;
    polylinePoints[2].z = (s16)(sourceWorldPosition[2] + ((targetWorldPosition[2] - sourceWorldPosition[2]) >> 1)) << 12;
    controlPoints[0].x = (float)(polylinePoints[0].x >> 12) / 100.0f;
    controlPoints[0].y = (float)(polylinePoints[0].y >> 12) / 100.0f;
    controlPoints[0].z = (float)(polylinePoints[0].z >> 12) / 100.0f;
    controlPoints[1].x = (float)(polylinePoints[2].x >> 12) / 100.0f;
    controlPoints[1].y = (float)(polylinePoints[2].y >> 12) / 100.0f;
    controlPoints[1].z = (float)(polylinePoints[2].z >> 12) / 100.0f;
    controlPoints[2].x = (float)(polylinePoints[4].x >> 12) / 100.0f;
    controlPoints[2].y = (float)(polylinePoints[4].y >> 12) / 100.0f;
    controlPoints[2].z = (float)(polylinePoints[4].z >> 12) / 100.0f;
#ifndef __MWERKS__
    /* Three-point interpolation reads the fourth float of each control point. */
    controlPoints[0].w = 0.0f;
    controlPoints[1].w = 0.0f;
    controlPoints[2].w = 0.0f;
#endif
    Curve_EvaluatePointF32(&sampledCurvePoint, controlPoints, 3, 0.5f);
    polylinePoints[1].x = (s32)(100.0f * sampledCurvePoint.x) << 12;
    polylinePoints[1].y = (s32)(100.0f * sampledCurvePoint.y) << 12;
    polylinePoints[1].z = (s32)(100.0f * sampledCurvePoint.z) << 12;
    Curve_EvaluatePointF32(&sampledCurvePoint, controlPoints, 3, 1.5f);
    polylinePoints[3].x = (s32)(100.0f * sampledCurvePoint.x) << 12;
    polylinePoints[3].y = (s32)(100.0f * sampledCurvePoint.y) << 12;
    polylinePoints[3].z = (s32)(100.0f * sampledCurvePoint.z) << 12;
    hitPathPositionFx12 = BattleVisual_TracePolylineCollisions(sourceUnit, targetUnit, polylinePoints, 5, &hitPoint, &fl[1], &fl[0], h);
    if (!(fl[1] == targetUnit && fl[0] == 0) && r5 > n) {
        savedMidPoint = polylinePoints[2];
        polylinePoints[2].y = (r5 + ymid + 0x18) << 12;
        controlPoints[1].y = (float)(polylinePoints[2].y >> 12) / 100.0f;
        Curve_EvaluatePointF32(&sampledCurvePoint, controlPoints, 3, 0.5f);
        polylinePoints[1].x = (s32)(100.0f * sampledCurvePoint.x) << 12;
        polylinePoints[1].y = (s32)(100.0f * sampledCurvePoint.y) << 12;
        polylinePoints[1].z = (s32)(100.0f * sampledCurvePoint.z) << 12;
        Curve_EvaluatePointF32(&sampledCurvePoint, controlPoints, 3, 1.5f);
        polylinePoints[3].x = (s32)(100.0f * sampledCurvePoint.x) << 12;
        polylinePoints[3].y = (s32)(100.0f * sampledCurvePoint.y) << 12;
        polylinePoints[3].z = (s32)(100.0f * sampledCurvePoint.z) << 12;
        n = BattleVisual_TracePolylineCollisions(sourceUnit, targetUnit, polylinePoints, 5, &retryHitPoint, &retryHitUnit, &fl[0], h);
        if (targetUnit != retryHitUnit && targetUnit == fl[1]) {
            polylinePoints[2] = savedMidPoint;
        } else {
            hitPathPositionFx12 = n;
            hitPoint = retryHitPoint;
            fl[1] = retryHitUnit;
        }
    }
    i = 0;
    goto cond;
body:
    k = i << 1;
    arcResultOut->points[i].x = (float)polylinePoints[k].x / 4096.0f / 100.0f;
    arcResultOut->points[i].y = (float)polylinePoints[k].y / 4096.0f / 100.0f;
    arcResultOut->points[i].z = (float)polylinePoints[k].z / 4096.0f / 100.0f;
#ifndef __MWERKS__
    arcResultOut->points[i].w = 0.0f;
#endif
    i++;
cond:
    if (i < 3) goto body;
    arcResultOut->hitPointX = hitPoint.x >> 12;
    arcResultOut->hitPointY = hitPoint.y >> 12;
    arcResultOut->hitPointZ = hitPoint.z >> 12;
    arcResultOut->hitUnit = fl[1];
    arcResultOut->parameterLimit = (float)hitPathPositionFx12 / 4096.0f;
    n = VEC_Distance(&polylinePoints[2], &polylinePoints[0]) + VEC_Distance(&polylinePoints[4], &polylinePoints[2]);
    n = FX_Div(n, 0x4000);
    if (n == 0) {
        arcResultOut->parameterStep = 3.0f;
    } else {
        arcResultOut->parameterStep = (float)FX_Div(0x3000, n) / 4096.0f;
    }
    arcResultOut->parameterLimit = arcResultOut->parameterLimit + arcResultOut->parameterStep;
    arcResultOut->parameterLimit = arcResultOut->parameterLimit + arcResultOut->parameterStep;
    if (arcResultOut->parameterLimit >= 3.0f) arcResultOut->parameterLimit = 2.0f;
    return 1;
}
