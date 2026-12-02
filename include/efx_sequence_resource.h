#ifndef EFX_SEQUENCE_RESOURCE_H
#define EFX_SEQUENCE_RESOURCE_H

#include "assert_size.h"
#include "types.h"

typedef struct {
    u8 commandIndex, transformSetupMode, transformResourceIdCount, entryLimit;
    u8 transformResourceIds[16];
} EfxCommandResourceHeader;
SYSTEM_DATA_ASSERT_SIZE(EfxCommandResourceHeader, 0x14);

typedef struct {
    u8 entryIndex, kind;
} EfxCommandEntryPrefix;
SYSTEM_DATA_ASSERT_SIZE(EfxCommandEntryPrefix, 2);

typedef struct {
    EfxCommandEntryPrefix prefix;
    u8 nodeLifetimeMode;
    u8 pad03[2];
    u8 enabled : 1;
    u8 signalGateMode : 2;
    u8 pad05 : 5;
    u8 pad06[2];
    s32 startTick, endTick;
} EfxScheduledCommandEntry;
SYSTEM_DATA_ASSERT_SIZE(EfxScheduledCommandEntry, 0x10);

typedef struct {
    EfxScheduledCommandEntry schedule;
    u16 nodeResourceId, elementResourceId;
    u8 useEntryTransformKey : 1;
} EfxScheduledNodeEntryPrefix;
SYSTEM_DATA_ASSERT_SIZE(EfxScheduledNodeEntryPrefix, 0x18);

u32 EfxCommand_GetEntryBody(EfxCommandEntryPrefix *entry, u32 unusedRelocationAddress);
u32 EfxCommand_GetKindOneEntryBody(EfxCommandEntryPrefix *entry, u32 unusedRelocationAddress);
u32 EfxCommand_GetTimedEventEntryBody(EfxCommandEntryPrefix *entry, u32 unusedRelocationAddress);
u32 EfxCommand_GetEntryBodyByKind(EfxCommandEntryPrefix *entry, u32 relocationAddress);

typedef struct EfxCommandResource {
    EfxCommandResourceHeader header;
    EfxCommandEntryPrefix *entries[];
} EfxCommandResource;
SYSTEM_DATA_ASSERT_SIZE(EfxCommandResource, 0x14);

typedef struct {
    u8 resourceIndex, initialCommandIndex;
    u8 timedCommandIndices[6];
    u8 completionCommandIndex;
    u8 attachmentCommandIndices[1];
    u8 selectorMap[11];
    u8 completionGate;
    u8 attachmentPlaybackRequested : 1;
    u8 useAttachmentIntervalEndTick : 1;
    u8 reservedFlagBits : 2;
    u8 lastSelector : 4;
    u8 pad17;
    s16 initialCommandTriggerTick;
    s16 timedCommandTriggerTicks[6];
    s16 firstAttachmentTriggerTick;
    u16 pad28;
    s16 attachmentIntervalEndTick;
} EfxSequenceResourceHeader;
SYSTEM_DATA_ASSERT_SIZE(EfxSequenceResourceHeader, 0x2c);

typedef struct EfxSequenceResourceDescriptor {
    EfxSequenceResourceHeader header;
    EfxCommandResource *commandResources[16];
} EfxSequenceResourceDescriptor;
SYSTEM_DATA_ASSERT_SIZE(EfxSequenceResourceDescriptor, 0x6c);

typedef struct {
    u32 count;
    EfxSequenceResourceDescriptor *descriptors[128];
} EfxSequenceResourceTable;
SYSTEM_DATA_ASSERT_SIZE(EfxSequenceResourceTable, 0x204);

extern EfxSequenceResourceTable *gEfxCurrentSequenceResourceTable;

void EfxCommandResource_Init(EfxCommandResource *resource);
void EfxCommandResource_Reset(EfxCommandResource *resource, s32 commandIndex);
void EfxCommandResource_ClearEntries(EfxCommandResource *resource);
void EfxCommandResource_ReleaseEntry(EfxCommandResource *resource, s32 entryIndex);
EfxCommandResource *EfxCommandResource_GetOrCreate(EfxSequenceResourceDescriptor *descriptor, s32 commandIndex);
void EfxCommandResource_Release(EfxSequenceResourceDescriptor *descriptor, s32 commandIndex);
EfxCommandEntryPrefix *EfxCommandResource_AllocateEntry(EfxCommandResource *resource,
    s32 entryIndex, s32 entryKind, s32 sizeBytes);
void EfxSequenceResource_InitTable(void);
void EfxSequenceResource_ClearTable(void);
void EfxSequenceResource_Release(s32 resourceIndex);
void EfxSequenceResource_ReleaseCommand(s32 resourceIndex, s32 commandIndex);
u8 *EfxSequenceResource_ProcessReleaseCommand(u8 *commandBytes);
u8 *EfxSequenceResource_ProcessCommandRelease(u8 *commandBytes);
void EfxSequenceResource_InitDescriptor(EfxSequenceResourceDescriptor *descriptor);
void EfxSequenceResource_ClearCommands(EfxSequenceResourceDescriptor *descriptor);
void EfxSequenceResource_ResetDescriptor(EfxSequenceResourceDescriptor *descriptor, s32 resourceIndex);
u8 *EfxSequenceResource_UpdateLastSelector(EfxSequenceResourceDescriptor *descriptor, s32 unused);
EfxSequenceResourceDescriptor *EfxSequenceResource_GetOrCreate(s32 resourceIndex);
EfxCommandResource *EfxSequenceResource_GetOrCreateCommand(s32 resourceIndex, s32 commandIndex);
EfxCommandEntryPrefix *EfxSequenceResource_AllocateCommandEntry(s32 resourceIndex, s32 commandIndex,
    s32 entryIndex, s32 entryKind, s32 sizeBytes);

void Efx_AttachSequenceResource(s32 resourceIndex);
void Efx_SelectSequenceResource(s32 sequenceResourceIndex);

#endif
