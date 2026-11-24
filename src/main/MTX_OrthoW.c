#include "types.h"

extern void FX_InvAsync(s32);
extern s64 FX_GetDivResultFx64c(void);

void MTX_OrthoW(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 *out)
{
    s64 r1, r2, r3;

    FX_InvAsync(d - c);
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    out[4] = 0;
    out[6] = 0;
    out[7] = 0;
    out[8] = 0;
    out[9] = 0;
    out[11] = 0;
    out[15] = g;
    r1 = FX_GetDivResultFx64c();
    *(volatile u64 *)0x04000290 = (u64)0x1000 << 32;
    *(volatile u64 *)0x04000298 = (u64)(u32)(a - b);
    if (g != 0x1000) {
        r1 = r1 * g / 0x1000;
    }
    out[0] = (s32)(((r1 << 13) + 0x80000000LL) >> 32);
    r2 = FX_GetDivResultFx64c();
    *(volatile u64 *)0x04000290 = (u64)0x1000 << 32;
    *(volatile u64 *)0x04000298 = (u64)(u32)(e - f);
    if (g != 0x1000) {
        r2 = r2 * g / 0x1000;
    }
    out[5] = (s32)(((r2 << 13) + 0x80000000LL) >> 32);
    r3 = FX_GetDivResultFx64c();
    if (g != 0x1000) {
        r3 = r3 * g / 0x1000;
    }
    out[10] = (s32)(((r3 << 13) + 0x80000000LL) >> 32);
    out[12] = (s32)((r1 * -(d + c) + 0x80000000LL) >> 32);
    out[13] = (s32)((r2 * -(a + b) + 0x80000000LL) >> 32);
    out[14] = (s32)((r3 * (f + e) + 0x80000000LL) >> 32);
}
