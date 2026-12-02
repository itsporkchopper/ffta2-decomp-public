#include "types.h"

void Vec3_MultiplyIntegerInPlace(s32 *vectorInOut, s32 k)
{
    vectorInOut[0] = vectorInOut[0] * k;
    vectorInOut[1] = vectorInOut[1] * k;
    vectorInOut[2] = vectorInOut[2] * k;
}
