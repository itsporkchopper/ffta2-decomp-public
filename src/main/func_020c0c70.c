#include "types.h"
typedef struct { u8 x, y; } Pr;
extern u32 *func_020bca88(void);
extern u32 func_020b4e18(u32 a, u32 b);
extern s32 func_02063414(u32 a, u32 b);
extern s32 func_0205d368(u8 *buf, u32 a, u32 b, u32 c);
static inline BOOL isz(u32 o, u32 n) { return func_020b4e18(o, n) == 0; }
static inline BOOL hasf(u32 o, u32 n, u32 m) { return (func_020b4e18(o, n) & m) != 0; }
#pragma opt_strength_reduction off
u32 func_020c0c70(u32 self, u32 a, u32 b, u32 c, u8 e)
{
    u8 buf[20];
    u32 *p = func_020bca88();
    s32 i;
    for (i = 0; i < 0x12; i++, p++) {
        s32 n, j;
        if (*p == 0) continue;
        if (isz(*p, 6)) continue;
        if (hasf(*p, 8, 0x20)) continue;
        if (func_02063414(self, *p) == 0) continue;
        if (self == *p) n = func_0205d368(buf, *p, c, e);
        else n = func_0205d368(buf, *p, 0xff, 0xff);
        j = 0;
        goto icond;
    ibody:
        if (a == buf[j * 2] && b == buf[j * 2 + 1]) return *p;
        j++;
    icond:
        if (j < n) goto ibody;
    }
    return 0;
}
