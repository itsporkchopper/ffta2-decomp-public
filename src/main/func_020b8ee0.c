#include "types.h"

extern u32 Rand_NextU32(s32 x);
extern s32 Unit_GetProperty(s32 o, s32 n);
extern s32 Unit_GetDataProperty(s32 o, s32 n);

s32 func_020b8ee0(s32 a, s32 sel, s32 c, s32 d, s32 mn, s32 mx)
{
    s32 base;
    s32 w;
    u32 m3;
    s32 lvl;
    s32 q;
    s32 v;
    s32 t;

    m3 = Rand_NextU32(0) % 3;
    base = Unit_GetProperty(a, sel);
    w = Unit_GetDataProperty(a, c) * 10;
    lvl = Unit_GetProperty(a, 0xe);
    if (sel == 0x11) {
        if (lvl == 1) {
            q = 100;
        } else {
            q = Unit_GetDataProperty(a, d);
        }
        if (Rand_NextU32(0) % 100 < q) {
            if (lvl > 1) {
                w = 10;
            }
            base += w / 10;
        }
    } else {
        if (lvl == 1) {
            v = 0;
        } else {
            v = Unit_GetDataProperty(a, d);
        }
        t = v * 10;
        if (m3 == 0) {
            if (v % 10 != 0) {
                v += 10;
            }
            t += v;
        } else if (m3 == 1) {
            t -= v;
        }
        if (lvl > 1) {
            w = 0;
        }
        w += t;
        base += w / 10;
    }
    if (base > mx) {
        base = mx;
    }
    if (base < mn) {
        base = mn;
    }
    return base;
}
