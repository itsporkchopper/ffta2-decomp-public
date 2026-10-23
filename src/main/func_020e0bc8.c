#include "types.h"
extern s32 func_020e0e70(u32, u32);
extern void func_020e0b90(s32);
void func_020e0bc8(u32 a)
{
    u8 i = 0;
    goto cond;
body:
    func_020e0b90(func_020e0e70(a, i));
    i++;
cond:
    if (i < 3) goto body;
}
