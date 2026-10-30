#include "types.h"
typedef struct { s32 x, y, z, w; } Q;
extern s16 data_02114774[];
extern s32 func_02011d18(s32 x);
extern s32 func_02043b90(Q *a, Q *b);
extern s32 func_02043c08(s32 x);
extern s32 func_02002b60(s32 a, s32 b);
static inline s32 FM(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}
static inline s32 FM64(s32 a, s64 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}
#define FMm(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
#pragma opt_propagation off
static inline s16 sn(s32 ang) { return data_02114774[((u16)((func_02002b60(ang, 0x6488) * 0x168) >> 12) >> 4) * 2]; }
BOOL func_02043c68(Q *out, Q *a, Q *b, s32 t) {
    s32 bx, by, bz, bw;
    s32 d, ang, sa, wa, wb;
    s64 wa64;
    s64 wb64;
    s32 za, zb;
    if (t == 0) {
        out->x = a->x;
        out->y = a->y;
        out->z = a->z;
        out->w = a->w;
        return 1;
    }
    if (func_02011d18(t) >= 0x1000) {
        out->x = b->x;
        out->y = b->y;
        out->z = b->z;
        out->w = b->w;
        return 1;
    }
    d = func_02043b90(a, b);
    bx = b->x; by = b->y; bz = b->z; bw = b->w;
    if (d < 0) {
        d = -d;
        bx = -bx;
        by = -by;
        bz = -bz;
        bw = -bw;
    }
    if (func_02011d18(d) > 0x1000) return 0;
    ang = func_02043c08(d);
    sa = sn(ang);
    if (sa == 0) return 0;
    wa = func_02002b60(sn(FM(0x1000 - t, ang)), sa);
    wb = func_02002b60(sn(FM(t, ang)), sa);
    out->x = FMm(a->x, wa) + FM(bx, wb);
    wb64 = wb;
    out->y = FMm(a->y, wa) + FM(by, wb);
    wa64 = wa;
    zb = FM(bz, wb);
    za = FMm(a->z, wa);
    out->z = za + zb;
    out->w = ((s32)(((s64)a->w * wa64 + 0x800) >> 12)) + FM64(bw, wb64);
    return 1;
}
