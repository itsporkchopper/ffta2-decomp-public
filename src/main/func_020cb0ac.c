#include "types.h"
extern u32 *func_020caed0(s32 n);
u32 *func_020cb0ac(s32 i)
{
    u32 *t = func_020caed0(6);
    if (t == 0) return 0;
    if (i < 0x336) i = 0x336;
    else if (i > 0x336 + 0x1c) i = 0x336 + 0x1c;
    return &t[i - 0x336];
}
