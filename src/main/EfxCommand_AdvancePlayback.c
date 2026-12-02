#include "types.h"
#include "efx_sequence_state.h"
typedef struct { u8 pad[0xc]; u32 commandSignalContextMask; } EfxCommandSignalMaskInstanceView;
extern EfxCommandSignalMaskInstanceView *gEfxCurrentInstance;

#pragma opt_lifetimes off
#pragma opt_propagation off
s32 EfxCommand_AdvancePlayback(EfxCommandContext *command, s32 deltaFx12, s32 commandSlotIndex) {
    s32 sequenceCommandSlotIndex;
    s32 hasEntryActivity;
    EfxScheduledCommandEntry *entry;
    s32 entryIndex;
    s32 retryPlaybackStep;
    s32 entryIndexLimit;
    EfxCommandContext *commandContext;
    commandContext = command;
    sequenceCommandSlotIndex = commandSlotIndex;
    gEfxCurrentCommandContext = commandContext;
    commandContext->playbackTimeFx12 = (s32)((u32)commandContext->playbackTimeFx12 + (u32)deltaFx12);
    entryIndexLimit = commandContext->resource->header.entryLimit;
    hasEntryActivity = 0;
    retryPlaybackStep = hasEntryActivity;
    if (entryIndexLimit == 0) entryIndexLimit = 0x10;
    entryIndex = 1;
    goto c1;
b1:
    entry = (EfxScheduledCommandEntry *)commandContext->resource->entries[entryIndex];
    if (entry == 0) goto n1;
    if (!entry->enabled) goto n1;
    if (entry->prefix.kind != 2) goto n1;
    if ((s32)((u32)entry->endTick + 1u) < (commandContext->playbackTimeFx12 >> 12)) goto n1;
    if (entry->startTick > (commandContext->playbackTimeFx12 >> 12)) { hasEntryActivity = 1; goto n1; }
    if (EfxCommand_ExecuteScheduledEntry(entry, commandContext) == 0) retryPlaybackStep = 1;
    hasEntryActivity = 1;
    if (gEfxCurrentSequenceContext->commandSlots[sequenceCommandSlotIndex] == 0) return 0;
n1:
    entryIndex++;
c1:
    if (entryIndex < entryIndexLimit) goto b1;
    if (retryPlaybackStep != 0) {
        commandContext->playbackTimeFx12 = (s32)((u32)commandContext->playbackTimeFx12 - (u32)deltaFx12);
        return 1;
    }
    entryIndex = 1;
    goto c2;
b2:
    entry = (EfxScheduledCommandEntry *)commandContext->resource->entries[entryIndex];
    if (entry == 0) goto n2;
    if (!entry->enabled) goto n2;
    if (entry->startTick > (commandContext->playbackTimeFx12 >> 12)) { hasEntryActivity = 1; goto n2; }
    if (entry->signalGateMode == 1) {
        if (!(gEfxCurrentInstance->commandSignalContextMask & Efx_AttachmentSignalBit(commandContext->attachmentContextIndex))) goto n2;
    }
    if (entry->prefix.kind != 1) goto n2;
    if (entry->startTick <= commandContext->previousPlaybackTick) goto n2;
    EfxCommand_ExecuteScheduledEntry(entry, commandContext);
    hasEntryActivity = 1;
n2:
    entryIndex++;
c2:
    if (entryIndex < entryIndexLimit) goto b2;
    commandContext->previousPlaybackTick = commandContext->playbackTimeFx12 >> 12;
    return hasEntryActivity == 0 ? 0 : (hasEntryActivity = 0, 1);
}
