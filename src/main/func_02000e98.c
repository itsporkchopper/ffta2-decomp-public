#include "types.h"
void func_02000e98(s32 *m, const s32 *v, s32 sinVal, s32 cosVal)
{
    s64 t, ss, xx, yy, zz;
    s32 xy, yz, zx, xs, ys, zs;

    t = (s64)(0x1000 - cosVal);
    xx = v[0];
    yy = v[1];
    zz = v[2];
    ss = sinVal;

    m[0] = (s32)((xx * xx * t) >> 24) - -cosVal;
    xy = (s32)((t * xx * yy) >> 24);
    xs = (s32)((ss * xx) >> 12);
    m[4] = (s32)((yy * yy * t) >> 24) - -cosVal;
    m[8] = (s32)((zz * zz * t) >> 24) - -cosVal;
    zs = (s32)((ss * zz) >> 12);
    m[1] = xy + zs;
    m[3] = xy - zs;
    zx = (s32)((t * xx * zz) >> 24);
    ys = (s32)((ss * yy) >> 12);
    m[2] = zx - ys;
    m[6] = zx + ys;
    yz = (s32)((t * yy * zz) >> 24);
    m[5] = yz + xs;
    m[7] = yz - xs;
}
