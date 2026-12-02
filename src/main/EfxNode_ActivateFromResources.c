#include "types.h"
#include "efx_element.h"
#include "efx_node.h"
#include "efx_sequence_state.h"
extern EfxNode *EfxNode_Find(s32 compoundKey, s32 commandEntryId, s32 nodeResourceId);
extern EfxNode *EfxNode_Create(void);
extern s32 EfxNode_Initialize(EfxNode *node, EfxNodeResource *nodeResource, EfxElementResource *elementResource, s32 emissionLifetimeTicks, s32 initialAccumulatorFx12, s32 compoundKey, s32 commandEntryId, EfxElement *sourceElement);
extern void EfxNode_AddTransformKeyReference(s32 compoundKey, s32 contextIndex);
extern s32 Curve_EvaluateLinearIntegerChannel(EfxCurve *integerChannel, s32 evaluationIndex);
extern void EfxNode_EmitElement(EfxNode *node, s32 emissionInputFx12, EfxElement *sourceElement);

u32 EfxNode_ActivateFromResources(s32 nodeResourceId, s32 elementResourceId, s32 emissionLifetimeTicks, s32 activationInputFx12, s32 compoundKey, s32 commandEntryId, EfxElement *sourceElement)
{
    EfxNode *node;
    EfxNodeResource *nodeResource;
    EfxElementResource *elementResource;
    s32 emissionIndex;
    s32 activationCount;
    nodeResource = gEfxCurrentNodeResourceTableSlot->resources[nodeResourceId];
    if (nodeResource == 0) return 0;
    if (nodeResource->elementCapacity == 0) return 0;
    if (elementResourceId == 0) return 0;
    elementResource = gEfxCurrentElementResourceTableSlot->resources[elementResourceId];
    if (elementResource == 0) return 0;
    node = EfxNode_Find(compoundKey, commandEntryId, nodeResourceId);
    if (node == 0) {
        node = EfxNode_Create();
        if (node == 0) return 0;
        if (EfxNode_Initialize(node, nodeResource, elementResource, emissionLifetimeTicks, activationInputFx12, compoundKey, commandEntryId, sourceElement) == 0) return 0;
        EfxNode_AddTransformKeyReference(compoundKey, node->attachmentIndex);
    }
    node->sourceElement = sourceElement;
    node->sequenceTag = gEfxCurrentCommandContext->sequenceSelectorTag;
    activationCount = Curve_EvaluateLinearIntegerChannel(&nodeResource->emissionCount, activationInputFx12 >> 12);
    emissionIndex = 0;
    goto c;
b:
    EfxNode_EmitElement(node, activationInputFx12, sourceElement);
    emissionIndex++;
c:
    if (emissionIndex < activationCount) goto b;
    return node->unk_0d;
}
