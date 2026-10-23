#include "types.h"

extern u32 func_0201eb88(s32 x);
extern s32 func_020b4e18(s32 o, s32 n);
extern s32 func_020b6140(s32 o, s32 n);

s32 func_020b8ee0(s32 a, s32 sel, s32 c, s32 d, s32 mn, s32 mx)
{
    s32 base;
    s32 w;
    u32 m3;
    s32 lvl;
    s32 q;
    s32 v;
    s32 t;

    m3 = func_0201eb88(0) % 3;
    base = func_020b4e18(a, sel);
    w = func_020b6140(a, c) * 10;
    lvl = func_020b4e18(a, 0xe);
    if (sel == 0x11) {
        if (lvl == 1) {
            q = 100;
        } else {
            q = func_020b6140(a, d);
        }
        if (func_0201eb88(0) % 100 < q) {
            if (lvl > 1) {
                w = 10;
            }
            base += w / 10;
        }
    } else {
        if (lvl == 1) {
            v = 0;
        } else {
            v = func_020b6140(a, d);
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
        t += w;
        base += t / 10;
    }
    if (base > mx) {
        base = mx;
    }
    if (base < mn) {
        base = mn;
    }
    return base;
}
