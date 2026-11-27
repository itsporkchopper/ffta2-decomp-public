#include "types.h"
typedef struct { s32 x, y, z, w; } Q;
extern s16 gFxSinCosFirstQuadrantView[];
extern s32 abs(s32 x);
extern s32 Quaternion_DotFx32(Q *a, Q *b);
extern s32 Math_AcosFx32(s32 x);
extern s32 FX_Div(s32 a, s32 b);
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
static inline s16 sn(s32 ang) { return gFxSinCosFirstQuadrantView[((u16)((FX_Div(ang, 0x6488) * 0x168) >> 12) >> 4) * 2]; }
BOOL Quaternion_InterpolateFx32(Q *quaternionOut, Q *start, Q *end, s32 factorFx32) {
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
