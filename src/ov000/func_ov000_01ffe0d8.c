#include "types.h"
#define FXM(a, b) ((fx32)(((s64)(a) * (b) + 0x800) >> 12))

void func_ov000_01ffe0d8(fx32 *a, fx32 *b, fx32 *out)
{
    fx32 t1, t2;
    t1 = FXM(b[1], a[2]);
    t2 = FXM(a[1], b[2]);
    out[0] = t2 - t1;
    t1 = FXM(b[2], a[0]);
    t2 = FXM(a[2], b[0]);
    out[1] = t2 - t1;
    t1 = FXM(b[0], a[1]);
    t2 = FXM(a[0], b[1]);
    out[2] = t2 - t1;
}
