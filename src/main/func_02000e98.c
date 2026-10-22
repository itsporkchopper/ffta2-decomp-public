#include "types.h"

void func_02000e98(s32 *m, const s32 *v, s32 sinv, s32 cosv) {
    s32 x = v[0];
    s32 y = v[1];
    s32 z = v[2];
    s32 omc = 0x1000 - cosv;
    s64 ox = (s64)omc * x;
    s64 oy = (s64)omc * y;
    s64 xx = (s64)x * x;
    s64 yy = (s64)y * y;
    s64 zz = (s64)z * z;
    s32 xs = ((s64)sinv * x) >> 12;
    s32 xy = (y * ox) >> 24;
    s32 xz;
    s32 yz;
    s32 ys, zs;
    s32 t;

    m[0] = cosv + (s32)((omc * xx) >> 24);
    m[4] = cosv + (s32)((omc * yy) >> 24);
    m[8] = cosv + (s32)((omc * zz) >> 24);
    ys = ((s64)sinv * y) >> 12;
    zs = ((s64)sinv * z) >> 12;
    m[1] = xy + zs;
    m[3] = xy - zs;
    xz = (z * ox) >> 24;
    m[2] = xz - ys;
    m[6] = xz + ys;
    yz = (z * oy) >> 24;
    m[5] = yz + xs;
    m[7] = yz - xs;
}
