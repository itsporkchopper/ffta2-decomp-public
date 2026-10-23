#include "types.h"
typedef struct { s32 x, y, z, w; } Q;
extern s16 data_02114774[];
extern s32 func_02011d18(s32 x);
extern s32 func_02043b90(Q *a, Q *b);
extern s32 func_02043c08(s32 x);
extern s32 func_02002b60(s32 a, s32 b);
#define FM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
static inline s32 sn(s32 ang) {
    s32 v = func_02002b60(ang, 0x6488) * 0x168;
    s32 i = (s32)((u32)(v << 4) >> 16) >> 4;
    return data_02114774[i * 2];
}
BOOL func_02043c68(Q *out, Q *a, Q *b, s32 t) {
    s32 bx, by, bz, bw;
    s32 d, ang, sa, wa, wb;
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
    out->x = FM(bx, wb) + FM(a->x, wa);
    out->y = FM(by, wb) + FM(a->y, wa);
    out->z = FM(bz, wb) + FM(a->z, wa);
    out->w = FM(bw, wb) + FM(a->w, wa);
    return 1;
}
