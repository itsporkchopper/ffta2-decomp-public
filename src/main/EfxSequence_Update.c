#include "efx_transform_attachment.h"
#include "efx_sequence_state.h"
#pragma opt_common_subs off

typedef struct {
    u8 pad0[0x10];
    u8 attachmentBattleSlots[0x1df];
    u8 attachmentCount;
    u8 pad1f0[2];
    u16 pad1f2_0 : 10;
    u16 automaticCommandSchedulingSuppressed : 1;
    u16 pad1f2_11 : 5;
    u8 pad1f4[8];
    s32 firstTimedCommandSerial;
    u8 pad200[4];
    void (*attachmentSignalCallback)(u32, u32, u32, u32);
    u32 attachmentSignalArgument;
    u8 pad20c[0x18];
    u32 attachmentSignalMask;
} EfxSequenceUpdateInstanceAccessView;
extern EfxSequenceUpdateInstanceAccessView *gEfxCurrentInstance;
#include "efx_node.h"
extern s32 EfxNode_RequestTransformKeyRelease(s32, s32);
extern void EfxCommand_NoopCleanup(void *);
extern void Mem_FreeAny(void *);
extern s32 Efx_GetInitialOrExternalInputValue(s32);

#pragma opt_propagation off
#pragma opt_lifetimes off
BOOL EfxSequence_Update(EfxSequenceContext *sequence, s32 deltaFx12)
{
    s32 commandEntryIndex;
    s32 entryCount;
    s32 contextIndex;
    s32 i;
    EfxCommandContext *command;
    s32 serial;
    s32 playbackActivityFlags = 0;
    s32 positionWhole;
    gEfxCurrentSequenceContext = sequence;
    sequence->positionFx12 = (s32)(((u32)sequence->positionFx12 + (u32)deltaFx12) & 0x7fffffffu);
    positionWhole = sequence->positionFx12 >> 12;
    i = 0;
    goto c0;
b0:
    {
        command = sequence->commandSlots[i];
        if (command != 0) {
            serial = command->serial;
            contextIndex = command->attachmentContextIndex;
            if (EfxCommand_AdvancePlayback(command, deltaFx12, i) == 0) {
                if (EfxNode_RequestTransformKeyRelease(serial, (s8)contextIndex) == 0) {
                    entryCount = command->resource->header.entryLimit;
                    commandEntryIndex = 1;
                    goto ck;
bk:
                    {
                        EfxScheduledNodeEntryPrefix *transformEntry =
                            (EfxScheduledNodeEntryPrefix *)command->resource->entries[commandEntryIndex];
                        if (transformEntry != 0 && transformEntry->schedule.prefix.kind == 1) {
                            if (transformEntry->useEntryTransformKey == 1) {
                                EfxTransform_ReleaseByKeyAndContext(
                                    command->serial | (transformEntry->schedule.prefix.entryIndex << 8),
                                    command->attachmentContextIndex);
                            } else {
                                EfxTransform_ReleaseByKeyAndContext(serial, contextIndex);
                            }
                        }
                    }
                    commandEntryIndex++;
ck:
                    if (commandEntryIndex < entryCount) goto bk;
                }
                if (gEfxCurrentSequenceContext->commandSlots[i] != 0) {
                    EfxCommand_NoopCleanup(command);
                    Mem_FreeAny(command);
                    sequence->commandSlots[i] = 0;
                }
            } else {
                playbackActivityFlags |= 1;
            }
        }
    }
    i++;
c0:
    if (i < 0x18) goto b0;
    if (gEfxCurrentInstance->automaticCommandSchedulingSuppressed) goto finish;
    {
        EfxSequenceResourceDescriptor *descriptor = sequence->descriptor;
        if (descriptor->header.initialCommandIndex != 0 && descriptor->header.initialCommandTriggerTick > sequence->previousPositionWhole) {
            if (descriptor->header.initialCommandTriggerTick > positionWhole) {
                playbackActivityFlags |= 2;
            } else {
                EfxSequence_StartUntaggedCommand(sequence, descriptor->commandResources[descriptor->header.initialCommandIndex], -1);
                playbackActivityFlags |= 1;
            }
        }
    }
    i = 0;
    goto c1;
b1:
    {
        EfxSequenceResourceDescriptor *descriptor = sequence->descriptor;
        u8 *timedCommandIndexBytes = descriptor->header.timedCommandIndices;
        u32 commandResourceIndex = timedCommandIndexBytes[i];
        if (commandResourceIndex != 0 && descriptor->header.timedCommandTriggerTicks[i] > sequence->previousPositionWhole) {
            if (descriptor->header.timedCommandTriggerTicks[i] <= positionWhole) {
                EfxSequence_StartUntaggedCommand(sequence, descriptor->commandResources[commandResourceIndex], -1);
                if (i == 0) gEfxCurrentInstance->firstTimedCommandSerial = sequence->commandSerialCounter - 1;
                playbackActivityFlags |= 1;
            } else {
                playbackActivityFlags |= 2;
            }
        }
    }
    i++;
c1:
    if (i < 6) goto b1;
    if (sequence->completionCommandStarted) {
        i = 0;
        goto c2;
b2:
        if (sequence->commandSlots[i] != 0) goto finish;
        i++;
c2:
        if (i < 0x18) goto b2;
        return 0;
    }
    if (playbackActivityFlags != 0 || sequence->attachmentPlaybackEnabled) {
        if (playbackActivityFlags > 1 || sequence->descriptor->header.completionGate == 0 || sequence->nextAttachmentIndex != gEfxCurrentInstance->attachmentCount) goto b4c;
    }
L2:
    i = 0;
    goto c3;
b3:
    if (sequence->commandSlots[i] != 0) goto finish;
    i++;
c3:
    if (i < 0x18) goto b3;
    if (gEfxCurrentNodeContext->head != 0) goto finish;
    {
        EfxSequenceResourceDescriptor *descriptor = sequence->descriptor;
        if (descriptor->header.completionCommandIndex != 0) {
            EfxSequence_StartUntaggedCommand(sequence, descriptor->commandResources[descriptor->header.completionCommandIndex], -1);
            sequence->completionCommandStarted = 1;
            goto finish;
        }
        return 0;
    }
b4c:
    if (sequence->nextAttachmentIndex != 0) {
        sequence->attachmentTickAccumulator += deltaFx12 >> 12;
        if (sequence->attachmentTickAccumulator < sequence->attachmentIntervalTicks) goto finish;
        sequence->attachmentTickAccumulator -= sequence->attachmentIntervalTicks;
    } else {
        if (!sequence->attachmentPlaybackEnabled) goto finish;
        {
            EfxSequenceResourceDescriptor *descriptor = sequence->descriptor;
            if (descriptor->header.firstAttachmentTriggerTick <= sequence->previousPositionWhole) goto finish;
            if (descriptor->header.firstAttachmentTriggerTick > positionWhole) goto finish;
        }
    }
    if (sequence->descriptor->header.attachmentCommandIndices[0] == 0) goto finish;
    for (;;) {
        if (Efx_GetInitialOrExternalInputValue(sequence->nextAttachmentIndex) != -1) {
            s32 attachmentIndex = sequence->nextAttachmentIndex;
            s32 nextAttachmentIndex = attachmentIndex + 1;
            EfxSequenceUpdateInstanceAccessView *instance = gEfxCurrentInstance;
            u32 attachmentSignalMask;
            s32 attachmentSignalShift;
            u32 signaledBattleSlot;
            attachmentSignalShift = (u8)nextAttachmentIndex - 1;
            attachmentSignalMask = instance->attachmentSignalMask;
#ifdef __MWERKS__
            if (((attachmentSignalMask & Efx_AttachmentSignalBit(attachmentSignalShift)) >> attachmentSignalShift) != 0) {
#else
            if ((attachmentSignalMask & Efx_AttachmentSignalBit(attachmentSignalShift)) != 0) {
#endif
                s32 attachmentCount;
                void (*attachmentSignalCallback)(u32, u32, u32, u32) = instance->attachmentSignalCallback;
                if (attachmentSignalCallback != 0) {
                    attachmentCount = instance->attachmentCount;
                    signaledBattleSlot = instance->attachmentBattleSlots[attachmentIndex];
                    if (attachmentCount == 1 || attachmentIndex == attachmentCount - 1) {
                        attachmentSignalCallback((*(EfxSequenceUpdateInstanceAccessView *volatile *)&gEfxCurrentInstance)->attachmentSignalArgument, signaledBattleSlot, 0, attachmentCount - 1);
                    } else {
                        attachmentSignalCallback(instance->attachmentSignalArgument, signaledBattleSlot, instance->attachmentBattleSlots[nextAttachmentIndex], attachmentIndex);
                    }
                }
                sequence->attachmentTickAccumulator = sequence->attachmentTickAccumulator + (sequence->attachmentIntervalTicks - 0x28);
            } else {
                EfxSequence_StartUntaggedCommand(sequence, sequence->descriptor->commandResources[sequence->descriptor->header.attachmentCommandIndices[0]], attachmentIndex);
            }
            sequence->nextAttachmentIndex++;
            goto finish;
        }
        sequence->nextAttachmentIndex++;
        if (sequence->nextAttachmentIndex == gEfxCurrentInstance->attachmentCount) goto L2;
    }
finish:
    sequence->previousPositionWhole = positionWhole;
    return 1;
}
