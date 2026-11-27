#include "types.h"

typedef struct {
    u8 commandSlotStorage[0x60];
    void *sequenceResource;
    s32 previousPositionWhole;
    s32 positionFx12;
    s8 attachmentPlaybackEnabled : 1;
    s8 completionCommandStarted : 1;
    s8 b2 : 1;
    s8 pad6c : 5;
    u8 nextAttachmentIndex;
    u8 commandSerialCounter;
    u8 pad6f;
    s32 attachmentIntervalTicks;
    s32 attachmentTickAccumulator;
} EfxSequenceInitializationStateView;
typedef struct {
    u8 pad[9];
    u8 attachmentCommandIndex;
    u8 pad2[0xc];
    u8 attachmentPlaybackRequested : 1;
    u8 useAttachmentIntervalEndTick : 1;
    u8 pad3[3];
    s16 firstTimedCommandTriggerTick;
    u8 pad4[0xa];
    s16 firstAttachmentTriggerTick;
    u8 pad5[2];
    s16 attachmentIntervalEndTick;
} EfxSequenceInitializationResourceView;
extern struct { u8 pad[0x1fc]; s32 firstTimedCommandSerial; } *gEfxCurrentInstance;
extern void MI_CpuFill8(void *, s32, s32);

void EfxSequence_Init(EfxSequenceInitializationStateView *sequence, EfxSequenceInitializationResourceView *sequenceResource)
{
    s32 commandSlotIndex;
    MI_CpuFill8(sequence, 0, 0x78);
    sequence->sequenceResource = sequenceResource;
    sequence->previousPositionWhole = 0;
    sequence->positionFx12 = 0;
    sequence->completionCommandStarted = 0;
    sequence->b2 = 0;
    sequence->nextAttachmentIndex = 0;
    sequence->commandSerialCounter = 1;
    gEfxCurrentInstance->firstTimedCommandSerial = 0;
    sequence->attachmentPlaybackEnabled = 0;
    if (sequenceResource->attachmentPlaybackRequested && sequenceResource->attachmentCommandIndex != 0) sequence->attachmentPlaybackEnabled = 1;
    if (sequenceResource->useAttachmentIntervalEndTick) {
        sequence->attachmentIntervalTicks = sequenceResource->attachmentIntervalEndTick - sequenceResource->firstAttachmentTriggerTick;
    } else {
        sequence->attachmentIntervalTicks = sequenceResource->firstAttachmentTriggerTick - sequenceResource->firstTimedCommandTriggerTick;
    }
    if (sequence->attachmentIntervalTicks < 0) sequence->attachmentIntervalTicks = 0;
    sequence->attachmentTickAccumulator = 0;
    commandSlotIndex = 0;
    goto cond;
body:
    ((s32 *)sequence)[commandSlotIndex] = 0;
    commandSlotIndex++;
cond:
    if (commandSlotIndex < 0x18) goto body;
}
