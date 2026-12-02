#ifndef EFX_SEQUENCE_STATE_H
#define EFX_SEQUENCE_STATE_H

#include "arm9_shift.h"
#include "efx_sequence_resource.h"

typedef struct EfxCommandContext {
    EfxCommandResource *resource;
    s16 serial;
    u16 previousPlaybackTick;
    s32 playbackTimeFx12;
    s8 attachmentContextIndex;
    u8 sequenceSelectorTag, attachmentTileX, attachmentTileY;
} EfxCommandContext;
SYSTEM_DATA_ASSERT_SIZE(EfxCommandContext, 0x10);

typedef struct EfxSequenceContext {
    EfxCommandContext *commandSlots[24];
    EfxSequenceResourceDescriptor *descriptor;
    s32 previousPositionWhole, positionFx12;
    s8 attachmentPlaybackEnabled : 1;
    s8 completionCommandStarted : 1;
    s8 unknownFlag2 : 1;
    s8 pad6c : 5;
    s8 nextAttachmentIndex, commandSerialCounter;
    u8 pad6f;
    s32 attachmentIntervalTicks, attachmentTickAccumulator;
} EfxSequenceContext;
SYSTEM_DATA_ASSERT_SIZE(EfxSequenceContext, 0x78);

typedef struct {
    EfxSequenceContext *sequences[16];
    s32 wholeUpdateAccumulator;
    s32 updateAccumulatorFx12;
} EfxSequenceSlots;
SYSTEM_DATA_ASSERT_SIZE(EfxSequenceSlots, 0x48);

extern EfxSequenceSlots *gEfxCurrentSequenceSlots;
extern EfxSequenceContext *gEfxCurrentSequenceContext;
extern EfxCommandContext *gEfxCurrentCommandContext;

#define Efx_AttachmentSignalBit(index) Arm9_LslOne(index)

void Efx_InitSequenceContexts(void);
void Efx_ClearSequenceContexts(void);
BOOL Efx_UpdateSequenceContexts(s32 deltaFx12);

void EfxSequence_Init(EfxSequenceContext *sequence, EfxSequenceResourceDescriptor *descriptor);

void EfxSequence_Restart(EfxSequenceContext *sequence);
BOOL EfxSequence_Update(EfxSequenceContext *sequence, s32 deltaFx12);
void EfxSequence_StartUntaggedCommand(EfxSequenceContext *sequence, EfxCommandResource *commandResource,
    s32 attachmentContextIndex);

void EfxCommand_Init(EfxCommandContext *command, EfxCommandResource *resource, s32 serial, s32 contextIndex);
s32 EfxCommand_StartPlayback(EfxCommandContext *command, s32 commandSlotIndex);
s32 EfxSequence_StartCommand(EfxSequenceContext *sequence, EfxCommandResource *resource,
    u8 sequenceSelectorTag, u8 attachmentTileX, u8 attachmentTileY);
s32 EfxSequence_IsTagActive(EfxSequenceContext *sequence, s32 sequenceSelectorTag);

s32 EfxCommand_AdvancePlayback(EfxCommandContext *command, s32 deltaFx12, s32 commandSlotIndex);
s32 EfxCommand_ExecuteScheduledEntry(EfxScheduledCommandEntry *entry, EfxCommandContext *command);
void EfxCommand_ActivateScheduledNode(EfxScheduledNodeEntryPrefix *entry, EfxCommandContext *command);
struct EfxNodeResource;
void EfxCommand_EnsureNodeTransformTree(EfxCommandContext *command, struct EfxNodeResource *nodeResource,
    u32 commandEntryId);

void EfxSequence_NoopCommandCleanup(void);
void EfxSequence_ClearCommands(EfxSequenceContext *sequence);
void EfxSequence_ReleaseCommandBySerial(EfxSequenceContext *sequence, s32 serial);
void EfxSequence_ReleaseCommandsExceptSerial(EfxSequenceContext *sequence, s32 serial);
void EfxSequence_ReleaseCommandsExceptEntry(EfxSequenceContext *sequence, EfxCommandContext *retainedCommand);
void EfxSequence_RequestReleaseOtherCommands(EfxSequenceContext *sequence, EfxCommandContext *retainedCommand,
    s32 fadeDurationTicks);

#endif
