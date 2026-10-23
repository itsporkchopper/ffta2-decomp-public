#include "types.h"
extern u32 func_020b5424(u32 o, s32 k);
extern s32 func_020455c4(u32 o, u32 a, u32 b, s32 c);
s32 func_020631c8(u32 o, s32 c)
{
    u32 x = (u8)func_020b5424(o, 0x2e);
    u32 y = (u8)func_020b5424(o, 0x2f);
    return func_020455c4(o, x, y, c);
}
