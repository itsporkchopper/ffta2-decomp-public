#include "battle_slot.h"
#include "battle_context.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

#include "battle_action.h"

extern u8 *Mem_AllocHeap5(u32 byteCount);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern BattleSlot *Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Battle_ResolveActionWithWeaponOverride(BattleActionList *resultListOwner, BattleContext *battleContext, BattleActionDescriptor *actionDescriptor, u32 initiatingUnit, u8 sourceTileX, u8 sourceTileY, u16 reactionAbilityId, u32 previewMode, void *resultWorkContext, u32 j, u32 firstTargetOverrideEnabled, u32 z3, u32 effectValueScaleFx12, u32 fallbackAttackMode);
extern s32 Ability_UsesContiguousTargetDisplacement(u32 abilityId);
extern void Battle_DisplaceContiguousActionTargets(BattleContext *battleContext, BattleActionList *resultListOwner, void *resultWorkContext, u32 previewMode);
extern void Battle_ReleaseActionResultNode(BattleActionList *resultListOwner, BattleActionResult *actionResultNode);
extern BattleActionResult *Battle_GetActionResultList(BattleActionList *resultListOwner);
extern BattleActionResult *Battle_GetNextActionResultNode(BattleActionList *resultListOwner, BattleActionResult *actionResultNode);
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *actionResultNode);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(BattleActionResult *actionResultNode, BattleUnitResult *unitResultNode);
extern void MATH_QSort(void *records, u32 recordCount, u32 recordSize, void *compare, u32 sortStack);
extern void Battle_MoveDisplacementMarksToFinalUnitResults(BattleActionResult *actionResultNode);
extern void Battle_ResolveQueuedFollowupActions(BattleActionList *resultListOwner, BattleContext *battleContext, u8 originalActorTileX, u8 originalActorTileY, s32 previewMode, void *resultWorkContext);
extern void Battle_ResolveQueuedStateChangeResultsAndDrops(BattleContext *battleContext, BattleActionList *resultListOwner, void *resultWorkContext);
extern void Battle_ResolveQueuedUnitSelfEffects(BattleActionList *resultListOwner, BattleContext *battleContext, void *resultWorkContext);
extern void BattleVisual_LearnAbilitiesAndAppendNotifications(BattleActionList *resultListOwner);
extern void Mem_Free(void *allocation);
extern s32 Battle_CompareResultStepsByPreferredItem(void *leftPresentation, void *rightPresentation);
extern BattleControl gBattleControl;

u32 Battle_ResolveActionSequence(BattleActionList *resultListOwner, BattleContext *battleContext, BattleActionDescriptor *actionCommands, s32 commandCount, u32 initiatingUnit, u8 sourceTileX, u8 sourceTileY, u32 previewMode)
{
    u8 *resultWorkContext;
    u32 discardEmptyActionResults;
    s32 commandIndex;
    s32 presentationIndex;
    BattleSlot *initiatingUnitBattleSlot;
    u32 resolutionStatusFlags;
    BattleActionResult *firstActionResult;
    BattleActionResult *secondActionResult;
    BattleUnitResult *firstUnitResult;
    BattleUnitResult *secondUnitResult;
    u32 commandByteOffset;
    u8 *abilityIdBase;
    BattleActionResult *actionResultCursor;
    BattleActionResult *nextActionResultNode;

    resultWorkContext = Mem_AllocHeap5(0x3d8);
    commandIndex = discardEmptyActionResults = 0;
    goto c1;
b1:
    if (actionCommands[commandIndex].selectionKind == 9) {
        discardEmptyActionResults = 1;
        goto x1;
    }
    commandIndex++;
c1:
    if (commandIndex < commandCount) goto b1;
x1:
    MI_CpuFill8(resultWorkContext, 0, 0x3d8);
    MI_CpuFill8(resultListOwner, 0, 0x20);
    initiatingUnitBattleSlot = Unit_GetProperty(initiatingUnit, 1);
    resultListOwner->initialAbilityId = actionCommands->abilityId;
    commandIndex = resolutionStatusFlags = 0;
    goto c2;
b2:
    if (resolutionStatusFlags & 1) actionCommands[commandIndex].tileDisplacementRequested = 1;
    commandByteOffset = commandIndex * 0x1c;
    abilityIdBase = (u8 *)&actionCommands->abilityId;
    if (*(s32 *)(abilityIdBase + commandByteOffset) >= 0x289 && *(s32 *)(abilityIdBase + commandByteOffset) <= 0x289 + 0xc) initiatingUnitBattleSlot->flags |= 1 << (*(s32 *)(abilityIdBase + commandByteOffset) - 0x289);
    resolutionStatusFlags = Battle_ResolveActionWithWeaponOverride(resultListOwner, battleContext, (BattleActionDescriptor *)((u8 *)actionCommands + commandByteOffset), initiatingUnit, sourceTileX, sourceTileY, 0, previewMode, resultWorkContext, ((BattleActionDescriptor *)((u8 *)actionCommands + commandByteOffset))->commandId != 0, 0, 0, 0x1000, 0);
    if (Ability_UsesContiguousTargetDisplacement((u16)*(s32 *)(abilityIdBase + commandByteOffset)) != 0) Battle_DisplaceContiguousActionTargets(battleContext, resultListOwner, resultWorkContext, previewMode);
    if (discardEmptyActionResults != 0 && (resolutionStatusFlags & 2) && resultListOwner->actionResults != 0) {
        actionResultCursor = resultListOwner->actionResults;
        goto cn;
bn:
        actionResultCursor = nextActionResultNode;
cn:
        nextActionResultNode = actionResultCursor->next;
        if (nextActionResultNode != 0) goto bn;
        Battle_ReleaseActionResultNode(resultListOwner, actionResultCursor);
    }
    battleContext->task->yield(1);
    commandIndex++;
c2:
    if (commandIndex < commandCount) goto b2;
    if (actionCommands->commandId == 4) {
        firstActionResult = Battle_GetActionResultList(resultListOwner);
        secondActionResult = Battle_GetNextActionResultNode(resultListOwner, firstActionResult);
        firstUnitResult = Battle_GetPrimaryActionUnitList(firstActionResult);
        secondUnitResult = Battle_GetPrimaryActionUnitList(secondActionResult);
        goto c3;
b3:
        presentationIndex = 0;
        goto c4;
b4:
        firstUnitResult->steps[firstUnitResult->presentationCount++] = secondUnitResult->steps[presentationIndex];
        presentationIndex++;
c4:
        if (presentationIndex < secondUnitResult->presentationCount) goto b4;
        firstUnitResult->steps[4] = secondUnitResult->steps[4];
        firstUnitResult = Battle_GetNextActionUnitEntry(firstActionResult, firstUnitResult);
        secondUnitResult = Battle_GetNextActionUnitEntry(secondActionResult, secondUnitResult);
c3:
        if (firstUnitResult != 0 && secondUnitResult != 0) goto b3;
        Battle_ReleaseActionResultNode(resultListOwner, secondActionResult);
        if (firstActionResult->actionPresentationMode != 1) firstActionResult->actionPresentationMode = 9;
        gBattleControl.preferredItemId = firstActionResult->primaryWeaponId;
        firstUnitResult = Battle_GetPrimaryActionUnitList(firstActionResult);
        goto c5;
b5:
        MATH_QSort(&firstUnitResult->steps[1], firstUnitResult->presentationCount - 1, 0x38, Battle_CompareResultStepsByPreferredItem, 0);
        firstUnitResult = Battle_GetNextActionUnitEntry(firstActionResult, firstUnitResult);
c5:
        if (firstUnitResult != 0) goto b5;
        Battle_MoveDisplacementMarksToFinalUnitResults(firstActionResult);
    }
    commandIndex = 0;
    goto c6;
b6:
    if (actionCommands[commandIndex].selectionKind == 2) Battle_ResolveActionWithWeaponOverride(resultListOwner, battleContext, &actionCommands[commandIndex], initiatingUnit, sourceTileX, sourceTileY, 0, previewMode, resultWorkContext, 0, 0, 0, 0x1000, 1);
    commandIndex++;
c6:
    if (commandIndex < commandCount) goto b6;
    Battle_ResolveQueuedFollowupActions(resultListOwner, battleContext, sourceTileX, sourceTileY, previewMode, resultWorkContext);
    battleContext->battleFlags &= ~0x40000000;
    if (previewMode == 0) {
        Battle_ResolveQueuedStateChangeResultsAndDrops(battleContext, resultListOwner, resultWorkContext);
        Battle_ResolveQueuedUnitSelfEffects(resultListOwner, battleContext, resultWorkContext);
    }
    BattleVisual_LearnAbilitiesAndAppendNotifications(resultListOwner);
    Mem_Free(resultWorkContext);
    return 1;
}
