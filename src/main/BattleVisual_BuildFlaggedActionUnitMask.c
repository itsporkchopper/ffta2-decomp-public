#include "types.h"

typedef struct { u8 pad[0x1b]; u8 pad2 : 6; u8 f : 1; u8 pad3 : 1; } N;
extern N *Battle_GetPrimaryActionUnitList(u32 a);
extern N *Battle_GetNextActionUnitEntry(u32 a, N *b);

u32 BattleVisual_BuildFlaggedActionUnitMask(u32 list)
{
    u32 r = 0;
    u32 i = 0;
    N *n = Battle_GetPrimaryActionUnitList(list);
    goto cond;
    body:
    {
        if (n->f) r |= 1 << i;
        n = Battle_GetNextActionUnitEntry(list, n);
        i++;
    }
    cond:
    if (n != 0) goto body;
    return r;
}
