#include "types.h"

typedef struct { u32 f28_0 : 1; u32 itemAnimationModeEnabled : 1; u32 f28_2 : 1; u32 f28_3 : 1; u32 f28_4 : 1; u32 animationCompletionReportRequested : 1; u32 animationCompletionReported : 1; u32 f28_7 : 1; u32 unitValueIndicatorsSuppressed : 1; u32 unitFadeSuppressed : 1; } ActionVisualFlagsAccess;
typedef struct { u8 pad[0x2c]; u16 presentationControlFlags; } ActionFlagAccess;
typedef struct { u8 pad[4]; u16 animationId; } ActionAnimationAccess;
typedef struct { ActionAnimationAccess *f8; } Dummy;
typedef struct {
    u32 f0;
    u32 pad4;
    ActionFlagAccess *f8;
    u16 h0c;
    u8 pad0e;
    u8 pad0f[0x2];
} Pd;
typedef struct { u8 pad[0x2e]; u16 itemId; u8 pad30[4]; u8 animationDirection; u8 b35; u8 pad36[2]; u32 unit; } ActionUnitAccess;
typedef struct { u8 pad[0x64]; u16 stepFlags; u16 itemId; } UnitStepItemAccess;
typedef struct { u32 f0; u32 f4; } G;
typedef struct {
    u32 renderCopies;
    u32 pad4;
    ActionAnimationAccess *preparedResources;
    u8 pad_c[0x12];
    u8 pad_1e[2];
    u16 itemId;
    u8 stepIndex;
    u8 pad23;
    s16 unitStepAttemptCount;
    u8 pad26[2];
    ActionVisualFlagsAccess presentationFlags;
} UnitActionStepStateAccess;
typedef struct { ActionUnitAccess *actionContext; u8 pad[0x118]; u32 itemEffectTable; u8 pad2[0x100]; UnitActionStepStateAccess *unitStepState; } ActionScriptOwnerAccess;
typedef struct ActionScriptTaskAccess { u32 f0; u32 f4; ActionScriptOwnerAccess *visualOwner; void (*yield)(u32); } ActionScriptTaskAccess;
typedef struct { ActionScriptTaskAccess *task; u8 pad4[4]; ActionFlagAccess *actionContext; u8 padc[2]; u8 unitStepAttemptNibble : 4; u8 hi : 4; u8 pad0f[0x101]; u32 effectHandle; } ActionScriptContextAccess;
typedef struct { u8 pad[8]; u8 pad2[0x200]; u32 nativeResult; u8 pad3[0xc4]; ActionScriptContextAccess *scriptContext; } ActionScriptVmAccess;

extern const char gBattleScriptPresentUnitActionStepArgumentFormat[], gBattleScriptSetActionStepIndexArgumentFormat[], gBattleScriptStartItemEffectSequenceArgumentFormat[], gBattleScriptActionVisualFlagFiveArgumentFormat[], gBattleScriptTestActionUnitStepFlagsArgumentFormat[], gBattleScriptActionVisualFlagEightArgumentFormat[], gBattleScriptActionVisualFlagNineArgumentFormat[];
extern s32 ScriptVm_ReadArguments();
extern u8 *Battle_GetContext(void);
extern void BattleVisual_PresentUnitActionStep(UnitActionStepStateAccess *visualState, u32 unitSlotIndex, u32 nextUnitSlot, u32 startIndex);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 BattleVisual_FindActionUnitAtTileNative(ActionScriptVmAccess *scriptVm, ActionUnitAccess *actionContext);
extern u32 BattleVisual_IsItemEffectSequenceWaitComplete(u32 itemEffectTable);
extern u32 Battle_GetPrimaryActionUnitList(ActionUnitAccess *actionContext);
extern UnitStepItemAccess *Battle_GetActionUnitEntryByIndex(ActionFlagAccess *actionContext, u32 linkIndex);
extern u32 *BattleVisual_FindItemEffectResourceEntry(u32 itemId, u32 itemEffectTable);
extern s32 ItemData_IsTypeSeventeen(u32 a);
extern s32 ItemData_IsTypeFifteenOrSixteen(u32 a);
extern s32 ItemData_IsTypeNineteenOrTwenty(u32 a);
extern s32 ItemData_IsTypeTwentyFour(u32 a);
extern s32 ItemData_IsNoneOrTypeFourteen(u32 a);
extern void EfxPool_StartMappedSequenceWithInitialData(u32 effectHandle, u32 sequenceMapIndex, u32 unitSlotIndex, u8 *initialData, u32 initialDataBytes, u32 spriteTextureXFlip);
extern void UnitActor_QueueAnimationByUnit(u32 unit, u32 animationId, u32 facing, u32 animationFlags, u32 forceCacheCleanup);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *actorManager, u32 unit);
extern s32 BattleScript_DispatchNative(ActionScriptVmAccess *scriptVm, u32 nativeOpcode);

s32 BattleScript_DispatchActionVisualNative(ActionScriptVmAccess *scriptVm, u32 nativeOpcode)
{
    ActionScriptOwnerAccess *visualOwner;
    ActionScriptContextAccess *scriptContext;
    scriptContext = scriptVm->scriptContext;
    visualOwner = scriptContext->task->visualOwner;
    switch (nativeOpcode) {
    case 0x72d: goto L72d;
    case 0x753: goto L753;
    case 0x759: goto L759;
    case 0x76f: goto L76f;
    case 0x770: goto L770;
    case 0x771: goto L771;
    case 0x772: goto L772;
    case 0x773: goto L773;
    case 0x774: goto L774;
    case 0x775: goto L775;
    case 0x776: goto L776;
    case 0x777: goto L777;
    case 0x787: goto L787;
    case 0x78e: goto L78e;
    case 0x778: goto Ldef;
    }
    goto Ldef;
    L753:;
        scriptContext->unitStepAttemptNibble = (u8)visualOwner->unitStepState->unitStepAttemptCount;
        goto Ldef;
    L759:; {
        s32 unit, nextUnit, startIndex;
        u8 nextUnitSlot, unitSlot;
        ScriptVm_ReadArguments(scriptVm, gBattleScriptPresentUnitActionStepArgumentFormat, &unit, &nextUnit, &startIndex);
        if (nextUnit == 0) nextUnitSlot = 0; else nextUnitSlot = Unit_GetProperty(nextUnit, 2);
        if (unit == 0) unitSlot = 0; else unitSlot = Unit_GetProperty(unit, 2);
        BattleVisual_PresentUnitActionStep(visualOwner->unitStepState, unitSlot, nextUnitSlot, startIndex);
        return 2;
    }
    L771:;
        scriptVm->nativeResult = (scriptContext->actionContext->presentationControlFlags & 8) != 0;
        return 2;
    L76f:;
        if (scriptContext->effectHandle == 0) {
            scriptVm->nativeResult = BattleVisual_IsItemEffectSequenceWaitComplete(visualOwner->itemEffectTable);
            return 2;
        }
        goto Ldef;
    L772:; {
        u32 v = visualOwner->actionContext->b35;
        u32 f = 1;
        if (v != 8 && v != 1) f = 0;
        scriptVm->nativeResult = f;
        return 2;
    }
    L72d:;
        scriptVm->nativeResult = BattleVisual_FindActionUnitAtTileNative(scriptVm, visualOwner->actionContext);
        if (scriptVm->nativeResult != 0) return 2;
        goto Ldef;
    L773:; {
        s32 stepIndex;
        ScriptVm_ReadArguments(scriptVm, gBattleScriptSetActionStepIndexArgumentFormat, &stepIndex);
        visualOwner->unitStepState->stepIndex = stepIndex;
        if (stepIndex != 0) {
            UnitStepItemAccess *unitLink = (UnitStepItemAccess *)Battle_GetPrimaryActionUnitList(visualOwner->actionContext);
            if (unitLink == 0) {
                visualOwner->unitStepState->itemId = visualOwner->actionContext->itemId;
            } else {
                visualOwner->unitStepState->itemId = ((UnitStepItemAccess *)((u8 *)unitLink + stepIndex * 0x38))->itemId;
            }
        } else {
            visualOwner->unitStepState->itemId = visualOwner->actionContext->itemId;
        }
        return 2;
    }
    L770:;
    {
        u32 *itemEffectEntry;
        s32 sequenceUnit, initialDataUnit, sequenceMapIndex;
        if (scriptContext->effectHandle != 0) goto Ldef;
        itemEffectEntry = BattleVisual_FindItemEffectResourceEntry(visualOwner->unitStepState->itemId, visualOwner->itemEffectTable);
        if (itemEffectEntry != 0) {
            ScriptVm_ReadArguments(scriptVm, gBattleScriptStartItemEffectSequenceArgumentFormat, &sequenceUnit, &initialDataUnit, &sequenceMapIndex);
            if ((u32)(sequenceMapIndex - 1) <= 2) {
                if (ItemData_IsTypeSeventeen(visualOwner->unitStepState->itemId) != 0) return 2;
                if (ItemData_IsTypeFifteenOrSixteen(visualOwner->unitStepState->itemId) != 0) return 2;
                if (ItemData_IsTypeNineteenOrTwenty(visualOwner->unitStepState->itemId) != 0) return 2;
                if (ItemData_IsTypeTwentyFour(visualOwner->unitStepState->itemId) != 0) return 2;
                if (ItemData_IsNoneOrTypeFourteen(visualOwner->unitStepState->itemId) != 0) return 2;
            }
            {
                u8 sequenceUnitSlot = Unit_GetProperty(sequenceUnit, 2);
                u8 initialDataUnitSlot = Unit_GetProperty(initialDataUnit, 2);
                EfxPool_StartMappedSequenceWithInitialData(itemEffectEntry[0], sequenceMapIndex, sequenceUnitSlot, &initialDataUnitSlot, 1, 0);
            }
        }
        return 2;
    }
    L774:;
    {
        UnitActionStepStateAccess *visualState = visualOwner->unitStepState;
        u32 animationId = visualState->preparedResources->animationId;
        ActionUnitAccess *actionContext;
        u32 animationFlags;
        switch (animationId < 0xff) {
        default:
            actionContext = visualOwner->actionContext;
            if (visualState->presentationFlags.itemAnimationModeEnabled && visualState->itemId != 0) animationFlags = 0x40; else animationFlags = 0;
            UnitActor_QueueAnimationByUnit(actionContext->unit, animationId, actionContext->animationDirection, (u8)animationFlags, 0);
            goto wt;
            body:
            scriptContext->task->yield(1);
            wt:
            if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, visualOwner->actionContext->unit) == 0) goto body;
            break;
        case 0:
            break;
        }
        return 2;
    }
    L775:; {
        s32 completionReportRequestValue;
        ScriptVm_ReadArguments(scriptVm, gBattleScriptActionVisualFlagFiveArgumentFormat, &completionReportRequestValue);
        visualOwner->unitStepState->presentationFlags.animationCompletionReportRequested = completionReportRequestValue;
        visualOwner->unitStepState->presentationFlags.animationCompletionReported = 0;
        return 2;
    }
    L776:;
        scriptVm->nativeResult = visualOwner->unitStepState->presentationFlags.animationCompletionReported;
        return 2;
    L777:; {
        s32 linkIndex, stepIndex;
        UnitStepItemAccess *unitLink;
        ScriptVm_ReadArguments(scriptVm, gBattleScriptTestActionUnitStepFlagsArgumentFormat, &linkIndex, &stepIndex);
        unitLink = Battle_GetActionUnitEntryByIndex(scriptContext->actionContext, linkIndex);
        if (unitLink == 0) {
            scriptVm->nativeResult = 0;
        } else {
            scriptVm->nativeResult = 0;
            if (((UnitStepItemAccess *)((u8 *)unitLink + stepIndex * 0x38))->stepFlags & 6) {
                scriptVm->nativeResult = 1;
                goto Ldef;
            }
        }
        return 2;
    }
    L787:; {
        s32 unitValueIndicatorsEnabled;
        ScriptVm_ReadArguments(scriptVm, gBattleScriptActionVisualFlagEightArgumentFormat, &unitValueIndicatorsEnabled);
        visualOwner->unitStepState->presentationFlags.unitValueIndicatorsSuppressed = (unitValueIndicatorsEnabled == 0);
        return 2;
    }
    L78e:; {
        s32 unitFadeEnabled;
        ScriptVm_ReadArguments(scriptVm, gBattleScriptActionVisualFlagNineArgumentFormat, &unitFadeEnabled);
        visualOwner->unitStepState->presentationFlags.unitFadeSuppressed = (unitFadeEnabled == 0);
        return 2;
    }
    Ldef:
    return BattleScript_DispatchNative(scriptVm, nativeOpcode);
}
