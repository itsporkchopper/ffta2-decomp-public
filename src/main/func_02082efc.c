#include "types.h"
typedef struct { u32 f0, f4; s32 f8; u32 pad[4]; } E;
#pragma opt_strength_reduction off
E *func_02082efc(E *e)
{
    u32 i = 0;
    goto cond;
body:
    {
        E *p = &e[i];
        if (p->f8 <= 0) return p;
    }
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}
