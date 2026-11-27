#include "types.h"
typedef struct {
    u8 entryIndex, entryKind, nodeLifetimeMode;
    u8 pad3;
    u8 pad4;
    u8 enabled : 1;
    u8 mode : 2;
    u8 pad5 : 5;
    u8 pad6[2];
    u32 startTick, endTick;
    u16 nodeResourceId, elementResourceId;
    u8 useEntryTransformKey : 1;
} EfxCommandPlaybackEntryView;
typedef struct { u8 pad0; u8 transformSetupMode, transformResourceCount, entryLimit; u8 transformResourceIds[16]; EfxCommandPlaybackEntryView *entries[16]; } EfxCommandPlaybackResourceView;
typedef struct { EfxCommandPlaybackResourceView *commandResource; s16 commandSerial; u16 previousPlaybackTick; u32 playbackTimeFx12; s8 attachmentIndex; u8 fd, fe, ff; } EfxCommandPlaybackState;
typedef struct { u8 pad[0xc]; u32 commandSignalContextMask; } EfxCommandSignalMaskInstanceView;
typedef struct { u8 pad[0x223]; } X;
extern EfxCommandPlaybackState *gEfxCurrentCommandContext;
extern EfxCommandPlaybackState **gEfxCurrentSequenceContext;
extern EfxCommandSignalMaskInstanceView *gEfxCurrentInstance;
extern X ***gEfxCurrentNodeResourceTableSlot;
extern s32 EfxTransform_Find(s32, s32);
extern void EfxTransform_Create(s32, s32, s32, s32, s32, s32);
extern void EfxCommand_ExecuteTimedEvents(EfxCommandPlaybackEntryView *, s32, s32, s32);
extern void EfxCommand_EnsureNodeTransformTree(EfxCommandPlaybackState *, X *, s32);
extern void EfxNode_ActivateFromResources(s32, s32, s32, s32, s32, s32, s32);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 EfxCommand_StartPlayback(EfxCommandPlaybackState *command, s32 commandSlotIndex) {
    s32 idx;
    X *x;
    EfxCommandPlaybackResourceView *commandResource;
    s32 i;
    EfxCommandPlaybackEntryView *commandEntry;
    s32 n;
    s32 z;
    s32 nodeCompoundKey;

    gEfxCurrentCommandContext = command;
    idx = commandSlotIndex;
    i = 0;
    command->previousPlaybackTick = i;
    command->playbackTimeFx12 = i;
    commandResource = command->commandResource;
    if (commandResource->transformSetupMode == 1) {
        n = command->commandSerial;
        x = (X *)i;
        goto c1;
    b1:
        if (EfxTransform_Find(n, commandResource->transformResourceIds[i]) == 0) {
            EfxTransform_Create(commandResource->transformResourceIds[i], (s32)x, n, command->attachmentIndex, command->fe, command->ff);
        }
        i++;
    c1:
        if (i < commandResource->transformResourceCount) goto b1;
    }
    n = command->commandResource->entryLimit;
    i = 1;
    if (n == 0) n = 0x10;
    x = (X *)&gEfxCurrentSequenceContext;
    goto c2;
b2:
    commandEntry = commandResource->entries[i];
    if (commandEntry != 0 && commandEntry->enabled && commandEntry->entryKind == 2) {
        EfxCommand_ExecuteTimedEvents(commandEntry, command->commandSerial, command->previousPlaybackTick, command->playbackTimeFx12);
        if ((*(EfxCommandPlaybackState ***)x)[idx] == 0) return 0;
    }
    i++;
c2:
    if (i < n) goto b2;
    z = 0;
    i = 1;
    idx = z;
    goto c3;
b3:
    commandEntry = command->commandResource->entries[i];
    if (commandEntry == 0) goto next;
    if (!commandEntry->enabled) goto next;
    if (commandEntry->mode == 1) {
        if (!(gEfxCurrentInstance->commandSignalContextMask & (1 << command->attachmentIndex))) goto next;
    }
    if (commandEntry->entryKind != 1) goto next;
    if (commandEntry->nodeResourceId == 0) goto next;
    x = (*gEfxCurrentNodeResourceTableSlot)[commandEntry->nodeResourceId];
    if (x == 0) goto next;
    if (commandResource->transformSetupMode == 0 && !commandEntry->useEntryTransformKey) EfxCommand_EnsureNodeTransformTree(command, x, 0);
    if (commandEntry->startTick != 0) goto next;
    if (!commandEntry->useEntryTransformKey) {
        nodeCompoundKey = command->commandSerial;
    } else {
        EfxCommand_EnsureNodeTransformTree(command, x, commandEntry->entryIndex);
        nodeCompoundKey = command->commandSerial | (commandEntry->entryIndex << 8);
    }
    if (commandEntry->nodeLifetimeMode == 0) {
        EfxNode_ActivateFromResources(commandEntry->nodeResourceId, commandEntry->elementResourceId, commandEntry->endTick - commandEntry->startTick, idx, nodeCompoundKey, commandEntry->entryIndex, idx);
    } else {
        EfxNode_ActivateFromResources(commandEntry->nodeResourceId, commandEntry->elementResourceId, z, z, nodeCompoundKey, commandEntry->entryIndex, z);
    }
next:
    i++;
c3:
    if (i < n) goto b3;
    return 1;
}
