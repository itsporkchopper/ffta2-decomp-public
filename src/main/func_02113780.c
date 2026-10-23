#include "types.h"

extern s32 func_02094160(u32);
extern s32 func_020b4e18(s32, s32);
extern u32 func_02019f48(u32, u32);

u32 func_02113780(u32 a)
{
    s32 h = func_02094160(a & 0xff);
    s32 x = func_020b4e18(h, 0x1d);
    s32 y = func_020b4e18(h, 0x1e);
    return func_02019f48(x * 100, y);
}
