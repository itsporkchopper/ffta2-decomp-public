#include "types.h"
typedef struct { u8 pad[0x19]; u8 f19; u8 pad2[2]; } E;
#pragma opt_strength_reduction off
E *UnitActorManager_FindUnusedFrameSequenceSlot(E *a)
{
    u32 i = 0;
    goto cond;
body:
    if (!(a[i].f19 & 1)) return &a[i];
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
