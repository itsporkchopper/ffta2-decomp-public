#include "types.h"
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
#define FM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
extern s32 FX_Div(s32, s32);
#pragma opt_propagation off
void Vec3_EvaluateQuadraticBSplineFx32(s32 parameterFx12, s32 *controlPoints, s32 *positionOut)
{
    s32 inverseParameterFx12 = 0x1000 - parameterFx12;
    s32 firstWeightFx12, secondWeightFx12;
    s32 thirdWeightFx12;
    s32 firstTerm, secondTerm, thirdTerm;
    firstWeightFx12 = FX_Div(fxm(inverseParameterFx12, inverseParameterFx12), 0x2000);
    secondWeightFx12 = fxm(inverseParameterFx12, parameterFx12) + 0x800;
    thirdWeightFx12 = FX_Div(fxm(parameterFx12, parameterFx12), 0x2000);
    secondTerm = FM(secondWeightFx12, controlPoints[4]);
    firstTerm = FM(firstWeightFx12, controlPoints[0]);
    thirdTerm = FM(thirdWeightFx12, controlPoints[8]);
    positionOut[0] = thirdTerm + (firstTerm + secondTerm);
    secondTerm = FM(secondWeightFx12, controlPoints[5]);
    firstTerm = FM(firstWeightFx12, controlPoints[1]);
    thirdTerm = FM(thirdWeightFx12, controlPoints[9]);
    positionOut[1] = thirdTerm + (firstTerm + secondTerm);
    secondTerm = FM(secondWeightFx12, controlPoints[6]);
    firstTerm = FM(firstWeightFx12, controlPoints[2]);
    thirdTerm = FM(thirdWeightFx12, controlPoints[10]);
    positionOut[2] = thirdTerm + (firstTerm + secondTerm);
}
