#include "types.h"
extern u8 func_020ef40c(void);
extern u8 func_020ef4b4(u32, u32);
u8 func_020ef4c8(u32 a, u32 b)
{
    u32 v = func_020ef40c();
    u32 r = func_020ef4b4(a, b) + 0xf0 - v;
    if (r >= 0xf0) r -= 0xf0;
    return r;
}
