#include "types.h"
typedef struct { u8 pad[0xc]; u32 f; u8 pad2[0xf8 - 0x10]; } E;
#pragma opt_strength_reduction off
E *UnitActor_FindFree(E *e)
{
    u32 i = 0;
    goto cond;
body:
    if (e[i].f == 0) return &e[i];
    i++;
cond:
    if (i < 0x12) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
