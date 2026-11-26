#pragma opt_strength_reduction off
#include "types.h"

extern s32 NameEntry_IsBlankSlotCode(u32);

s32 NameEntry_HasNonBlankSlot(u8 *textSlots)
{
    s32 i = 0;
    goto cond;
body:
    if (NameEntry_IsBlankSlotCode(*(u8 *)(textSlots + i * 2 + 0x90)) == 0) return 1;
    i++;
cond:
    if (i < textSlots[0x85]) goto body;
    return 0;
}
