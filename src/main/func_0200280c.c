#include "types.h"

extern s32 func_02002b60(s32, s32);
extern s64 func_02002ba4(void);
extern s32 func_02002bc8(void);

void func_0200280c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 *out)
{
    s32 t;
    s64 v;
    s64 lim = 0;
    t = func_02002b60(b, a);
    *(volatile u32 *)0x04000290 = 0;
    *(volatile u32 *)0x04000294 = 0x1000;
    *(volatile u32 *)0x04000298 = d - e;
    *(volatile u32 *)0x0400029c = 0;
    if (f != 0x1000) {
        t = t * f / 4096;
    }
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
    out[5] = t;
    out[6] = 0;
    out[7] = 0;
    out[8] = 0;
    out[9] = 0;
    out[11] = -f;
    out[12] = 0;
    out[13] = 0;
    out[15] = 0;
    v = func_02002ba4();
    *(volatile u32 *)0x04000290 = 0;
    *(volatile u32 *)0x04000294 = t;
    *(volatile u32 *)0x04000298 = c;
    *(volatile u32 *)0x0400029c = 0;
    if (f != 0x1000) {
        v = v * f / 0x1000;
    }
    out[10] = (s32)((v * (e + d) + 0x80000000LL) >> 32);
    out[14] = (s32)((v * ((s64)(2 * d) * e >> 12) + 0x80000000LL) >> 32);
    out[0] = func_02002bc8();
}
