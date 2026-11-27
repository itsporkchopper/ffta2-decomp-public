#include "types.h"
typedef struct { u8 pad0[0x223]; u8 transformBindingMode; u8 pad1[2]; u16 transformResourceId; u16 childNodeResourceIds[8]; } EfxCommandNodeTransformResourcePrefixView;
typedef struct { u8 pad0[4]; s16 commandSerial; u8 pad1[6]; s8 attachmentContextIndex; u8 sequenceSelectorTag, attachmentTileX, attachmentTileY; } EfxCommandTransformTreeContextView;
extern EfxCommandNodeTransformResourcePrefixView ***gEfxCurrentNodeResourceTableSlot;
extern s32 EfxTransform_Find(s32, s32);
extern void EfxTransform_Create(s32, s32, s32, s32, s32, s32);

void EfxCommand_EnsureNodeTransformTree(EfxCommandTransformTreeContextView *command, EfxCommandNodeTransformResourcePrefixView *nodeResource, u32 commandEntryId) {
    s32 childNodeIndex;
    s32 nodeCompoundKey;
    if (nodeResource->transformBindingMode >= 2 && nodeResource->transformResourceId != 0) {
        nodeCompoundKey = command->commandSerial | (commandEntryId << 8);
        if (EfxTransform_Find(nodeCompoundKey, nodeResource->transformResourceId) == 0) {
            EfxTransform_Create(nodeResource->transformResourceId, 0, nodeCompoundKey, command->attachmentContextIndex, command->attachmentTileX, command->attachmentTileY);
        }
    }
    childNodeIndex = 0;
    goto cond;
body:
    if (nodeResource->childNodeResourceIds[childNodeIndex] != 0) {
        EfxCommand_EnsureNodeTransformTree(command, (*gEfxCurrentNodeResourceTableSlot)[nodeResource->childNodeResourceIds[childNodeIndex]], commandEntryId);
    }
    childNodeIndex++;
cond:
    if (childNodeIndex < 8) goto body;
}
