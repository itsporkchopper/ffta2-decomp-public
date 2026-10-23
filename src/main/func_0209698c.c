#include "types.h"

extern u32 func_02096a58(s32 c);
extern s32 func_020ba268(u32 a, u32 b);
extern s32 func_020901dc(u32 a, u32 b);
extern u32 func_02090298(u32 a, u32 b);

s32 func_0209698c(s32 c, u8 *a, u8 *b)
{
    //D0
    s32 v;
    s32 t;
    u8 lo;
    u8 hi;
    u32 f;
    //D1

    if (c < 4) {
        c = 4;
    } else if (c > 7) {
        c = 7;
    }
    v = (u16)func_02096a58(c);
    t = v >> 8;
    lo = v;
    if (a != 0) {
        *a = lo;
    }
    hi = t;
    if (b != 0) {
        *b = hi;
    }
    if (lo == 0xff || hi == 0xff) {
        return 0;
    }
    if (func_020ba268(lo, hi) != 0) {
        return 0;
    }
    if (func_020901dc(lo, hi) == 0) {
        return 0;
    }
    f = func_02090298(lo, hi);
    if ((f & 8) != 0 || (f & 4) != 0 || (f & 2) != 0 || (f & 0x200) != 0) {
        return 0;
    }
    return 1;
}
