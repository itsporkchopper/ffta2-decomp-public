#include "efx_transform_attachment.h"
#include "efx_sequence_state.h"
#include "efx_timed_event.h"
typedef struct { u8 pad[0xc]; u32 commandSignalContextMask; } EfxCommandSignalMaskInstanceView;
#include "efx_node.h"
extern EfxCommandSignalMaskInstanceView *gEfxCurrentInstance;

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 EfxCommand_StartPlayback(EfxCommandContext *command, s32 commandSlotIndex) {
    s32 idx;
    EfxNodeResource *x;
    EfxCommandResource *commandResource;
    s32 i;
    EfxScheduledNodeEntryPrefix *commandEntry;
    s32 n;
    s32 z;
    s32 nodeCompoundKey;

    gEfxCurrentCommandContext = command;
    idx = commandSlotIndex;
    i = 0;
    command->previousPlaybackTick = i;
    command->playbackTimeFx12 = i;
    commandResource = command->resource;
    if (commandResource->header.transformSetupMode == 1) {
        n = command->serial;
        x = (EfxNodeResource *)i;
        goto c1;
    b1:
        if (EfxTransform_Find(n, commandResource->header.transformResourceIds[i]) == 0) {
            EfxTransform_Create(commandResource->header.transformResourceIds[i], (s32)x, n, command->attachmentContextIndex, command->attachmentTileX, command->attachmentTileY);
        }
        i++;
    c1:
        if (i < commandResource->header.transformResourceIdCount) goto b1;
    }
    n = command->resource->header.entryLimit;
    i = 1;
    if (n == 0) n = 0x10;
    x = (EfxNodeResource *)&gEfxCurrentSequenceContext;
    goto c2;
b2:
    commandEntry = (EfxScheduledNodeEntryPrefix *)commandResource->entries[i];
    if (commandEntry != 0 && commandEntry->schedule.enabled && commandEntry->schedule.prefix.kind == 2) {
#ifdef __MWERKS__
        EfxCommand_ExecuteTimedEvents((EfxTimedCommandEntry *)commandEntry, command->serial,
            command->previousPlaybackTick, command->playbackTimeFx12);
#else
        /* ARM9 StartPlayback keeps the address of the context pointer in r5. */
        EfxCommand_ExecuteTimedEvents((EfxTimedCommandEntry *)commandEntry, command->serial,
            command->previousPlaybackTick, command->playbackTimeFx12, (s32)&gEfxCurrentSequenceContext);
#endif
        if ((*(EfxSequenceContext **)x)->commandSlots[idx] == 0) return 0;
    }
    i++;
c2:
    if (i < n) goto b2;
    z = 0;
    i = 1;
    idx = z;
    goto c3;
b3:
    commandEntry = (EfxScheduledNodeEntryPrefix *)command->resource->entries[i];
    if (commandEntry == 0) goto next;
    if (!commandEntry->schedule.enabled) goto next;
    if (commandEntry->schedule.signalGateMode == 1) {
        if (!(gEfxCurrentInstance->commandSignalContextMask & Efx_AttachmentSignalBit(command->attachmentContextIndex))) goto next;
    }
    if (commandEntry->schedule.prefix.kind != 1) goto next;
    if (commandEntry->nodeResourceId == 0) goto next;
    x = gEfxCurrentNodeResourceTableSlot->resources[commandEntry->nodeResourceId];
    if (x == 0) goto next;
    if (commandResource->header.transformSetupMode == 0 && !commandEntry->useEntryTransformKey) {
        EfxCommand_EnsureNodeTransformTree(command, x, 0);
    }
    if (commandEntry->schedule.startTick != 0) goto next;
    if (!commandEntry->useEntryTransformKey) {
        nodeCompoundKey = command->serial;
    } else {
        EfxCommand_EnsureNodeTransformTree(command, x, commandEntry->schedule.prefix.entryIndex);
        nodeCompoundKey = command->serial | (commandEntry->schedule.prefix.entryIndex << 8);
    }
    if (commandEntry->schedule.nodeLifetimeMode == 0) {
        EfxNode_ActivateFromResources(commandEntry->nodeResourceId, commandEntry->elementResourceId,
            (s32)((u32)commandEntry->schedule.endTick - (u32)commandEntry->schedule.startTick),
            idx, nodeCompoundKey, commandEntry->schedule.prefix.entryIndex, 0);
    } else {
        EfxNode_ActivateFromResources(commandEntry->nodeResourceId, commandEntry->elementResourceId,
            z, z, nodeCompoundKey, commandEntry->schedule.prefix.entryIndex, 0);
    }
next:
    i++;
c3:
    if (i < n) goto b3;
    return 1;
}
