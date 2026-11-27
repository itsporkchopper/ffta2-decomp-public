#include "types.h"
extern u16 *Battle_GetAiTargetTileIndexList(u32 o);
#pragma opt_strength_reduction off
s32 Battle_HasAiTargetTileIndex(u32 o, u32 v)
{
    u16 *t = Battle_GetAiTargetTileIndexList(o);
    s32 i = 0;
    goto cond;
body:
    if (v == t[i]) return 1;
    i++;
cond:
    if (i < ((volatile u16 *)t)[0x400]) goto body;
    return 0;
}