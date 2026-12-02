#include "unit_actor.h"
#pragma opt_strength_reduction off
UnitActorFrameSequenceEntry *UnitActorManager_FindUnusedFrameSequenceSlot(UnitActorFrameSequenceEntry *frameSequences)
{
    u32 i = 0;
    goto cond;
body:
    if (!(frameSequences[i].flags & UNIT_ACTOR_FRAME_SEQUENCE_ACTIVE)) return &frameSequences[i];
    i++;
cond:
    if (i < UNIT_ACTOR_FRAME_SEQUENCE_COUNT) goto body;
    return 0;
}
