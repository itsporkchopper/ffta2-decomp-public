#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off

typedef struct { u8 pad[0xc]; void (*yieldCallback)(u32 n); } ActionAnimationTaskPrefixView;
typedef struct { u8 pad[0xc90c]; ActionAnimationTaskPrefixView *presentationTask; } ActionAnimationBattleContextPrefixView;
typedef struct {
    u32 magicEffectHandle;
    u16 weaponAnimationId;
    u16 tileHeightDifferenceClass;
    void *animationScriptVm;
    u8 itemEffectResourceStorage[0x94];
} ActionAnimationResourceStorage;
typedef struct { u8 pad[0x21c]; void *nativeDispatcher; } ActionAnimationScriptVmPrefixView;
typedef struct {
    u16 magicResourceId;
    u8 magicResourceVariant;
    u8 pad3;
    u16 weaponAnimationOperation;
    u8 pad6[0xe];
    u16 animationScriptResourceId;
    u8 pad16a : 4;
    u8 waitForItemEffectResources : 1;
    u8 pad16b : 3;
} ActionAnimationVisualEntryPrefixView;
typedef struct {
    u8 pad0[0x10];
    u8 targetTileX;
    u8 targetTileY;
    u16 h12a : 3;
    u16 scriptVariantIndex : 5;
    u16 h12c : 8;
    u8 pad14[0x20 - 0x14];
    u32 animationAbilityId;
    u8 pad24[0x2c - 0x24];
    u16 h2c;
    u16 itemId;
    u16 h30;
    u8 pad32[2];
    u8 animationDirection;
    u8 b35;
    u16 overrideAbilityId;
    u32 actingUnit;
} ActionAnimationInputPrefixView;
typedef struct { u8 pad[0x1c]; float f1c; u8 pad2[4]; float f24; u8 pad3[0x3c - 0x28]; float f3c; u8 pad4[4]; float f44; u8 pad5[0x9e - 0x48]; u16 secondaryWeaponId; } ActionAnimationUnitResultPrefixView;
typedef struct { u8 *actor; u16 itemId; } ActionAnimationSoundTaskArguments;

extern u16 BattleVisual_GetEffectiveAbilityId(ActionAnimationInputPrefixView *actionContext);
extern u16 BattleVisual_GetStoredAbilityId(ActionAnimationInputPrefixView *actionContext);
extern ActionAnimationVisualEntryPrefixView *SystemData_GetAbilityVisualEntry(u32 abilityId);
extern void AbilityEntry_GetData(u32 abilityId);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u8 *UnitActor_FindByUnit(void *actorContext, u32 unit);
extern s32 UnitActor_IsHideMarked(u8 *unitActor);
extern s32 Unit_TestFlag(u32 unit, u32 flagIndex);
extern void UnitActor_QueueFadeByUnit(u32 unit, u32 stepCount, u32 fadeOut);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *actorContext, u32 unit);
extern void UnitActor_SetHideMark(u8 *unitActor, u32 hideMarked);
extern void UnitActor_SetVisible(u8 *unitActor, u32 visible);
extern void UnitActor_SetAnimationPaused(u8 *unitActor, u32 paused);
extern void BattleVisual_PlayFlaggedUnitEffects(ActionAnimationInputPrefixView *actionContext, ActionAnimationTaskPrefixView *yieldTask);
extern void BattleVisual_PlayAnimationAndUnitEffect(u32 unit, u32 animationId, u32 direction, ActionAnimationTaskPrefixView *yieldTask);
extern s32 BattleVisual_UsesReactionAbilityPresentation(ActionAnimationInputPrefixView *actionContext);
extern s32 Battle_UsesItemArcTargetResolution(u32 itemId, u32 abilityId);
extern s32 Battle_UsesTypeTwentyFourItemArrowCurve(u32 itemId, u32 abilityId);
extern ActionAnimationUnitResultPrefixView *Battle_GetPrimaryActionUnitList(ActionAnimationInputPrefixView *actionContext);
extern void Unit_GetTilePosition(u32 unit, u8 *tileXOut, u8 *tileYOut);
extern void Battle_LoadArrowFrameFromTilePositions(u32 sourceTileX, u32 sourceTileY, u32 targetTileX, u32 targetTileY, u32 useUnspecifiedDirection, ActionAnimationTaskPrefixView *yieldTask);
extern void Battle_LoadArrowFrameFromWorldPositions(u32 a, u32 b, u32 c, u32 d, u32 useUnspecifiedDirection, ActionAnimationTaskPrefixView *yieldTask);
extern float _fmul(float a, float b);
extern s32 _ffix(float a);
extern void *File_ReadAllocated(void *path, void *byteCountOut, ActionAnimationTaskPrefixView *yieldTask, u32 allocateFromHeap5);
extern void *ScriptVm_Create(void *program, u32 stackWordCapacity, void *nativeDispatcher);
extern void OS_SPrintf(void *destination, const void *format, u32 scriptVariantIndex);
extern const u8 gBattleMburstScriptPath[];
extern const u8 gBattleSpaScriptPathFmt[];
extern const u8 gBattleVisualActionAnimationScriptArgumentFormat[];
extern void BattleScript_DispatchNative(void);
extern u16 Map_ClassifyTileHeightDifference(u32 sourceTileX, u32 sourceTileY, u32 targetTileX, u32 targetTileY);
extern u32 UnitActor_PrepareWeaponAnimationLayers(void *actorContext, u8 *unitActor, u32 primaryItemId, u16 secondaryWeaponId, u16 abilityId, u8 tileHeightDifferenceClass, s32 useSecondaryWeaponLayers, ActionAnimationTaskPrefixView *yieldTask);
extern void ResourceHeap_EnsureAllocatedRegion(void);
extern s32 BattleVisual_UsesActionAnimationEffects(ActionAnimationInputPrefixView *actionContext);
extern void BattleVisual_RequestActionItemEffectResources(ActionAnimationInputPrefixView *actionContext, void *itemEffectResources);
extern s32 BattleVisual_AreEffectHandlesReadyOrAbsent(void *itemEffectResources);
extern void BattleVisual_CreateItemEffectInstances(ActionAnimationInputPrefixView *actionContext, void *itemEffectResources);
extern void UnitActor_QueueTurnByUnit(u32 unit, u32 direction, u32 turnStepDelay);
extern u32 UnitActor_PrepareAbilityAnimation(void *actorContext, u8 *unitActor, u32 itemId, u32 abilityId, u32 c, s32 *animationLayerChangeIssuedOut, ActionAnimationTaskPrefixView *yieldTask);
extern void UnitActor_QueueAnimationByUnit(u32 unit, u32 animationId, u32 direction, u8 commandFlags, u32 e);
extern void UnitActor_QueueAnimationWaitByUnit(u32 unit);
extern void *Task_Create(u32 a, void *taskFunction, u32 b, u32 c);
extern void BattleVisual_PlayActorAnimationSoundsTask(void *soundTask);
extern void *BattleScript_LoadProgramAndCreateVm(ActionAnimationTaskPrefixView *yieldTask, u32 scriptResourceId);
extern void ScriptVm_PushArguments(void *scriptVm, const void *argumentFormat, u32 a, u32 b);
extern s32 ScriptVm_CallFunction(void *scriptVm, u32 functionId, u32 preserveFrame);
extern u32 Efx_RequestMagicResource(u32 magicResourceId, u32 resourceVariant);
extern void Efx_WaitForHandleReadyOrAbsent(u32 effectHandle, ActionAnimationTaskPrefixView *yieldTask);
extern void Task_Kill(void *task);

#define WAIT_FREE() do { battleContext->presentationTask->yieldCallback(1); } while (*(s32 *)(Battle_GetContext() + 0x3000 + 0xdd0) != 0)
#define WAIT_LOAD(n) goto c##n; b##n: battleContext->presentationTask->yieldCallback(1); c##n: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, actionContext->actingUnit) == 0) goto b##n;

u32 BattleVisual_PrepareAndPlayActionAnimations(ActionAnimationBattleContextPrefixView *battleContext, ActionAnimationInputPrefixView *actionContext, ActionAnimationResourceStorage *animationResources)
{
    struct { u8 unitTilePositionBytes[4]; s32 variantScriptByteCount; u32 fixedScriptByteCount; s32 animationLayerChangeIssued; ActionAnimationSoundTaskArguments soundTaskArguments; u8 scriptPathBuffer[0x40]; } animationWorkspace;
    void *animationSoundTask;
    ActionAnimationVisualEntryPrefixView *abilityVisualEntry;
    u8 *actingUnitActor;
    u32 visualAbilityId;

    animationWorkspace.animationLayerChangeIssued = 0;
    visualAbilityId = BattleVisual_GetEffectiveAbilityId(actionContext);
    if (actionContext->h2c & 0x10) visualAbilityId = actionContext->overrideAbilityId;
    abilityVisualEntry = SystemData_GetAbilityVisualEntry(visualAbilityId);
    MI_CpuFill8(animationResources, 0, 0xa0);
    *(u32 *)animationResources->itemEffectResourceStorage = 0;
    animationSoundTask = 0;
    if (actionContext->actingUnit != 0) {
        actingUnitActor = UnitActor_FindByUnit((u8 *)battleContext + 0x1b8 + 0x9c00, actionContext->actingUnit);
        if (UnitActor_IsHideMarked(actingUnitActor) != 0) {
            if (Unit_TestFlag(actionContext->actingUnit, 0xe) == 0) {
                UnitActor_QueueFadeByUnit(actionContext->actingUnit, 0x10, 1);
                WAIT_LOAD(1)
                UnitActor_SetHideMark(actingUnitActor, 0);
                UnitActor_SetVisible(actingUnitActor, 1);
                UnitActor_QueueFadeByUnit(actionContext->actingUnit, 0x10, 0);
                WAIT_LOAD(2)
                UnitActor_SetAnimationPaused(actingUnitActor, 1);
            }
        }
    }
    BattleVisual_PlayFlaggedUnitEffects(actionContext, battleContext->presentationTask);
    if (actionContext->h2c & 4) BattleVisual_PlayAnimationAndUnitEffect(actionContext->actingUnit, 3, actionContext->animationDirection, battleContext->presentationTask);
    if (BattleVisual_UsesReactionAbilityPresentation(actionContext) != 0) goto end;
    if (Battle_UsesItemArcTargetResolution(actionContext->itemId, visualAbilityId) != 0) {
        ActionAnimationUnitResultPrefixView *arrowUnitResult = Battle_GetPrimaryActionUnitList(actionContext);
        if (arrowUnitResult == 0) {
            Unit_GetTilePosition(actionContext->actingUnit, &animationWorkspace.unitTilePositionBytes[3], &animationWorkspace.unitTilePositionBytes[2]);
            Battle_LoadArrowFrameFromTilePositions(animationWorkspace.unitTilePositionBytes[3], animationWorkspace.unitTilePositionBytes[2], actionContext->targetTileX, actionContext->targetTileY, 0, battleContext->presentationTask);
        } else {
            s32 v0 = _ffix(_fmul(100.0f, arrowUnitResult->f1c));
            s32 v1 = _ffix(_fmul(100.0f, arrowUnitResult->f24));
            s32 v2 = _ffix(_fmul(100.0f, arrowUnitResult->f3c));
            s32 v3 = _ffix(_fmul(100.0f, arrowUnitResult->f44));
            Battle_LoadArrowFrameFromWorldPositions((s16)v0, (s16)v1, (s16)v2, (s16)v3, 0, battleContext->presentationTask);
        }
    } else if (Battle_UsesTypeTwentyFourItemArrowCurve(actionContext->itemId, visualAbilityId) != 0) {
        Battle_LoadArrowFrameFromTilePositions(0, 0, 0, 0, 1, battleContext->presentationTask);
    }
    if (actionContext->b35 != 7 && actionContext->b35 != 8) goto notgame;
    animationResources->animationScriptVm = ScriptVm_Create(File_ReadAllocated((void *)gBattleMburstScriptPath, &animationWorkspace.fixedScriptByteCount, battleContext->presentationTask, 1), 0x800, BattleScript_DispatchNative);
    goto afterstr;
notgame:
    {
        u32 scriptVariantIndex = actionContext->scriptVariantIndex;
        if (scriptVariantIndex != 0 && scriptVariantIndex <= 4) {
            OS_SPrintf(animationWorkspace.scriptPathBuffer, gBattleSpaScriptPathFmt, scriptVariantIndex);
            animationResources->animationScriptVm = ScriptVm_Create(File_ReadAllocated(animationWorkspace.scriptPathBuffer, &animationWorkspace.variantScriptByteCount, battleContext->presentationTask, 1), 0x800, BattleScript_DispatchNative);
        }
    }
afterstr:
    animationResources->weaponAnimationId = 0xff;
    if (actionContext->actingUnit != 0 && actionContext->b35 != 4 && actionContext->b35 != 5 && actionContext->b35 != 6) {
        u8 *weaponAnimationActor = UnitActor_FindByUnit((u8 *)battleContext + 0x1b8 + 0x9c00, actionContext->actingUnit);
        u16 secondaryWeaponId;
        ActionAnimationUnitResultPrefixView *primaryUnitResult;
        Unit_GetTilePosition(actionContext->actingUnit, &animationWorkspace.unitTilePositionBytes[1], &animationWorkspace.unitTilePositionBytes[0]);
        animationResources->tileHeightDifferenceClass = Map_ClassifyTileHeightDifference(animationWorkspace.unitTilePositionBytes[1], animationWorkspace.unitTilePositionBytes[0], actionContext->targetTileX, actionContext->targetTileY);
        secondaryWeaponId = 0;
        primaryUnitResult = Battle_GetPrimaryActionUnitList(actionContext);
        if (primaryUnitResult != 0) {
            if (actionContext->b35 == 1) secondaryWeaponId = primaryUnitResult->secondaryWeaponId;
        }
        if ((actionContext->h2c & 1) && actionContext->h30 == 0x340) {
            animationResources->weaponAnimationId = 0xfffe;
        } else {
            u32 useSecondaryWeaponLayers = actionContext->b35 == 1;
            u16 storedAbilityId = BattleVisual_GetStoredAbilityId(actionContext);
            animationResources->weaponAnimationId = UnitActor_PrepareWeaponAnimationLayers((u8 *)battleContext + 0x1b8 + 0x9c00, weaponAnimationActor, actionContext->itemId, secondaryWeaponId, storedAbilityId, (u8)animationResources->tileHeightDifferenceClass, useSecondaryWeaponLayers, battleContext->presentationTask);
        }
        if (abilityVisualEntry->waitForItemEffectResources) {
            ResourceHeap_EnsureAllocatedRegion();
            if (abilityVisualEntry->weaponAnimationOperation == 0xffff || abilityVisualEntry->weaponAnimationOperation == 0xfffd) {
                if (BattleVisual_UsesActionAnimationEffects(actionContext) != 0) BattleVisual_RequestActionItemEffectResources(actionContext, animationResources->itemEffectResourceStorage);
            }
            do { battleContext->presentationTask->yieldCallback(1); } while (BattleVisual_AreEffectHandlesReadyOrAbsent(animationResources->itemEffectResourceStorage) == 0);
        }
        if (abilityVisualEntry->weaponAnimationOperation == 0xffff || abilityVisualEntry->weaponAnimationOperation == 0xfffd) {
            WAIT_FREE();
            battleContext->presentationTask->yieldCallback(1);
            BattleVisual_CreateItemEffectInstances(actionContext, animationResources->itemEffectResourceStorage);
            battleContext->presentationTask->yieldCallback(1);
        }
        if (actionContext->animationAbilityId == 0) {
            UnitActor_QueueTurnByUnit(actionContext->actingUnit, actionContext->animationDirection, 4);
            do { battleContext->presentationTask->yieldCallback(1); } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, actionContext->actingUnit) == 0);
            WAIT_FREE();
            return 0;
        }
    }
    {
        u32 abilityAnimationId;
        AbilityEntry_GetData((u16)actionContext->animationAbilityId);
        actingUnitActor = UnitActor_FindByUnit((u8 *)battleContext + 0x1b8 + 0x9c00, actionContext->actingUnit);
        if (actingUnitActor != 0 && actionContext->b35 != 4 && actionContext->b35 != 5 && actionContext->b35 != 6) {
            if ((actionContext->h2c & 1) && actionContext->h30 == 0x340) {
                abilityAnimationId = 7;
            } else {
                abilityAnimationId = UnitActor_PrepareAbilityAnimation((u8 *)battleContext + 0x1b8 + 0x9c00, actingUnitActor, actionContext->itemId, (u16)actionContext->animationAbilityId, BattleVisual_GetStoredAbilityId(actionContext), &animationWorkspace.animationLayerChangeIssued, battleContext->presentationTask);
            }
        } else {
            abilityAnimationId = 0xff;
        }
        if (actionContext->actingUnit != 0) UnitActor_QueueTurnByUnit(actionContext->actingUnit, actionContext->animationDirection, 4);
        if (abilityAnimationId != 0xff) {
            u8 *animationSoundActor;
            WAIT_FREE();
            do { battleContext->presentationTask->yieldCallback(1); } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, actionContext->actingUnit) == 0);
            if (actionContext->b35 != 4 && actionContext->b35 != 5 && actionContext->b35 != 6) {
                void *createdSoundTask;
                u8 *soundTaskStartContext;
                animationSoundActor = UnitActor_FindByUnit((u8 *)battleContext + 0x1b8 + 0x9c00, actionContext->actingUnit);
                UnitActor_QueueAnimationByUnit(actionContext->actingUnit, abilityAnimationId, actionContext->animationDirection, animationWorkspace.animationLayerChangeIssued != 0 ? 0x40 : 0, 0);
                goto cA;
bA: battleContext->presentationTask->yieldCallback(1);
cA: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, actionContext->actingUnit) == 0) goto bA;
                UnitActor_QueueAnimationWaitByUnit(actionContext->actingUnit);
                soundTaskStartContext = Battle_GetContext();
                *(s8 *)(soundTaskStartContext + 0xc000 + 0x93c) = *(s8 *)(soundTaskStartContext + 0xc900 + 0x3c) + 1;
                createdSoundTask = Task_Create(0xc, BattleVisual_PlayActorAnimationSoundsTask, 0x400, 0xa9);
                ((ActionAnimationSoundTaskArguments **)createdSoundTask)[2] = &animationWorkspace.soundTaskArguments;
                animationWorkspace.soundTaskArguments.actor = animationSoundActor;
                animationSoundTask = createdSoundTask;
                animationWorkspace.soundTaskArguments.itemId = actionContext->itemId;
            }
        }
    }
    if (actionContext->b35 != 7 && actionContext->b35 != 8 && abilityVisualEntry->animationScriptResourceId != 0) {
        if (BattleVisual_UsesActionAnimationEffects(actionContext) != 0) animationResources->animationScriptVm = BattleScript_LoadProgramAndCreateVm(battleContext->presentationTask, abilityVisualEntry->animationScriptResourceId);
    }
    animationResources->magicEffectHandle = 0;
    if (abilityVisualEntry->magicResourceId != 0 && BattleVisual_UsesActionAnimationEffects(actionContext) != 0) {
        ActionAnimationScriptVmPrefixView *animationScriptVm = animationResources->animationScriptVm;
        u32 magicResourceVariant = abilityVisualEntry->magicResourceVariant;
        if (animationScriptVm != 0) {
            animationScriptVm->nativeDispatcher = BattleScript_DispatchNative;
            ScriptVm_PushArguments(animationResources->animationScriptVm, gBattleVisualActionAnimationScriptArgumentFormat, actionContext->actingUnit, actionContext->animationDirection);
            {
                s32 scriptEntryResult = ScriptVm_CallFunction(animationResources->animationScriptVm, 0, 1);
                if (scriptEntryResult > 0) magicResourceVariant = (u8)scriptEntryResult;
            }
        }
        if (actionContext->b35 == 5) animationResources->magicEffectHandle = Efx_RequestMagicResource(0x80, magicResourceVariant);
        else if (actionContext->b35 == 6) animationResources->magicEffectHandle = Efx_RequestMagicResource(0x146, magicResourceVariant);
        else animationResources->magicEffectHandle = Efx_RequestMagicResource(abilityVisualEntry->magicResourceId, magicResourceVariant);
    }
    if (animationResources->magicEffectHandle != 0) Efx_WaitForHandleReadyOrAbsent(animationResources->magicEffectHandle, battleContext->presentationTask);
    WAIT_FREE();
    if (actionContext->actingUnit != 0) {
        do { battleContext->presentationTask->yieldCallback(1); } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, actionContext->actingUnit) == 0);
    }
    if (animationSoundTask != 0) {
        u8 *soundTaskEndContext;
        battleContext->presentationTask->yieldCallback(1);
        Task_Kill(animationSoundTask);
        soundTaskEndContext = Battle_GetContext();
        *(s8 *)(soundTaskEndContext + 0xc000 + 0x93c) = *(s8 *)(soundTaskEndContext + 0xc900 + 0x3c) - 1;
    }
end:
    return animationResources->magicEffectHandle;
}
