#include "types.h"

#pragma opt_strength_reduction off
typedef struct { u8 pad[4]; s8 f4; s8 f5; s8 f6; u8 pad2[0x25]; } E;

s32 SaveMenu_FindSlotPayloadIndex(u8 *p, s32 v)
{
    s32 i;
    i = 0;
    goto c;
b:
    {
        E *e = &((E *)(p + 0x2c))[i];
        if (e->f4 != 0 && e->f5 == 0 && v == e->f6) return i;
    }
    i++;
c:
    if (i < 4) goto b;
    return -1;
}
