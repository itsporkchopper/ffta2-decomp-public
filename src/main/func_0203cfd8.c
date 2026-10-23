#include "types.h"
typedef struct { u8 pad[0x10]; u32 f10; u8 pad2[0x14]; } E;
#pragma opt_strength_reduction off
E *func_0203cfd8(E *p)
{
    u32 i = 0;
    goto cond;
body:
    if (p[i].f10 == 0) return &p[i];
    i++;
cond:
    if (i < 0x64) goto body;
    return 0;
}
