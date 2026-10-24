#include "types.h"
typedef struct { s32 m[9]; } M33;
void func_020012e0(const M33 *a, const M33 *b, M33 *ab) {
    M33 t;
    M33 *d;
    register s32 x, y, z;
    register s32 xx, yy, zz;
    if (ab == b) d = &t; else d = ab;
    x = a->m[0];
    y = a->m[1];
    z = a->m[2];
    d->m[0] = (s32)(((s64)x * b->m[0] + (s64)y * b->m[3] + (s64)z * b->m[6]) >> 12);
    d->m[1] = (s32)(((s64)x * b->m[1] + (s64)y * b->m[4] + (s64)z * b->m[7]) >> 12);
    xx = b->m[2];
    yy = b->m[5];
    zz = b->m[8];
    d->m[2] = (s32)(((s64)x * xx + (s64)y * yy + (s64)z * zz) >> 12);
    x = a->m[3];
    y = a->m[4];
    z = a->m[5];
    d->m[5] = (s32)(((s64)x * xx + (s64)y * yy + (s64)z * zz) >> 12);
    d->m[4] = (s32)(((s64)x * b->m[1] + (s64)y * b->m[4] + (s64)z * b->m[7]) >> 12);
    xx = b->m[0];
    yy = b->m[3];
    zz = b->m[6];
    d->m[3] = (s32)(((s64)x * xx + (s64)y * yy + (s64)z * zz) >> 12);
    x = a->m[6];
    y = a->m[7];
    z = a->m[8];
    d->m[6] = (s32)(((s64)x * xx + (s64)y * yy + (s64)z * zz) >> 12);
    d->m[7] = (s32)(((s64)x * b->m[1] + (s64)y * b->m[4] + (s64)z * b->m[7]) >> 12);
    xx = b->m[2];
    yy = b->m[5];
    zz = b->m[8];
    d->m[8] = (s32)(((s64)x * xx + (s64)y * yy + (s64)z * zz) >> 12);
    if (d == &t) *ab = t;
}
