#include "types.h"
#pragma opt_common_subs off
#pragma opt_propagation off
typedef struct { s32 x, y, z, w; } Q;
extern s32 func_02002b60(s32 a, s32 b);
#define FM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
void func_020439bc(s32 *m, Q *q) {
    s32 x = q->x, y = q->y, z = q->z, w = q->w;
    s32 s = 0;
    s32 n, tx, ty, tz, tw;
    s32 qx, qy, qz;
    s32 wx, wy, wz;
    s32 xx, xy, xz, yy, yz, zz;
    ty = FM(y, y);
    tx = FM(x, x);
    tz = FM(z, z);
    tw = FM(w, w);
    n = tw + (tz + (tx + ty));
    if (n > 0) s = func_02002b60(0x2000, n);
    qx = FM(x, s);
    qy = FM(y, s);
    qz = FM(z, s);
    wx = FM(w, qx);
    wy = FM(w, qy);
    wz = FM(w, qz);
    xx = FM(x, qx);
    xy = FM(x, qy);
    xz = FM(x, qz);
    yy = FM(y, qy);
    yz = FM(y, qz);
    zz = FM(z, qz);
    m[0] = 0x1000 - (yy + zz);
    m[1] = xy - wz;
    m[2] = xz + wy;
    m[3] = xy + wz;
    m[4] = 0x1000 - (xx + zz);
    m[5] = yz - wx;
    m[6] = xz - wy;
    m[7] = yz + wx;
    m[8] = 0x1000 - (xx + yy);
    m[9] = 0;
    m[10] = 0;
    m[11] = 0;
}
