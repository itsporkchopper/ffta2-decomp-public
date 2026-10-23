#include "types.h"

extern u8 *func_020cb3bc(s32 a);
extern s32 func_02048b24(s32 a);
extern s32 func_020b5424(s32 a, s32 b);
extern s32 func_020ed764(s32 a, s32 b, u32 c, u32 d, u32 e, u32 f, u32 g, s32 h, s32 i);

s32 func_020ed62c(s32 a, s32 b, s32 c, s32 d)
{
    u8 *p = func_020cb3bc(c);
    u8 x, y, z, w;

    if (func_02048b24(c) == 0) return 0;
    x = (s8)func_020b5424(a, 0x2e);
    y = (s8)func_020b5424(a, 0x2f);
    z = (s8)func_020b5424(b, 0x2e);
    w = (s8)func_020b5424(b, 0x2f);
    return func_020ed764(a, b, x, y, z, w, p[5], d, 1);
}
