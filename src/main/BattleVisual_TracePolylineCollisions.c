#include "types.h"

typedef struct { u8 b[12]; } P;
extern s32 BattleVisual_TraceSegmentCollisions(s32 sourceUnit, s32 targetUnit, void *segmentStart, void *segmentEnd, s32 hitPoint, s32 *hitUnit, s32 *g, s32 h);

#pragma opt_strength_reduction off
s32 BattleVisual_TracePolylineCollisions(s32 a, s32 b, P *points, s32 pointCount, s32 e, s32 *f, s32 *g, s32 h)
{
    s32 i;
    s32 segmentResult;

    *g = 0;
    *f = 0;
    i = 1;
    goto cond;
body:
    segmentResult = BattleVisual_TraceSegmentCollisions(a, b, &points[i - 1], &points[i], e, f, g, h);
    if (segmentResult != 0x1000) return segmentResult + ((i - 1) << 12);
    i++;
cond:
    if (i < pointCount) goto body;
    return (pointCount - 1) << 12;
}
