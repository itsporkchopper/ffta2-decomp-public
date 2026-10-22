#include "types.h"

typedef struct { u32 a, b, c; } S3;

extern s32 func_02002b60(s32, s32);
extern s64 func_02002ba4(void);
extern s32 func_02002bc8(void);

void func_0200280c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 *out)
{
    s32 t;
    s64 v;
    s32 w;
    t = func_02002b60(b, a);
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
    v = func_02002ba4();
    {
        S3 q;
        q.a = 0;
        q.b = t;
        q.c = c;
        *(S3 *)0x04000290 = q;
        *(volatile u32 *)0x0400029c = 0;
    }
    if (f != 0x1000) {
        v = v * f / 0x1000;
    }
    out[10] = (s32)((v * (e + d) + 0x80000000LL) >> 32);
    w = (s32)(((s64)(2 * d) * e + 0x800) >> 12);
    out[14] = (s32)((v * w + 0x80000000LL) >> 32);
    out[0] = func_02002bc8();
}
