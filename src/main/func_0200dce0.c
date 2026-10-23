#include "types.h"

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);

u32 func_0200dce0(s16 *out, u16 a, u16 b, u16 sx1, u16 sy1, u16 x2, u16 y2, u16 sx2, u16 sy2)
{
    u32 s;
    s32 q, r;
    s32 dy, by;
    if (a >= 0x1000 || b >= 0x1000 || x2 >= 0x1000 || y2 >= 0x1000) {
        return 1;
    }
    if (sx1 >= 0x100 || sx2 >= 0x100 || sy1 >= 0xc0 || sy2 >= 0xc0) {
        return 1;
    }
    if (sx1 == sx2 || sy1 == sy2 || a == x2 || b == y2) {
        return 1;
    }
    s = func_02008b2c();
    *(vu16 *)0x4000280 = 0;
    *(vu32 *)0x4000290 = (a - x2) << 8;
    *(vu32 *)0x4000298 = sx1 - sx2;
    *(vu32 *)0x400029c = 0;
    by = b - y2;
    dy = sy1 - sy2;
    while (*(vu16 *)0x4000280 & 0x8000) {
    }
    q = *(vu32 *)0x40002a0;
    *(vu16 *)0x4000280 = 0;
    *(vu32 *)0x4000290 = by << 8;
    *(vu32 *)0x4000298 = dy;
    *(vu32 *)0x400029c = 0;
    if (q >= 0x8000 || q < -0x8000) {
        func_02008b40(s);
        return 1;
    }
    out[2] = q;
    r = (((a + x2) << 8) - out[2] * (sx1 + sx2));
    r = (r << 9) >> 16;
    if (r >= 0x8000 || r < -0x8000) {
        func_02008b40(s);
        return 1;
    }
    out[0] = r;
    while (*(vu16 *)0x4000280 & 0x8000) {
    }
    q = *(vu32 *)0x40002a0;
    func_02008b40(s);
    if (q >= 0x8000 || q < -0x8000) {
        return 1;
    }
    out[3] = q;
    r = (((b + y2) << 8) - out[3] * (sy1 + sy2));
    r = (r << 9) >> 16;
    if (r >= 0x8000 || r < -0x8000) {
        return 1;
    }
    out[1] = r;
    return 0;
}
