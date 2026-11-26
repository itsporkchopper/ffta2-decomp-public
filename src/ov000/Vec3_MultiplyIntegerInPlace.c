#include "types.h"

void Vec3_MultiplyIntegerInPlace(s32 *v, s32 k)
{
    v[0] = v[0] * k;
    v[1] = v[1] * k;
    v[2] = v[2] * k;
}
