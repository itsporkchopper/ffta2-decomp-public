#include "types.h"

typedef struct { float constantCoefficient, linearCoefficient, quadraticCoefficient, cubicCoefficient; } WorldMapCubicSplineCoefficients;

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void WorldMap_ComputeCubicSpline(s16 *pointCoordinates, s32 pointCount, float *solveWorkspace, WorldMapCubicSplineCoefficients *coefficients)
{
    s32 pointIndex;
    s32 lastPointIndex = pointCount - 1;
    float eliminationDivisor;
    pointIndex = 0;
    goto t1;
b1:
    coefficients[pointIndex].constantCoefficient = pointCoordinates[pointIndex];
    pointIndex++;
t1:
    if (pointIndex <= lastPointIndex) goto b1;
    coefficients[0].quadraticCoefficient = coefficients[lastPointIndex].quadraticCoefficient = 0;
    pointIndex = 1;
    goto t2;
b2:
    coefficients[pointIndex].quadraticCoefficient = 3.0f * (coefficients[pointIndex + 1].constantCoefficient + (coefficients[pointIndex - 1].constantCoefficient - 2.0f * coefficients[pointIndex].constantCoefficient));
    pointIndex++;
t2:
    if (pointIndex < lastPointIndex) goto b2;
    solveWorkspace[0] = 0;
    pointIndex = 1;
    goto t3;
b3:
    {
        s32 previousPointIndex = pointIndex - 1;
        eliminationDivisor = 4.0f - solveWorkspace[previousPointIndex];
        coefficients[pointIndex].quadraticCoefficient = (coefficients[pointIndex].quadraticCoefficient - coefficients[previousPointIndex].quadraticCoefficient) / eliminationDivisor;
        solveWorkspace[pointIndex] = 1.0f / eliminationDivisor;
        pointIndex++;
    }
t3:
    if (pointIndex < lastPointIndex) goto b3;
    pointIndex = lastPointIndex - 1;
    goto t4;
b4:
    coefficients[pointIndex].quadraticCoefficient = coefficients[pointIndex].quadraticCoefficient - coefficients[pointIndex + 1].quadraticCoefficient * solveWorkspace[pointIndex];
    pointIndex--;
t4:
    if (pointIndex > 0) goto b4;
    coefficients[lastPointIndex].linearCoefficient = coefficients[lastPointIndex].cubicCoefficient = 0;
    pointIndex = 0;
    goto t5;
b5:
    {
        s32 nextPointIndex = pointIndex + 1;
        coefficients[pointIndex].cubicCoefficient = (coefficients[nextPointIndex].quadraticCoefficient - coefficients[pointIndex].quadraticCoefficient) / 3.0f;
        coefficients[pointIndex].linearCoefficient = ((coefficients[nextPointIndex].constantCoefficient - coefficients[pointIndex].constantCoefficient) - coefficients[pointIndex].quadraticCoefficient) - coefficients[pointIndex].cubicCoefficient;
        pointIndex++;
    }
t5:
    if (pointIndex < lastPointIndex) goto b5;
}
