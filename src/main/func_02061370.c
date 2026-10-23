#include "types.h"

extern void func_02061190(s32 *out, s32 a, s32 b, s32 c);
extern s32 func_020635d0(s32 a, s32 b);
extern void func_02062f00(s32 a, s32 b, s32 c);
extern u8 *func_020b4e18(s32 a, s32 b);

void func_02061370(s32 x)
{
    s32 buf[18];
    s32 a, h;
    u8 *p;
    func_02061190(buf, 0, 0x12, 0);
    a = buf[0];
    if (func_020635d0(a, 4) != 0) {
        func_02062f00(a, 4, 0);
        func_02061190(buf, 0, 0x12, 0);
        a = buf[0];
    }
    if (a == x) return;
    h = *(s16 *)(func_020b4e18(a, 1) + 0x12);
    p = func_020b4e18(x, 1);
    if (h > 100) *(s16 *)(p + 0x12) = h + 10;
    else *(s16 *)(p + 0x12) = 0x6e;
}
