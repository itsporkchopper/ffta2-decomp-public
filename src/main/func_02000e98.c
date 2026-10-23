#include "types.h"
void func_02000e98(s32 *m, const s32 *v, s32 sinv, s32 cosv) {
    s32 x, y, z, omc, xs, ys, zs, xy, xz, yz; s64 ox, oy, xx, yy, zz;
    y = v[1];
    x = v[0];
    xx = (s64)x * x;
    z = v[2];
    omc = 0x1000 - cosv;
    ox = (s64)omc * x;
    yy = (s64)y * y;
    xs = ((s64)sinv * x) >> 12;
    m[0] = (s32)((omc * xx) >> 24) - -cosv;
    zz = (s64)z * z;
    m[8] = (s32)((omc * zz) >> 24) - -cosv;
    m[4] = (s32)((omc * yy) >> 24) - -cosv;
    xz = (z * ox) >> 24;
    xy = (y * ox) >> 24;
    zs = ((s64)sinv * z) >> 12;
    m[1] = xy + zs;
    m[3] = xy - zs;
    oy = (s64)omc * y;
    yz = (z * oy) >> 24;
    ys = ((s64)sinv * y) >> 12;
    m[2] = xz - ys;
    m[6] = xz + ys;
    m[5] = yz + xs;
    m[7] = yz - xs;
}
