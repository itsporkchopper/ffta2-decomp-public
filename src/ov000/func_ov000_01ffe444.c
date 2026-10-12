#include "types.h"
#define FXM(a, b) ((fx32)(((s64)(a) * (b) + 0x800) >> 12))

void func_ov000_01ffe444(fx32 *v, fx32 k)
{
    v[0] = FXM(v[0], k);
    v[1] = FXM(v[1], k);
    v[2] = FXM(v[2], k);
}
