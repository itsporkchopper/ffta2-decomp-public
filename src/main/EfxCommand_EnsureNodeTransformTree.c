#include "efx_transform_attachment.h"
#include "efx_node.h"
#include "efx_sequence_state.h"

void EfxCommand_EnsureNodeTransformTree(EfxCommandContext *command, EfxNodeResource *nodeResource, u32 commandEntryId) {
    s32 childNodeIndex;
    s32 nodeCompoundKey;
    if (nodeResource->transformBindingMode >= 2 && nodeResource->transformResourceId != 0) {
        nodeCompoundKey = command->serial | (commandEntryId << 8);
        if (EfxTransform_Find(nodeCompoundKey, nodeResource->transformResourceId) == 0) {
            EfxTransform_Create(nodeResource->transformResourceId, 0, nodeCompoundKey, command->attachmentContextIndex, command->attachmentTileX, command->attachmentTileY);
        }
    }
    childNodeIndex = 0;
    goto cond;
body:
    if (nodeResource->activationNodeIds[childNodeIndex] != 0) {
        EfxCommand_EnsureNodeTransformTree(command, gEfxCurrentNodeResourceTableSlot->resources[nodeResource->activationNodeIds[childNodeIndex]], commandEntryId);
    }
    childNodeIndex++;
cond:
    if (childNodeIndex < 8) goto body;
}
