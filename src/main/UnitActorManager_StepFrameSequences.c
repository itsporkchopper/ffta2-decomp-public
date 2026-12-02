#include "unit_actor.h"

void UnitActorManager_StepFrameSequences(UnitActorFrameSequenceState *state)
{
    UnitActorFrameSequenceEntry *frameSequenceEntry = state->head;
    goto cond;
body:
    UnitActorManager_StepFrameSequenceEntry(state, frameSequenceEntry);
    frameSequenceEntry = frameSequenceEntry->next;
cond:
    if (frameSequenceEntry != 0) goto body;
}
