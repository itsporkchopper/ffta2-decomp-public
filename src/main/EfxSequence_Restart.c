#include "types.h"

typedef struct {
    u8 pad0;
    u8 initialCommandIndex;
    u8 timedCommandIndices[6];
    u8 completionCommandIndex;
    u8 attachmentCommandIndex;
    u8 pad[0xe];
    s16 initialCommandTriggerTick;
    s16 timedCommandTriggerTicks[6];
    s16 firstAttachmentTriggerTick;
    u8 pad28[4];
    void *commandResources[16];
} EfxSequenceRestartResourceView;
typedef struct {
    void *commands[0x18];
    EfxSequenceRestartResourceView *sequenceResource;
    s32 previousPositionWhole;
    s32 positionFx12;
    s8 attachmentPlaybackEnabled : 1;
    s8 completionCommandStarted : 1;
    s8 b2 : 1;
    s8 pad6c : 5;
    s8 nextAttachmentIndex;
    s8 commandSerialCounter;
} EfxSequenceRestartStatePrefixView;
extern EfxSequenceRestartStatePrefixView *gEfxCurrentSequenceContext;
extern struct { u8 pad[0x1ef]; u8 attachmentCount; u8 pad2[0xc]; s32 firstTimedCommandSerial; } *gEfxCurrentInstance;
extern void EfxCommand_NoopCleanup(void *);
extern void Mem_FreeAny(void *);
extern void EfxSequence_StartUntaggedCommand(EfxSequenceRestartStatePrefixView *, void *, s32);
extern s32 Efx_GetInitialOrExternalInputValue(s32);

#pragma opt_lifetimes off
#pragma opt_propagation off
void EfxSequence_Restart(EfxSequenceRestartStatePrefixView *sequence)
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
    if (sequence->commands[i] != 0) {
        EfxCommand_NoopCleanup(sequence->commands[i]);
        Mem_FreeAny(sequence->commands[i]);
        sequence->commands[i] = (void *)z;
    }
    i++;
c1:
    if (i < 0x18) goto b1;
    if (sequence->sequenceResource->initialCommandIndex != 0 && sequence->sequenceResource->initialCommandTriggerTick == 0) {
        EfxSequence_StartUntaggedCommand(sequence, sequence->sequenceResource->commandResources[sequence->sequenceResource->initialCommandIndex], -1);
    }
    i = 0;
    goto c2;
b2:
    {
        EfxSequenceRestartResourceView *sequenceResource = sequence->sequenceResource;
        u8 *timedCommandIndices = sequenceResource->timedCommandIndices;
        u32 commandResourceIndex = timedCommandIndices[i];
        if (commandResourceIndex != 0 && sequenceResource->timedCommandTriggerTicks[i] == 0) {
            EfxSequence_StartUntaggedCommand(sequence, sequenceResource->commandResources[commandResourceIndex], -1);
            if (i == 0) gEfxCurrentInstance->firstTimedCommandSerial = sequence->commandSerialCounter - 1;
        }
    }
    i++;
c2:
    if (i < 6) goto b2;
    if (sequence->attachmentPlaybackEnabled == 0) return;
    if (sequence->sequenceResource->firstAttachmentTriggerTick != 0) return;
    if (sequence->sequenceResource->attachmentCommandIndex == 0) return;
    for (;;) {
        if (Efx_GetInitialOrExternalInputValue(sequence->nextAttachmentIndex) != -1) {
            EfxSequenceRestartResourceView *sequenceResource = sequence->sequenceResource;
            EfxSequence_StartUntaggedCommand(sequence, sequenceResource->commandResources[sequenceResource->attachmentCommandIndex], sequence->nextAttachmentIndex);
            sequence->nextAttachmentIndex++;
            return;
        }
        sequence->nextAttachmentIndex++;
        if (sequence->nextAttachmentIndex == gEfxCurrentInstance->attachmentCount) return;
    }
}
