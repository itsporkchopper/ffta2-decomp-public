#include "types.h"
#define FXM(a, b) ((fx32)(((s64)(a) * (b) + 0x800) >> 12))

void Vec3_MultiplyFx32InPlace(fx32 *vectorInOut, fx32 k)
{
    vectorInOut[0] = FXM(vectorInOut[0], k);
    vectorInOut[1] = FXM(vectorInOut[1], k);
    vectorInOut[2] = FXM(vectorInOut[2], k);
}
