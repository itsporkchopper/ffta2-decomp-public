#include "types.h"

typedef struct { s32 x, y, z, w; } V4;

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

#pragma opt_loop_invariants off
void Vec3_WeightedSumXYZArrayFx32(V4 *vectorsOut, V4 *firstVectors, V4 *secondVectors, s32 firstWeightFx12, s32 secondWeightFx12, s32 vectorCount)
{
    unsigned long z;
    s32 i;
    u32 u;
    s32 v;
    i = 0;
    goto cond;
body:
    u = fxm(secondVectors[i].x, secondWeightFx12);
    v = fxm(firstVectors[i].x, firstWeightFx12);
    vectorsOut[i].x = v + u;
    u = fxm(secondVectors[i].y, secondWeightFx12);
    v = fxm(firstVectors[i].y, firstWeightFx12);
    vectorsOut[i].y = v + u;
    u = fxm(secondVectors[i].z, secondWeightFx12);
    z = fxm(firstVectors[i].z, firstWeightFx12);
    u = z + u;
    vectorsOut[i].z = u;
    i++;
cond:
    if (i < vectorCount) goto body;
}
