#include "types.h"
typedef struct {
    u8 entryIndex, entryKind, nodeLifetimeMode;
    u8 pad3;
    u8 pad4;
    u8 entryEnabled : 1;
    u8 commandSignalGateMode : 2;
    u8 pad5 : 5;
    u8 pad6[2];
    s32 startTick, endTick;
} EfxScheduledEntryTimingView;
typedef struct { u8 pad0; u8 transformSetupMode, transformIdCount, entryIndexLimit; u8 transformResourceIds[16]; EfxScheduledEntryTimingView *commandEntries[16]; } EfxPlaybackCommandResourceView;
typedef struct { EfxPlaybackCommandResourceView *commandResource; s16 commandSerial; u16 previousPlaybackTick; s32 playbackTimeFx12; s8 attachmentContextIndex; u8 sequenceSelectorTag, fe, ff; } EfxCommandPlaybackContextView;
typedef struct { u8 pad[0xc]; u32 commandSignalContextMask; } EfxCommandSignalMaskInstanceView;
extern EfxCommandPlaybackContextView *gEfxCurrentCommandContext;
extern EfxCommandPlaybackContextView **gEfxCurrentSequenceContext;
extern EfxCommandSignalMaskInstanceView *gEfxCurrentInstance;
extern s32 EfxCommand_ExecuteScheduledEntry(EfxScheduledEntryTimingView *, EfxCommandPlaybackContextView *);

#pragma opt_lifetimes off
#pragma opt_propagation off
s32 EfxCommand_AdvancePlayback(EfxCommandPlaybackContextView *command, s32 deltaFx12, s32 commandSlotIndex) {
    s32 sequenceCommandSlotIndex;
    s32 hasEntryActivity;
    EfxScheduledEntryTimingView *entry;
    s32 entryIndex;
    s32 retryPlaybackStep;
    s32 entryIndexLimit;
    EfxCommandPlaybackContextView *commandContext;
    commandContext = command;
    sequenceCommandSlotIndex = commandSlotIndex;
    gEfxCurrentCommandContext = commandContext;
    commandContext->playbackTimeFx12 += deltaFx12;
    entryIndexLimit = commandContext->commandResource->entryIndexLimit;
    hasEntryActivity = 0;
    retryPlaybackStep = hasEntryActivity;
    if (entryIndexLimit == 0) entryIndexLimit = 0x10;
    entryIndex = 1;
    goto c1;
b1:
    entry = commandContext->commandResource->commandEntries[entryIndex];
    if (entry == 0) goto n1;
    if (!entry->entryEnabled) goto n1;
    if (entry->entryKind != 2) goto n1;
    if (entry->endTick + 1 < (commandContext->playbackTimeFx12 >> 12)) goto n1;
    if (entry->startTick > (commandContext->playbackTimeFx12 >> 12)) { hasEntryActivity = 1; goto n1; }
    if (EfxCommand_ExecuteScheduledEntry(entry, commandContext) == 0) retryPlaybackStep = 1;
    hasEntryActivity = 1;
    if (gEfxCurrentSequenceContext[sequenceCommandSlotIndex] == 0) return 0;
n1:
    entryIndex++;
c1:
    if (entryIndex < entryIndexLimit) goto b1;
    if (retryPlaybackStep != 0) {
        commandContext->playbackTimeFx12 = commandContext->playbackTimeFx12 - deltaFx12;
        return 1;
    }
    entryIndex = 1;
    goto c2;
b2:
    entry = commandContext->commandResource->commandEntries[entryIndex];
    if (entry == 0) goto n2;
    if (!entry->entryEnabled) goto n2;
    if (entry->startTick > (commandContext->playbackTimeFx12 >> 12)) { hasEntryActivity = 1; goto n2; }
    if (entry->commandSignalGateMode == 1) {
        if (!(gEfxCurrentInstance->commandSignalContextMask & (1 << commandContext->attachmentContextIndex))) goto n2;
    }
    if (entry->entryKind != 1) goto n2;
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
