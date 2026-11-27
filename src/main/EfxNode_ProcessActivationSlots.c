#include "types.h"
#pragma opt_loop_invariants off

typedef struct EfxActivationNodeResourceTableView { u8 **nodeResources; } EfxActivationNodeResourceTableView;
typedef struct EfxActivationSlotNodeResourceView {
    u8 pad0[0x228]; u16 nodeResourceIds[8]; u8 activationSlotKinds[8]; s16 initialActivationThresholds[8]; u8 pad1[0x266 - 0x250]; u16 elementResourceIds[8];
} EfxActivationSlotNodeResourceView;
typedef struct EfxActivationEmittingNodeIdentityView { u8 pad[0xe]; u8 commandEntryId; u8 pad1; s32 compoundKey; } EfxActivationEmittingNodeIdentityView;
typedef struct EfxActivationElementStateView {
    u8 pad0[4]; EfxActivationEmittingNodeIdentityView *emittingNode; u8 pad1[0xc - 8]; EfxActivationSlotNodeResourceView *nodeResource; u8 pad2[0x20 - 0x10]; s32 evaluationAccumulatorFx12; s32 wholeEvaluationAccumulator;
    u8 pad3[0x1b0 - 0x28]; s32 activationMarks[8];
} EfxActivationElementStateView;
extern EfxActivationNodeResourceTableView *gEfxCurrentNodeResourceTableSlot;
extern s32 Curve_EvaluateLinearIntegerChannel(u8 *channel, s32 evaluationIndex);
extern u32 EfxNode_ActivateFromResources(s32 nodeResourceId, s32 elementResourceId, s32 emissionLifetimeTicks, s32 initialAccumulatorFx12, s32 compoundKey, s32 commandEntryId, s32 sourceElementAddress);

void EfxNode_ProcessActivationSlots(s32 activationMode, EfxActivationElementStateView *element)
{
    s32 activationInputFx12 = element->evaluationAccumulatorFx12;
    u32 activationReferenceWholeAccumulator = activationInputFx12 >> 12;
    EfxActivationSlotNodeResourceView *nodeResource = element->nodeResource;
    s32 activationSlotIndex = 0;
    goto c;
b:
    switch (nodeResource->activationSlotKinds[activationSlotIndex]) {
    case 0:
        goto next;
    case 1:
        if (element->activationMarks[activationSlotIndex] != -1) goto next;
        if ((u32)nodeResource->initialActivationThresholds[activationSlotIndex] > activationReferenceWholeAccumulator) goto next;
        element->activationMarks[activationSlotIndex] = activationReferenceWholeAccumulator;
        activationInputFx12 = element->evaluationAccumulatorFx12 - (element->wholeEvaluationAccumulator << 12);
        break;
    case 2:
        if (activationMode != 2) goto next;
        if (element->activationMarks[activationSlotIndex] != -1) {
            s32 activationRepeatInterval = Curve_EvaluateLinearIntegerChannel(gEfxCurrentNodeResourceTableSlot->nodeResources[nodeResource->nodeResourceIds[activationSlotIndex]] + 0x10, activationReferenceWholeAccumulator);
            if ((u32)((activationInputFx12 >> 12) - element->activationMarks[activationSlotIndex]) < (u32)activationRepeatInterval) goto next;
        } else {
            if ((u32)nodeResource->initialActivationThresholds[activationSlotIndex] > activationReferenceWholeAccumulator) goto next;
        }
        element->activationMarks[activationSlotIndex] = activationReferenceWholeAccumulator;
        break;
    case 3:
        if (activationMode != 3) goto next;
        activationInputFx12 = element->evaluationAccumulatorFx12 - (element->wholeEvaluationAccumulator << 12);
        break;
    }
    EfxNode_ActivateFromResources(nodeResource->nodeResourceIds[activationSlotIndex], nodeResource->elementResourceIds[activationSlotIndex], 2, activationInputFx12, element->emittingNode->compoundKey, element->emittingNode->commandEntryId, (s32)element);
next:
    activationSlotIndex++;
c:
    if (activationSlotIndex < 8) goto b;
}
