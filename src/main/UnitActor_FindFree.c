#include "types.h"
typedef struct { u8 pad[0xc]; u32 unit; u8 pad2[0xf8 - 0x10]; } UnitActorPoolSlot;
#pragma opt_strength_reduction off
UnitActorPoolSlot *UnitActor_FindFree(UnitActorPoolSlot *actorPool)
{
    u32 i = 0;
    goto cond;
body:
    if (actorPool[i].unit == 0) return &actorPool[i];
    i++;
cond:
    if (i < 0x12) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
