#include "types.h"

typedef struct EfxActivationResourceTableSlotView { u8 **resourcePointers; } EfxActivationResourceTableSlotView;
typedef struct EfxActivationNodeResourceCapacityView { u8 pad[0x252]; u16 elementCount; } EfxActivationNodeResourceCapacityView;
typedef struct EfxNodeActivationAccessView {
    u8 pad0[0xd]; u8 b0d; u8 pad1[0x104 - 0xe]; s32 sourceElementAddress; u8 pad2[0x10a - 0x108]; u8 sequenceTag; s8 contextIndex;
} EfxNodeActivationAccessView;
typedef struct EfxCommandSequenceTagPrefixView { u8 pad[0xd]; u8 sequenceTag; } EfxCommandSequenceTagPrefixView;
extern EfxActivationResourceTableSlotView *gEfxCurrentNodeResourceTableSlot;
extern EfxActivationResourceTableSlotView *gEfxCurrentElementResourceTableSlot;
extern EfxCommandSequenceTagPrefixView *gEfxCurrentCommandContext;
extern EfxNodeActivationAccessView *EfxNode_Find(s32 compoundKey, s32 commandEntryId, s32 nodeResourceId);
extern EfxNodeActivationAccessView *EfxNode_Create(void);
extern s32 EfxNode_Initialize(EfxNodeActivationAccessView *node, EfxActivationNodeResourceCapacityView *nodeResource, u8 *elementResource, s32 emissionLifetimeTicks, s32 initialAccumulatorFx12, s32 compoundKey, s32 commandEntryId, s32 sourceElementAddress);
extern void EfxNode_AddTransformKeyReference(s32 compoundKey, s32 contextIndex);
extern s32 Curve_EvaluateLinearIntegerChannel(EfxActivationNodeResourceCapacityView *integerChannel, s32 evaluationIndex);
extern void EfxNode_EmitElement(EfxNodeActivationAccessView *node, s32 emissionInputFx12, s32 sourceElementAddress);

u32 EfxNode_ActivateFromResources(s32 nodeResourceId, s32 elementResourceId, s32 emissionLifetimeTicks, s32 activationInputFx12, s32 compoundKey, s32 commandEntryId, s32 sourceElementAddress)
{
    EfxNodeActivationAccessView *node;
    EfxActivationNodeResourceCapacityView *nodeResource;
    u8 *elementResource;
    s32 emissionIndex;
    s32 activationCount;
    nodeResource = (EfxActivationNodeResourceCapacityView *)gEfxCurrentNodeResourceTableSlot->resourcePointers[nodeResourceId];
    if (nodeResource == 0) return 0;
    if (nodeResource->elementCount == 0) return 0;
    if (elementResourceId == 0) return 0;
    elementResource = gEfxCurrentElementResourceTableSlot->resourcePointers[elementResourceId];
    if (elementResource == 0) return 0;
    node = EfxNode_Find(compoundKey, commandEntryId, nodeResourceId);
    if (node == 0) {
        node = EfxNode_Create();
        if (node == 0) return 0;
        if (EfxNode_Initialize(node, nodeResource, elementResource, emissionLifetimeTicks, activationInputFx12, compoundKey, commandEntryId, sourceElementAddress) == 0) return 0;
        EfxNode_AddTransformKeyReference(compoundKey, node->contextIndex);
    }
    node->sourceElementAddress = sourceElementAddress;
    node->sequenceTag = gEfxCurrentCommandContext->sequenceTag;
    activationCount = Curve_EvaluateLinearIntegerChannel(nodeResource, activationInputFx12 >> 12);
    emissionIndex = 0;
    goto c;
b:
    EfxNode_EmitElement(node, activationInputFx12, sourceElementAddress);
    emissionIndex++;
c:
    if (emissionIndex < activationCount) goto b;
    return node->b0d;
}
