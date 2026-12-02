#include "unit_actor.h"

typedef struct {
    u16 frameId;
    u16 holdFrames;
} UnitActorFrameSequenceFrame;

extern void SpriteFrame_DrawAtFullAlpha(u32, u32, s32, s32, s32, u32, u32, u32);
typedef struct N ListNode;
extern ListNode *List_Remove(ListNode *listHead, ListNode *node);

const UnitActorFrameSequenceFrame gUnitActorDefaultFrameSequence[] = {
    { 12, 5 },
    { 13, 5 },
    { 14, 5 },
    { 15, 5 },
    { 0xffff, 0 },
};

const UnitActorFrameSequenceFrame gUnitActorAlternateFrameSequence[] = {
    { 16, 5 },
    { 17, 5 },
    { 18, 5 },
    { 19, 5 },
    { 0xffff, 0 },
};

void UnitActorManager_DrawFrameSequenceEntry(UnitActorFrameSequenceState *state, UnitActorFrameSequenceEntry *entry)
{
    const UnitActorFrameSequenceFrame *sequenceFrames;
    if (entry->flags & UNIT_ACTOR_FRAME_SEQUENCE_ALTERNATE) sequenceFrames = gUnitActorAlternateFrameSequence; else sequenceFrames = gUnitActorDefaultFrameSequence;
    SpriteFrame_DrawAtFullAlpha((u32)state->frameRuntime, sequenceFrames[entry->drawFrameIndex].frameId, entry->projectedPosition.x, entry->projectedPosition.y, entry->projectedPosition.z, 1, 0, 0x16);
}

void UnitActorManager_DrawFrameSequences(UnitActorFrameSequenceState *state)
{
    UnitActorFrameSequenceEntry *entry = state->head;
    goto cond;
body:
    UnitActorManager_DrawFrameSequenceEntry(state, entry);
    entry = entry->next;
cond:
    if (entry != 0) goto body;
}

void UnitActorManager_StepFrameSequenceEntry(UnitActorFrameSequenceState *state, UnitActorFrameSequenceEntry *entry)
{
    const UnitActorFrameSequenceFrame *sequenceFrames;
    if (entry->flags & UNIT_ACTOR_FRAME_SEQUENCE_ALTERNATE) sequenceFrames = gUnitActorAlternateFrameSequence; else sequenceFrames = gUnitActorDefaultFrameSequence;
    if (entry->framesRemaining != 0) {
        entry->framesRemaining--;
        return;
    }
    entry->drawFrameIndex = entry->nextFrameIndex;
    entry->framesRemaining = sequenceFrames[entry->nextFrameIndex].holdFrames;
    if (sequenceFrames[entry->nextFrameIndex].frameId != 0xffff) {
        entry->nextFrameIndex++;
        return;
    }
    entry->flags = 0;
    state->head = (UnitActorFrameSequenceEntry *)List_Remove((ListNode *)state->head, (ListNode *)entry);
}
