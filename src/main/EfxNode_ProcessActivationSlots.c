#include "types.h"
#pragma opt_loop_invariants off

#include "efx_node.h"
extern s32 Curve_EvaluateLinearIntegerChannel(void *channel, s32 evaluationIndex);

void EfxNode_ProcessActivationSlots(s32 activationMode, EfxElement *element)
{
    s32 activationInputFx12 = element->evaluationAccumulatorFx12;
    u32 activationReferenceWholeAccumulator = activationInputFx12 >> 12;
    EfxNodeResource *nodeResource = (EfxNodeResource *)element->nodeResource;
    s32 activationSlotIndex = 0;
    goto c;
b:
    switch (nodeResource->activationKinds[activationSlotIndex]) {
    case 0:
        goto next;
    case 1:
        if (element->activationMarks[activationSlotIndex] != -1) goto next;
        if ((u32)nodeResource->activationThresholds[activationSlotIndex] > activationReferenceWholeAccumulator) goto next;
        element->activationMarks[activationSlotIndex] = activationReferenceWholeAccumulator;
        activationInputFx12 = element->evaluationAccumulatorFx12 - (element->wholeEvaluationAccumulator << 12);
        break;
    case 2:
        if (activationMode != 2) goto next;
        if (element->activationMarks[activationSlotIndex] != -1) {
            s32 activationRepeatInterval = Curve_EvaluateLinearIntegerChannel(&gEfxCurrentNodeResourceTableSlot->resources[nodeResource->activationNodeIds[activationSlotIndex]]->emissionInterval, activationReferenceWholeAccumulator);
            if ((u32)((activationInputFx12 >> 12) - element->activationMarks[activationSlotIndex]) < (u32)activationRepeatInterval) goto next;
        } else {
            if ((u32)nodeResource->activationThresholds[activationSlotIndex] > activationReferenceWholeAccumulator) goto next;
        }
        element->activationMarks[activationSlotIndex] = activationReferenceWholeAccumulator;
        break;
    case 3:
        if (activationMode != 3) goto next;
        activationInputFx12 = element->evaluationAccumulatorFx12 - (element->wholeEvaluationAccumulator << 12);
        break;
    }
    EfxNode_ActivateFromResources(nodeResource->activationNodeIds[activationSlotIndex], nodeResource->activationElementIds[activationSlotIndex], 2, activationInputFx12, element->node->compoundKey, element->node->commandEntryId, element);
next:
    activationSlotIndex++;
c:
    if (activationSlotIndex < 8) goto b;
}
