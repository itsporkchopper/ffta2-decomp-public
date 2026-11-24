#include "types.h"
typedef struct { u8 pad[8]; s32 used; u8 pad2[0x2c]; } E;
#pragma opt_strength_reduction off
E *DropItemRenderer_FindFreeInstance(E *e)
{
    u32 i = 0;
    goto cond;
body:
    if (e[i].used == 0) return &e[i];
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
