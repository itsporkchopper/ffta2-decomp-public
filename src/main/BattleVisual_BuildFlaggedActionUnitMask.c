#include "types.h"

typedef struct { u8 pad[0x1b]; u8 pad2 : 6; u8 f : 1; u8 pad3 : 1; } N;
extern N *func_0207b998(u32 a);
extern N *func_0207b9a0(u32 a, N *b);

u32 BattleVisual_BuildFlaggedActionUnitMask(u32 list)
{
    u32 r = 0;
    u32 i = 0;
    N *n = func_0207b998(list);
    goto cond;
    body:
    {
        if (n->f) r |= 1 << i;
        n = func_0207b9a0(list, n);
        i++;
    }
    cond:
    if (n != 0) goto body;
    return r;
}
