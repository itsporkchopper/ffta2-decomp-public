#include "types.h"

extern s32 Unit_GetProperty(s32 o, s32 n);
extern s32 func_020b81f0(u8 a, u8 b, s32 c);
extern void func_020b84ac(s32 a, u16 b, s32 c, s32 d);

void func_020b84c0(s32 a, s32 b)
{
    s32 x = Unit_GetProperty(a, 5);
    s32 y = Unit_GetProperty(a, 4);
    s32 r = func_020b81f0(x, y, b);
    func_020b84ac(a, r | 0xf000, b, 0);
}
