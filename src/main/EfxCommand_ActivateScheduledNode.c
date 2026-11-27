#include "types.h"

typedef struct {
    u8 commandEntryId;
    u8 pad1;
    u8 nodeLifetimeMode;
    u8 pad3;
    u8 pad4[4];
    s32 startTick;
    s32 endTick;
    u16 nodeResourceId;
    u16 elementResourceId;
    u8 useEntryTransformKey : 1;
} EfxScheduledNodeActivationEntryView;
typedef struct { u8 pad[4]; s16 commandSerial; u8 pad2[2]; s32 playbackTimeFx12; } EfxScheduledNodePlaybackContextPrefix;
extern struct { u32 **resourcePointers; } *gEfxCurrentNodeResourceTableSlot;
extern void EfxCommand_EnsureNodeTransformTree(void *, u32, s32);
extern void EfxNode_ActivateFromResources(u32, u32, s32, s32, s32, s32, s32);

void EfxCommand_ActivateScheduledNode(EfxScheduledNodeActivationEntryView *commandEntry, EfxScheduledNodePlaybackContextPrefix *command)
{
    s32 nodeCompoundKey;
    if (commandEntry->nodeResourceId == 0) return;
    if (commandEntry->startTick > (command->playbackTimeFx12 >> 12)) return;
    if (commandEntry->useEntryTransformKey == 0) {
        nodeCompoundKey = command->commandSerial;
    } else {
        nodeCompoundKey = command->commandSerial | (commandEntry->commandEntryId << 8);
        EfxCommand_EnsureNodeTransformTree(command, (*(u32 **)gEfxCurrentNodeResourceTableSlot)[commandEntry->nodeResourceId], commandEntry->commandEntryId);
    }
    if (commandEntry->nodeLifetimeMode == 0) {
        EfxNode_ActivateFromResources(commandEntry->nodeResourceId, commandEntry->elementResourceId, commandEntry->endTick - commandEntry->startTick, command->playbackTimeFx12 - (commandEntry->startTick << 12), nodeCompoundKey, commandEntry->commandEntryId, 0);
    } else {
        EfxNode_ActivateFromResources(commandEntry->nodeResourceId, commandEntry->elementResourceId, 0, command->playbackTimeFx12 - (commandEntry->startTick << 12), nodeCompoundKey, commandEntry->commandEntryId, 0);
    }
}
