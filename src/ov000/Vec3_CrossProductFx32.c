#include "types.h"

typedef struct { s32 x, y, z; } V3;

#define fxm(a, b) ((s32)(((s64)(a) * (b) + 0x800LL) >> 12))

void Vec3_CrossProductFx32(V3 *firstVector, V3 *secondVector, V3 *vectorOut)
{
    s32 t;
    t = fxm(secondVector->y, firstVector->z);
    t = fxm(firstVector->y, secondVector->z) - t;
    vectorOut->x = t;
    t = fxm(secondVector->z, firstVector->x);
    t = fxm(firstVector->z, secondVector->x) - t;
    vectorOut->y = t;
    t = fxm(secondVector->x, firstVector->y);
    t = fxm(firstVector->x, secondVector->y) - t;
    vectorOut->z = t;
}
