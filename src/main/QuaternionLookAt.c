#include "types.h"

typedef struct { s32 v[3]; } Matrix33RowFx32;
typedef struct { s32 m[12]; } Matrix43Fx32;
typedef struct { s32 x, y, z; } QuaternionVectorFx32;
typedef struct { s32 x, y, z, w; } QuaternionFx32;

typedef struct {
    QuaternionFx32 orientation;
    QuaternionVectorFx32 targetPosition;
    QuaternionVectorFx32 eyePosition;
    s32 interpolationFactorFx32;
    s32 movementStepFx32;
} QuaternionLookAtState;

const QuaternionVectorFx32 gQuaternionLookAtMovementUpVector = {4096, 4096, 4096};
const QuaternionVectorFx32 gQuaternionLookAtUpVector = {0, 4096, 4096};
const s32 gQuaternionNextAxis[3] = {1, 2, 0};
const QuaternionVectorFx32 gQuaternionLookAtMovementNegativeZVector = {0, 0, -4096};

extern s32 FX_Sqrt(s32 x);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern double acos(double x);
extern const s16 gFxSinCosTable[];
extern s32 abs(s32 x);
extern void MTX_LookAt(s32 *position, s32 *upVector, s32 *target, s32 *matrixOut);
extern s32 MTX_Inverse43(s32 *source, s32 *destination);
extern void MTX_MultVec43(QuaternionVectorFx32 *v, Matrix43Fx32 *matrix, QuaternionVectorFx32 *out);
extern void VEC_MultAdd(s32 factor, QuaternionVectorFx32 *scaledVector, QuaternionVectorFx32 *baseVector, QuaternionVectorFx32 *out);
extern void VEC_Subtract(QuaternionVectorFx32 *firstVector, QuaternionVectorFx32 *secondVector, QuaternionVectorFx32 *out);
extern s32 VEC_Mag(QuaternionVectorFx32 *vector);

#pragma optimization_level 2
#define FM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
void Quaternion_FromMatrix33Fx32(s32 *quaternionOut, Matrix33RowFx32 *matrix) {
    const s32 *coefficients = (const s32 *)matrix;
    s32 trace;
    s32 root, componentScale, largestDiagonalAxis, nextAxis, remainingAxis, xDifference, yDifference, zDifference;
    trace = (s32)((u32)coefficients[0] + (u32)coefficients[4] + (u32)coefficients[8]);
    if (trace >= 0) {
        root = FX_Sqrt((s32)((u32)trace + 0x1000));
        quaternionOut[3] = (s32)((((s64)root << 11) + 0x800) >> 12);
        componentScale = FX_Div(0x800, root);
        xDifference = (s32)((u32)matrix[2].v[1] - (u32)matrix[1].v[2]);
        quaternionOut[0] = FM(xDifference, componentScale);
        yDifference = (s32)((u32)matrix[0].v[2] - (u32)matrix[2].v[0]);
        quaternionOut[1] = FM(yDifference, componentScale);
        zDifference = (s32)((u32)matrix[1].v[0] - (u32)matrix[0].v[1]);
        quaternionOut[2] = FM(zDifference, componentScale);
    } else {
        largestDiagonalAxis = 0;
        if (matrix[1].v[1] > matrix[0].v[0]) largestDiagonalAxis = 1;
        if (matrix[2].v[2] > matrix[largestDiagonalAxis].v[largestDiagonalAxis]) largestDiagonalAxis = 2;
        nextAxis = gQuaternionNextAxis[largestDiagonalAxis];
        remainingAxis = gQuaternionNextAxis[nextAxis];
        root = FX_Sqrt((s32)((u32)matrix[largestDiagonalAxis].v[largestDiagonalAxis] - ((u32)matrix[nextAxis].v[nextAxis] + (u32)matrix[remainingAxis].v[remainingAxis]) + 0x1000));
        quaternionOut[largestDiagonalAxis] = root >> 1;
        componentScale = root;
        if (root != 0) componentScale = FX_Div(0x800, root);
        quaternionOut[nextAxis] = fxm((s32)((u32)matrix[nextAxis].v[largestDiagonalAxis] + (u32)matrix[largestDiagonalAxis].v[nextAxis]), componentScale);
        quaternionOut[remainingAxis] = fxm((s32)((u32)matrix[remainingAxis].v[largestDiagonalAxis] + (u32)matrix[largestDiagonalAxis].v[remainingAxis]), componentScale);
        quaternionOut[3] = fxm((s32)((u32)matrix[remainingAxis].v[nextAxis] - (u32)matrix[nextAxis].v[remainingAxis]), componentScale);
    }
}
#pragma optimization_level 4
#undef FM

#pragma opt_common_subs off
#pragma opt_propagation off
#define FM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
void Quaternion_ToMatrix43Fx32(s32 *matrixOut, QuaternionFx32 *quaternion) {
    s32 x = quaternion->x, y = quaternion->y, z = quaternion->z, w = quaternion->w;
    s32 normalizationScale = 0;
    s32 normSquared, xSquared, ySquared, zSquared, wSquared;
    s32 scaledX, scaledY, scaledZ;
    s32 wx, wy, wz;
    s32 xx, xy, xz, yy, yz, zz;
    ySquared = FM(y, y);
    xSquared = FM(x, x);
    zSquared = FM(z, z);
    wSquared = FM(w, w);
    normSquared = wSquared + (zSquared + (xSquared + ySquared));
    if (normSquared > 0) normalizationScale = FX_Div(0x2000, normSquared);
    scaledX = FM(x, normalizationScale);
    scaledY = FM(y, normalizationScale);
    scaledZ = FM(z, normalizationScale);
    wx = FM(w, scaledX);
    wy = FM(w, scaledY);
    wz = FM(w, scaledZ);
    xx = FM(x, scaledX);
    xy = FM(x, scaledY);
    xz = FM(x, scaledZ);
    yy = FM(y, scaledY);
    yz = FM(y, scaledZ);
    zz = FM(z, scaledZ);
    matrixOut[0] = 0x1000 - (yy + zz);
    matrixOut[1] = xy - wz;
    matrixOut[2] = xz + wy;
    matrixOut[3] = xy + wz;
    matrixOut[4] = 0x1000 - (xx + zz);
    matrixOut[5] = yz - wx;
    matrixOut[6] = xz - wy;
    matrixOut[7] = yz + wx;
    matrixOut[8] = 0x1000 - (xx + yy);
    matrixOut[9] = 0;
    matrixOut[10] = 0;
    matrixOut[11] = 0;
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
#undef FM

#pragma opt_propagation off
#define FM(x, y) ((s32)(((s64)(x) * (y) + 0x800) >> 12))
s32 Quaternion_DotFx32(QuaternionFx32 *left, QuaternionFx32 *right) {
    s32 yProduct = FM(left->y, right->y);
    s32 xProduct = FM(left->x, right->x);
    s32 zProduct = FM(left->z, right->z);
    s32 wProduct = FM(left->w, right->w);
    return wProduct + (zProduct + (xProduct + yProduct));
}
#pragma opt_propagation reset
#undef FM

s32 Math_AcosFx32(s32 cosineFx32) {
    float angleRadians = (float)acos((double)((float)cosineFx32 / 4096.0f));
    float roundedAngleScaled;
    if (angleRadians > 0.0f) roundedAngleScaled = 4096.0f * angleRadians + 0.5f;
    else roundedAngleScaled = angleRadians * 4096.0f - 0.5f;
    return (s32)roundedAngleScaled;
}

static inline s32 FM(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}
static inline s32 FM64(s32 a, s64 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}
#define FMm(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
#pragma opt_propagation off
static inline s16 sn(s32 ang) { return gFxSinCosTable[((u16)((FX_Div(ang, 0x6488) * 0x168) >> 12) >> 4) * 2]; }
BOOL Quaternion_InterpolateFx32(QuaternionFx32 *quaternionOut, QuaternionFx32 *start, QuaternionFx32 *end, s32 factorFx32) {
    s32 signedEndX, signedEndY, signedEndZ, signedEndW;
    s32 dotFx32, angleRadiansFx32, lookupValue, startWeight, endWeight;
    s64 startWeight64;
    s64 endWeight64;
    s32 weightedStartZ, weightedEndZ;
    if (factorFx32 == 0) {
        quaternionOut->x = start->x;
        quaternionOut->y = start->y;
        quaternionOut->z = start->z;
        quaternionOut->w = start->w;
        return 1;
    }
    if (abs(factorFx32) >= 0x1000) {
        quaternionOut->x = end->x;
        quaternionOut->y = end->y;
        quaternionOut->z = end->z;
        quaternionOut->w = end->w;
        return 1;
    }
    dotFx32 = Quaternion_DotFx32(start, end);
    signedEndX = end->x; signedEndY = end->y; signedEndZ = end->z; signedEndW = end->w;
    if (dotFx32 < 0) {
        dotFx32 = -dotFx32;
        signedEndX = -signedEndX;
        signedEndY = -signedEndY;
        signedEndZ = -signedEndZ;
        signedEndW = -signedEndW;
    }
    if (abs(dotFx32) > 0x1000) return 0;
    angleRadiansFx32 = Math_AcosFx32(dotFx32);
    lookupValue = sn(angleRadiansFx32);
    if (lookupValue == 0) return 0;
    startWeight = FX_Div(sn(FM(0x1000 - factorFx32, angleRadiansFx32)), lookupValue);
    endWeight = FX_Div(sn(FM(factorFx32, angleRadiansFx32)), lookupValue);
    quaternionOut->x = FMm(start->x, startWeight) + FM(signedEndX, endWeight);
    endWeight64 = endWeight;
    quaternionOut->y = FMm(start->y, startWeight) + FM(signedEndY, endWeight);
    startWeight64 = startWeight;
    weightedEndZ = FM(signedEndZ, endWeight);
    weightedStartZ = FMm(start->z, startWeight);
    quaternionOut->z = weightedStartZ + weightedEndZ;
    quaternionOut->w = ((s32)(((s64)start->w * startWeight64 + 0x800) >> 12)) + FM64(signedEndW, endWeight64);
    return 1;
}
#pragma opt_propagation reset
#undef FMm

void Quaternion_FromLookAtFx32(QuaternionFx32 *quaternionOut, QuaternionVectorFx32 *position, QuaternionVectorFx32 *up, QuaternionVectorFx32 *target) {
    s32 rotationMatrix[12];
    MTX_LookAt(&position->x, &up->x, &target->x, rotationMatrix);
    rotationMatrix[11] = 0;
    rotationMatrix[10] = 0;
    rotationMatrix[9] = 0;
    MTX_Inverse43(rotationMatrix, rotationMatrix);
    Quaternion_FromMatrix33Fx32((s32 *)quaternionOut, (Matrix33RowFx32 *)rotationMatrix);
}

void Quaternion_InitializeLookAtInterpolation(QuaternionLookAtState *state, QuaternionVectorFx32 *targetPosition, QuaternionVectorFx32 *eyePosition, s32 interpolationFactorFx32, s32 movementStepFx32) {
    QuaternionVectorFx32 up = gQuaternionLookAtUpVector;
    s32 targetX;
    s32 targetY;
    s32 targetZ;
    s32 eyeX;
    s32 eyeY;
    s32 eyeZ;
    targetX = targetPosition->x;
    targetZ = targetPosition->z;
    targetY = targetPosition->y;
    state->targetPosition.x = targetX;
    state->targetPosition.y = targetY;
    state->targetPosition.z = targetZ;
    eyeX = eyePosition->x;
    eyeY = eyePosition->y;
    eyeZ = eyePosition->z;
    state->eyePosition.x = eyeX;
    state->eyePosition.y = eyeY;
    state->eyePosition.z = eyeZ;
    Quaternion_FromLookAtFx32(&state->orientation, &state->eyePosition, &up, &state->targetPosition);
    state->interpolationFactorFx32 = interpolationFactorFx32;
    state->movementStepFx32 = movementStepFx32;
}

BOOL Quaternion_StepLookAtMovementFx32(QuaternionLookAtState *state, s32 targetDistanceLimitFx32) {
    QuaternionFx32 targetOrientation;
    Matrix43Fx32 rotationMatrix;
    QuaternionVectorFx32 up = gQuaternionLookAtMovementUpVector;
    QuaternionVectorFx32 negativeZVector = gQuaternionLookAtMovementNegativeZVector;
    QuaternionVectorFx32 d;
    Quaternion_FromLookAtFx32(&targetOrientation, &state->eyePosition, &up, &state->targetPosition);
    Quaternion_InterpolateFx32(&state->orientation, &targetOrientation, &state->orientation, state->interpolationFactorFx32);
    Quaternion_ToMatrix43Fx32(rotationMatrix.m, &state->orientation);
    MTX_MultVec43(&negativeZVector, &rotationMatrix, &d);
    VEC_MultAdd(state->movementStepFx32, &d, &state->eyePosition, &state->eyePosition);
    VEC_Subtract(&state->targetPosition, &state->eyePosition, &d);
    return VEC_Mag(&d) < targetDistanceLimitFx32;
}
