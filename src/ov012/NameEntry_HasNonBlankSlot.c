#pragma opt_strength_reduction off
#include "types.h"

extern s32 func_0204b47c(u32);

s32 NameEntry_HasNonBlankSlot(u8 *o)
{
    s32 i = 0;
    goto cond;
body:
    if (func_0204b47c(*(u8 *)(o + i * 2 + 0x90)) == 0) return 1;
    i++;
cond:
    if (i < o[0x85]) goto body;
    return 0;
}
