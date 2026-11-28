#include "types.h"
#pragma opt_common_subs off

typedef struct {
    u8 resourceIndex;
    u8 initialCommandIndex;
    u8 timedCommandIndices[6];
    u8 completionCommandIndex;
    u8 attachmentCommandIndex;
    u8 selectorCommandIndices[0xb];
    u8 allowCompletionAfterAttachments;
    u8 pad16[2];
    s16 initialCommandTriggerTick;
    s16 timedCommandTriggerTicks[6];
    s16 firstAttachmentTriggerTick;
    u8 pad28[4];
    void *commandResources[16];
} EfxSequenceUpdateDescriptorView;
typedef struct {
    void *commands[0x18];
    EfxSequenceUpdateDescriptorView *descriptor;
    s32 previousPositionWhole;
    s32 positionFx12;
    s8 attachmentPlaybackEnabled : 1;
    s8 completionCommandIssued : 1;
    s8 b2 : 1;
    s8 pad6c : 5;
    s8 nextAttachmentIndex;
    s8 serialCounter;
    u8 pad6f;
    s32 attachmentIntervalTicks;
    s32 attachmentTickAccumulator;
} EfxSequenceUpdateStateView;
typedef struct {
    u8 pad0[0x14];
    u8 useEntryIdInTransformKey : 1;
    u8 pad1[0x13];
} EfxSequenceTransformReleaseEntryPrefixView;
typedef struct {
    u8 pad0[3];
    u8 commandEntryCount;
    u8 pad4[0x10];
    EfxSequenceTransformReleaseEntryPrefixView *commandEntries[1];
} EfxSequenceCommandResourcePrefixView;
typedef struct {
    EfxSequenceCommandResourcePrefixView *descriptor;
    s16 serial;
    u8 pad6[6];
    s8 contextIndex;
} EfxSequenceCommandContextPrefixView;
typedef struct {
    u8 pad0[0x10];
    u8 f10[0x1df];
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
extern EfxSequenceUpdateStateView *gEfxCurrentSequenceContext;
extern EfxSequenceUpdateInstanceAccessView *gEfxCurrentInstance;
extern struct { u32 f0; u32 activeNodeHeadAddress; } *gEfxCurrentNodeContext;
extern s32 EfxCommand_AdvancePlayback(void *, s32, s32);
extern s32 EfxNode_RequestTransformKeyRelease(s32, s32);
extern void EfxTransform_ReleaseByKeyAndContext(s32, s32);
extern void EfxCommand_NoopCleanup(void *);
extern void Mem_FreeAny(void *);
extern void EfxSequence_StartUntaggedCommand(EfxSequenceUpdateStateView *, void *, s32);
extern s32 Efx_GetInitialOrExternalInputValue(s32);

#pragma opt_propagation off
#pragma opt_lifetimes off
s32 EfxSequence_Update(EfxSequenceUpdateStateView *sequence, s32 deltaFx12)
{
    s32 commandEntryIndex;
    s32 entryCount;
    s32 contextIndex;
    s32 i;
    EfxSequenceCommandContextPrefixView *command;
    s32 serial;
    s32 playbackActivityFlags = 0;
    s32 positionWhole;
    gEfxCurrentSequenceContext = sequence;
    sequence->positionFx12 = (sequence->positionFx12 + deltaFx12) & 0x7fffffff;
    positionWhole = sequence->positionFx12 >> 12;
    i = 0;
    goto c0;
b0:
    {
        command = sequence->commands[i];
        if (command != 0) {
            serial = command->serial;
            contextIndex = command->contextIndex;
            if (EfxCommand_AdvancePlayback(command, deltaFx12, i) == 0) {
                if (EfxNode_RequestTransformKeyRelease(serial, (s8)contextIndex) == 0) {
                    entryCount = command->descriptor->commandEntryCount;
                    commandEntryIndex = 1;
                    goto ck;
bk:
                    {
                        EfxSequenceTransformReleaseEntryPrefixView *transformEntry = command->descriptor->commandEntries[commandEntryIndex];
                        if (transformEntry != 0 && ((u8 *)transformEntry)[1] == 1) {
                            if (transformEntry->useEntryIdInTransformKey == 1) {
                                EfxTransform_ReleaseByKeyAndContext(command->serial | (((u8 *)transformEntry)[0] << 8), command->contextIndex);
                            } else {
                                EfxTransform_ReleaseByKeyAndContext(serial, contextIndex);
                            }
                        }
                    }
                    commandEntryIndex++;
ck:
                    if (commandEntryIndex < entryCount) goto bk;
                }
                if (((void **)gEfxCurrentSequenceContext)[i] != 0) {
                    EfxCommand_NoopCleanup(command);
                    Mem_FreeAny(command);
                    sequence->commands[i] = 0;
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
        EfxSequenceUpdateDescriptorView *descriptor = sequence->descriptor;
        if (descriptor->initialCommandIndex != 0 && descriptor->initialCommandTriggerTick > sequence->previousPositionWhole) {
            if (descriptor->initialCommandTriggerTick > positionWhole) {
                playbackActivityFlags |= 2;
            } else {
                EfxSequence_StartUntaggedCommand(sequence, descriptor->commandResources[descriptor->initialCommandIndex], -1);
                playbackActivityFlags |= 1;
            }
        }
    }
    i = 0;
    goto c1;
b1:
    {
        EfxSequenceUpdateDescriptorView *descriptor = sequence->descriptor;
        u8 *timedCommandIndexBytes = (u8 *)descriptor + 2;
        u32 commandResourceIndex = timedCommandIndexBytes[i];
        if (commandResourceIndex != 0 && descriptor->timedCommandTriggerTicks[i] > sequence->previousPositionWhole) {
            if (descriptor->timedCommandTriggerTicks[i] <= positionWhole) {
                EfxSequence_StartUntaggedCommand(sequence, descriptor->commandResources[commandResourceIndex], -1);
                if (i == 0) gEfxCurrentInstance->firstTimedCommandSerial = sequence->serialCounter - 1;
                playbackActivityFlags |= 1;
            } else {
                playbackActivityFlags |= 2;
            }
        }
    }
    i++;
c1:
    if (i < 6) goto b1;
    if (sequence->completionCommandIssued) {
        i = 0;
        goto c2;
b2:
        if (sequence->commands[i] != 0) goto finish;
        i++;
c2:
        if (i < 0x18) goto b2;
        return 0;
    }
    if (playbackActivityFlags != 0 || sequence->attachmentPlaybackEnabled) {
        if (playbackActivityFlags > 1 || sequence->descriptor->allowCompletionAfterAttachments == 0 || sequence->nextAttachmentIndex != gEfxCurrentInstance->attachmentCount) goto b4c;
    }
L2:
    i = 0;
    goto c3;
b3:
    if (sequence->commands[i] != 0) goto finish;
    i++;
c3:
    if (i < 0x18) goto b3;
    if (gEfxCurrentNodeContext->activeNodeHeadAddress != 0) goto finish;
    {
        EfxSequenceUpdateDescriptorView *descriptor = sequence->descriptor;
        if (descriptor->completionCommandIndex != 0) {
            EfxSequence_StartUntaggedCommand(sequence, descriptor->commandResources[descriptor->completionCommandIndex], -1);
            sequence->completionCommandIssued = 1;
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
            EfxSequenceUpdateDescriptorView *descriptor = sequence->descriptor;
            if (descriptor->firstAttachmentTriggerTick <= sequence->previousPositionWhole) goto finish;
            if (descriptor->firstAttachmentTriggerTick > positionWhole) goto finish;
        }
    }
    if (sequence->descriptor->attachmentCommandIndex == 0) goto finish;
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
            /* mwcc emits ARM register shifts: counts32..255 (including low-byte255) test zero. */
            if (((attachmentSignalMask & (1 << attachmentSignalShift)) >> attachmentSignalShift) != 0) {
                s32 attachmentCount;
                void (*attachmentSignalCallback)(u32, u32, u32, u32) = instance->attachmentSignalCallback;
                if (attachmentSignalCallback != 0) {
                    attachmentCount = instance->attachmentCount;
                    signaledBattleSlot = instance->f10[attachmentIndex];
                    if (attachmentCount == 1 || attachmentIndex == attachmentCount - 1) {
                        attachmentSignalCallback((*(EfxSequenceUpdateInstanceAccessView *volatile *)&gEfxCurrentInstance)->attachmentSignalArgument, signaledBattleSlot, 0, attachmentCount - 1);
                    } else {
                        attachmentSignalCallback(instance->attachmentSignalArgument, signaledBattleSlot, instance->f10[nextAttachmentIndex], attachmentIndex);
                    }
                }
                sequence->attachmentTickAccumulator = sequence->attachmentTickAccumulator + (sequence->attachmentIntervalTicks - 0x28);
            } else {
                EfxSequence_StartUntaggedCommand(sequence, sequence->descriptor->commandResources[sequence->descriptor->attachmentCommandIndex], attachmentIndex);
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
