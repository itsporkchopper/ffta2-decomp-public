#include "efx_node.h"
#include "efx_sequence_state.h"


void EfxCommand_ActivateScheduledNode(EfxScheduledNodeEntryPrefix *commandEntry, EfxCommandContext *command)
{
    s32 nodeCompoundKey;
    if (commandEntry->nodeResourceId == 0) return;
    if (commandEntry->schedule.startTick > (command->playbackTimeFx12 >> 12)) return;
    if (commandEntry->useEntryTransformKey == 0) {
        nodeCompoundKey = command->serial;
    } else {
        nodeCompoundKey = command->serial | (commandEntry->schedule.prefix.entryIndex << 8);
        EfxCommand_EnsureNodeTransformTree(command,
            gEfxCurrentNodeResourceTableSlot->resources[commandEntry->nodeResourceId], commandEntry->schedule.prefix.entryIndex);
    }
    if (commandEntry->schedule.nodeLifetimeMode == 0) {
        EfxNode_ActivateFromResources(commandEntry->nodeResourceId, commandEntry->elementResourceId,
            (s32)((u32)commandEntry->schedule.endTick - (u32)commandEntry->schedule.startTick),
            (s32)((u32)command->playbackTimeFx12 - ((u32)commandEntry->schedule.startTick << 12)),
            nodeCompoundKey, commandEntry->schedule.prefix.entryIndex, 0);
    } else {
        EfxNode_ActivateFromResources(commandEntry->nodeResourceId, commandEntry->elementResourceId, 0,
            (s32)((u32)command->playbackTimeFx12 - ((u32)commandEntry->schedule.startTick << 12)),
            nodeCompoundKey, commandEntry->schedule.prefix.entryIndex, 0);
    }
}
