#include "types.h"

extern s32 FX_Div(s32, s32);
extern s64 FX_GetDivResultFx64c(void);
extern s32 FX_GetDivResult(void);

void MTX_PerspectiveW(s32 denominator, s32 numerator, s32 c, s32 d, s32 e, s32 f, s32 *out)
{
    s32 t;
    s64 v;
    s32 w;
    t = FX_Div(numerator, denominator);
    *(volatile u64 *)0x04000290 = (u64)0x1000 << 32;
    *(volatile u64 *)0x04000298 = (u64)(u32)(d - e);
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
    v = FX_GetDivResultFx64c();
    *(u64 *)0x04000290 = (u64)(u32)t << 32;
    *(u64 *)0x04000298 = (u64)(u32)c;
    if (f != 0x1000) {
        v = v * f / 0x1000;
    }
    out[10] = (s32)((v * (e + d) + 0x80000000LL) >> 32);
    {
        s32 d2 = 2 * d;
        w = (s32)(((s64)d2 * e + 0x800) >> 12);
    }
    out[14] = (s32)((v * w + 0x80000000LL) >> 32);
    out[0] = FX_GetDivResult();
}
