#include "types.h"

typedef struct { void *head; u16 h4; s16 n; } A;

#pragma opt_strength_reduction off
void *Battle_FindAiAbilityUnitRecordInList(A *a, u32 h, s32 v)
{
    s32 i = 0;
    s32 o, w;
    goto cond;
body:
    o = i * 0x48;
    if (h == *(u16 *)((u8 *)a + o + 0x2c) && (w = *(s32 *)((u8 *)a + o + 0x18), w == v))
        return (u8 *)a + 8 + o;
    i++;
cond:
    if (i < ((volatile A *)a)->n) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
