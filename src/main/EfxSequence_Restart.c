#include "efx_sequence_state.h"

extern struct { u8 pad[0x1ef]; u8 attachmentCount; u8 pad2[0xc]; s32 firstTimedCommandSerial; } *gEfxCurrentInstance;
extern void EfxCommand_NoopCleanup(void *);
extern void Mem_FreeAny(void *);
extern s32 Efx_GetInitialOrExternalInputValue(s32);

#pragma opt_lifetimes off
#pragma opt_propagation off
void EfxSequence_Restart(EfxSequenceContext *sequence)
{
    s32 i;
    s32 z;
    gEfxCurrentSequenceContext = sequence;
    sequence->previousPositionWhole = 0;
    sequence->positionFx12 = 0;
    sequence->nextAttachmentIndex = 0;
    gEfxCurrentInstance->firstTimedCommandSerial = 0;
    i = 0;
    z = i;
    goto c1;
b1:
    if (sequence->commandSlots[i] != 0) {
        EfxCommand_NoopCleanup(sequence->commandSlots[i]);
        Mem_FreeAny(sequence->commandSlots[i]);
        sequence->commandSlots[i] = (void *)z;
    }
    i++;
c1:
    if (i < 0x18) goto b1;
    if (sequence->descriptor->header.initialCommandIndex != 0 && sequence->descriptor->header.initialCommandTriggerTick == 0) {
        EfxSequence_StartUntaggedCommand(sequence, sequence->descriptor->commandResources[sequence->descriptor->header.initialCommandIndex], -1);
    }
    i = 0;
    goto c2;
b2:
    {
        EfxSequenceResourceDescriptor *sequenceResource = sequence->descriptor;
        u8 *timedCommandIndices = sequenceResource->header.timedCommandIndices;
        u32 commandResourceIndex = timedCommandIndices[i];
        if (commandResourceIndex != 0 && sequenceResource->header.timedCommandTriggerTicks[i] == 0) {
            EfxSequence_StartUntaggedCommand(sequence, sequenceResource->commandResources[commandResourceIndex], -1);
            if (i == 0) gEfxCurrentInstance->firstTimedCommandSerial = sequence->commandSerialCounter - 1;
        }
    }
    i++;
c2:
    if (i < 6) goto b2;
    if (sequence->attachmentPlaybackEnabled == 0) return;
    if (sequence->descriptor->header.firstAttachmentTriggerTick != 0) return;
    if (sequence->descriptor->header.attachmentCommandIndices[0] == 0) return;
    for (;;) {
        if (Efx_GetInitialOrExternalInputValue(sequence->nextAttachmentIndex) != -1) {
            EfxSequenceResourceDescriptor *sequenceResource = sequence->descriptor;
            EfxSequence_StartUntaggedCommand(sequence, sequenceResource->commandResources[sequenceResource->header.attachmentCommandIndices[0]], sequence->nextAttachmentIndex);
            sequence->nextAttachmentIndex++;
            return;
        }
        sequence->nextAttachmentIndex++;
        if (sequence->nextAttachmentIndex == gEfxCurrentInstance->attachmentCount) return;
    }
}
