#include "types.h"
typedef struct { u8 p0[8]; u32 n; } S;
#pragma opt_strength_reduction off
void *func_0204926c(S *s)
{
    s32 i = 0;
    goto cond;
body:
    {
        u32 off = i * 0x18;
        if (*(u32 *)((u8 *)s + off + 0x24) == 0)
            return (u8 *)s + 0x10 + off;
        i++;
    }
cond:
    if (((volatile S *)s)->n != 0) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
