#include "efx_sequence_state.h"

extern struct { u8 pad[0x1fc]; s32 firstTimedCommandSerial; } *gEfxCurrentInstance;
extern void MI_CpuFill8(void *, s32, s32);

void EfxSequence_Init(EfxSequenceContext *sequence, EfxSequenceResourceDescriptor *descriptor)
{
    EfxSequenceResourceHeader *header = &descriptor->header;
    s32 commandSlotIndex;
    MI_CpuFill8(sequence, 0, sizeof(*sequence));
    sequence->descriptor = descriptor;
    sequence->previousPositionWhole = 0;
    sequence->positionFx12 = 0;
    sequence->completionCommandStarted = 0;
    sequence->unknownFlag2 = 0;
    sequence->nextAttachmentIndex = 0;
    sequence->commandSerialCounter = 1;
    gEfxCurrentInstance->firstTimedCommandSerial = 0;
    sequence->attachmentPlaybackEnabled = 0;
    if (header->attachmentPlaybackRequested && header->attachmentCommandIndices[0] != 0) {
        sequence->attachmentPlaybackEnabled = 1;
    }
    if (header->useAttachmentIntervalEndTick) {
        sequence->attachmentIntervalTicks = header->attachmentIntervalEndTick - header->firstAttachmentTriggerTick;
    } else {
        sequence->attachmentIntervalTicks = header->firstAttachmentTriggerTick - header->timedCommandTriggerTicks[0];
    }
    if (sequence->attachmentIntervalTicks < 0) sequence->attachmentIntervalTicks = 0;
    sequence->attachmentTickAccumulator = 0;
    commandSlotIndex = 0;
    goto cond;
body:
    sequence->commandSlots[commandSlotIndex] = 0;
    commandSlotIndex++;
cond:
    if (commandSlotIndex < 0x18) goto body;
}
