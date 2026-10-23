#include "types.h"

extern void func_020566b0(s32 h, u32 v);
extern void func_0205668c(s32 h, u32 v);

void func_020e5fac(u8 *o, u32 v, s32 flag)
{
    s32 h;
    if (o == 0) return;
    if (o[0x80] != 0x81) return;
    h = *(s32 *)(o + 0x100);
    if (h == -1) return;
    if (flag != 0) func_020566b0(h, v & 0xff);
    else func_0205668c(h, v & 0xff);
}
