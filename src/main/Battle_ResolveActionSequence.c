#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { u8 pad[0xc]; void (*wait)(u32 n); } ActionSequenceTaskYieldPrefixView;
typedef struct { u8 pad[0xc90c]; ActionSequenceTaskYieldPrefixView *taskContext; } ActionSequenceBattleContextPrefixView;
typedef struct Nd { struct Nd *next; } Nd;
typedef struct { u8 pad[0x14]; Nd *actionResultHead; u8 pad2[4]; u16 initialAbilityId; } ActionSequenceResultListPrefixView;
typedef struct { u16 a : 3; u16 commandId : 5; u16 c : 8; } ActionSequenceCommandBitsView;
typedef struct {
    u8 pad0[2];
    u16 commandFlags;
    u8 pad4[8];
    s32 abilityId;
    u8 pad10[4];
    u8 selectionKind;
    u8 pad15[0x1c - 0x15];
} ActionSequenceCommandView;
typedef struct { u8 pad[0x14]; u32 f14; } ActionSequenceBattleSlotPrefixView;
typedef struct { u32 w[14]; } ResultPresentationWordsView;
typedef struct {
    u8 pad0[0x1a];
    u8 presentationCount : 4;
    u8 pad1 : 4;
    u8 pad2[0x2e - 0x1b];
    u16 primaryWeaponId;
    u8 pad3[0x35 - 0x30];
    u8 actionPresentationMode;
    u8 pad4[0x60 - 0x36];
    ResultPresentationWordsView presentations[5];
} ActionSequenceResultOverlayView;
typedef struct { u8 pad[0x10]; u16 preferredItemId; } ActionSequencePreferredItemControlPrefixView;

extern u8 *Mem_AllocHeap5(u32 byteCount);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern ActionSequenceBattleSlotPrefixView *Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Battle_ResolveActionWithWeaponOverride(ActionSequenceResultListPrefixView *resultListOwner, ActionSequenceBattleContextPrefixView *battleContext, ActionSequenceCommandView *actionDescriptor, u32 initiatingUnit, u8 sourceTileX, u8 sourceTileY, u16 reactionAbilityId, u32 previewMode, void *resultWorkContext, u32 f, u32 z2, u32 z3, u32 effectValueScaleFx12, u32 z4);
extern s32 Ability_UsesContiguousTargetDisplacement(u32 abilityId);
extern void Battle_DisplaceContiguousActionTargets(ActionSequenceBattleContextPrefixView *battleContext, ActionSequenceResultListPrefixView *resultListOwner, void *resultWorkContext, u32 previewMode);
extern void Battle_ReleaseActionResultNode(ActionSequenceResultListPrefixView *resultListOwner, void *actionResultNode);
extern ActionSequenceResultOverlayView *Battle_GetActionResultList(ActionSequenceResultListPrefixView *resultListOwner);
extern ActionSequenceResultOverlayView *Battle_GetNextActionResultNode(ActionSequenceResultListPrefixView *resultListOwner, ActionSequenceResultOverlayView *actionResultNode);
extern ActionSequenceResultOverlayView *Battle_GetPrimaryActionUnitList(ActionSequenceResultOverlayView *actionResultNode);
extern ActionSequenceResultOverlayView *Battle_GetNextActionUnitEntry(ActionSequenceResultOverlayView *actionResultNode, ActionSequenceResultOverlayView *unitResultNode);
extern void MATH_QSort(void *records, u32 recordCount, u32 recordSize, void *compare, u32 sortStack);
extern void Battle_MoveDisplacementMarksToFinalUnitResults(ActionSequenceResultOverlayView *actionResultNode);
extern void Battle_ResolveQueuedFollowupActions(ActionSequenceResultListPrefixView *resultListOwner, ActionSequenceBattleContextPrefixView *battleContext, u8 originalActorTileX, u8 originalActorTileY, s32 previewMode, void *resultWorkContext);
extern void Battle_ResolveQueuedStateChangeResultsAndDrops(ActionSequenceBattleContextPrefixView *battleContext, ActionSequenceResultListPrefixView *resultListOwner, void *resultWorkContext);
extern void Battle_ResolveQueuedUnitSelfEffects(ActionSequenceResultListPrefixView *resultListOwner, ActionSequenceBattleContextPrefixView *battleContext, void *resultWorkContext);
extern void BattleVisual_LearnAbilitiesAndAppendNotifications(ActionSequenceResultListPrefixView *resultListOwner);
extern void Mem_Free(void *allocation);
extern s32 Battle_CompareResultStepsByPreferredItem(void *leftPresentation, void *rightPresentation);
extern ActionSequencePreferredItemControlPrefixView gBattleControl;

u32 Battle_ResolveActionSequence(ActionSequenceResultListPrefixView *resultListOwner, ActionSequenceBattleContextPrefixView *battleContext, ActionSequenceCommandView *actionCommands, s32 commandCount, u32 initiatingUnit, u8 sourceTileX, u8 sourceTileY, u32 previewMode)
{
    u8 *resultWorkContext;
    u32 discardEmptyActionResults;
    s32 commandIndex;
    s32 presentationIndex;
    ActionSequenceBattleSlotPrefixView *initiatingUnitBattleSlot;
    u32 resolutionStatusFlags;
    ActionSequenceResultOverlayView *firstActionResult;
    ActionSequenceResultOverlayView *secondActionResult;
    ActionSequenceResultOverlayView *firstUnitResult;
    ActionSequenceResultOverlayView *secondUnitResult;
    u32 commandByteOffset;
    u8 *abilityIdBase;
    Nd *actionResultCursor;
    Nd *nextActionResultNode;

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
    if (resolutionStatusFlags & 1) actionCommands[commandIndex].commandFlags |= 0x200;
    commandByteOffset = commandIndex * 0x1c;
    abilityIdBase = (u8 *)actionCommands + 0xc;
    if (*(s32 *)(abilityIdBase + commandByteOffset) >= 0x289 && *(s32 *)(abilityIdBase + commandByteOffset) <= 0x289 + 0xc) initiatingUnitBattleSlot->f14 |= 1 << (*(s32 *)(abilityIdBase + commandByteOffset) - 0x289);
    resolutionStatusFlags = Battle_ResolveActionWithWeaponOverride(resultListOwner, battleContext, (ActionSequenceCommandView *)((u8 *)actionCommands + commandByteOffset), initiatingUnit, sourceTileX, sourceTileY, 0, previewMode, resultWorkContext, ((ActionSequenceCommandBitsView *)((u8 *)actionCommands + commandByteOffset + 2))->commandId != 0, 0, 0, 0x1000, 0);
    if (Ability_UsesContiguousTargetDisplacement((u16)*(s32 *)(abilityIdBase + commandByteOffset)) != 0) Battle_DisplaceContiguousActionTargets(battleContext, resultListOwner, resultWorkContext, previewMode);
    if (discardEmptyActionResults != 0 && (resolutionStatusFlags & 2) && resultListOwner->actionResultHead != 0) {
        actionResultCursor = resultListOwner->actionResultHead;
        goto cn;
bn:
        actionResultCursor = nextActionResultNode;
cn:
        nextActionResultNode = actionResultCursor->next;
        if (nextActionResultNode != 0) goto bn;
        Battle_ReleaseActionResultNode(resultListOwner, actionResultCursor);
    }
    battleContext->taskContext->wait(1);
    commandIndex++;
c2:
    if (commandIndex < commandCount) goto b2;
    if (((ActionSequenceCommandBitsView *)&actionCommands->commandFlags)->commandId == 4) {
        firstActionResult = Battle_GetActionResultList(resultListOwner);
        secondActionResult = Battle_GetNextActionResultNode(resultListOwner, firstActionResult);
        firstUnitResult = Battle_GetPrimaryActionUnitList(firstActionResult);
        secondUnitResult = Battle_GetPrimaryActionUnitList(secondActionResult);
        goto c3;
b3:
        presentationIndex = 0;
        goto c4;
b4:
        firstUnitResult->presentations[firstUnitResult->presentationCount++] = secondUnitResult->presentations[presentationIndex];
        presentationIndex++;
c4:
        if (presentationIndex < secondUnitResult->presentationCount) goto b4;
        firstUnitResult->presentations[4] = secondUnitResult->presentations[4];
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
        MATH_QSort((u8 *)firstUnitResult + 0x98, firstUnitResult->presentationCount - 1, 0x38, Battle_CompareResultStepsByPreferredItem, 0);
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
    ((u32 *)battleContext)[0xc930 / 4] &= ~0x40000000;
    if (previewMode == 0) {
        Battle_ResolveQueuedStateChangeResultsAndDrops(battleContext, resultListOwner, resultWorkContext);
        Battle_ResolveQueuedUnitSelfEffects(resultListOwner, battleContext, resultWorkContext);
    }
    BattleVisual_LearnAbilitiesAndAppendNotifications(resultListOwner);
    Mem_Free(resultWorkContext);
    return 1;
}
