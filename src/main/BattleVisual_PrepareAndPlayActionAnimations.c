#include "ability_data.h"
#include "battle_context.h"
#include "battle_action.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off

typedef struct {
    u32 magicEffectHandle;
    u16 weaponAnimationId;
    u16 tileHeightDifferenceClass;
    void *animationScriptVm;
    u8 itemEffectResourceStorage[0x94];
} ActionAnimationResourceStorage;
#include "script_vm.h"
typedef struct { u8 *actor; u16 itemId; } ActionAnimationSoundTaskArguments;

extern u16 BattleVisual_GetEffectiveAbilityId(BattleActionResult *actionContext);
extern u16 BattleVisual_GetStoredAbilityId(BattleActionResult *actionContext);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern u8 *UnitActor_FindByUnit(void *actorContext, u32 unit);
extern s32 UnitActor_IsHideMarked(u8 *unitActor);
extern s32 Unit_TestFlag(u32 unit, u32 flagIndex);
extern void UnitActor_QueueFadeByUnit(u32 unit, u32 stepCount, u32 fadeOut);
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *actorContext, u32 unit);
extern void UnitActor_SetHideMark(u8 *unitActor, u32 hideMarked);
extern void UnitActor_SetVisible(u8 *unitActor, u32 visible);
extern void UnitActor_SetAnimationPaused(u8 *unitActor, u32 paused);
extern void BattleVisual_PlayFlaggedUnitEffects(BattleActionResult *actionContext, BattleTask *yieldTask);
extern void BattleVisual_PlayAnimationAndUnitEffect(u32 unit, u32 animationId, u32 direction, BattleTask *yieldTask);
extern s32 BattleVisual_UsesReactionAbilityPresentation(BattleActionResult *actionContext);
extern s32 Battle_UsesItemArcTargetResolution(u32 itemId, u32 abilityId);
extern s32 Battle_UsesTypeTwentyFourItemArrowCurve(u32 itemId, u32 abilityId);
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *actionContext);
extern void Unit_GetTilePosition(u32 unit, u8 *tileXOut, u8 *tileYOut);
extern void Battle_LoadArrowFrameFromTilePositions(u32 sourceTileX, u32 sourceTileY, u32 targetTileX, u32 targetTileY, u32 useUnspecifiedDirection, BattleTask *yieldTask);
extern void Battle_LoadArrowFrameFromWorldPositions(u32 startWorldX, u32 startWorldZ, u32 endWorldX, u32 endWorldZ, u32 useUnspecifiedDirection, BattleTask *yieldTask);
extern float _fmul(float a, float b);
extern s32 _ffix(float a);
extern void *File_ReadAllocated(void *path, void *byteCountOut, BattleTask *yieldTask, u32 allocateFromHeap5);
extern void OS_SPrintf(void *destination, const void *format, u32 scriptVariantIndex);
extern const u8 gBattleMburstScriptPath[];
extern const u8 gBattleSpaScriptPathFmt[];
extern const u8 gBattleVisualActionAnimationScriptArgumentFormat[];
extern ScriptVmNativeFunction BattleScript_DispatchNative;
extern u16 Map_ClassifyTileHeightDifference(u32 sourceTileX, u32 sourceTileY, u32 targetTileX, u32 targetTileY);
extern u32 UnitActor_PrepareWeaponAnimationLayers(void *actorContext, u8 *unitActor, u32 primaryItemId, u16 secondaryWeaponId, u16 abilityId, u8 tileHeightDifferenceClass, s32 useSecondaryWeaponLayers, BattleTask *yieldTask);
extern void ResourceHeap_EnsureAllocatedRegion(void);
extern s32 BattleVisual_UsesActionAnimationEffects(BattleActionResult *actionContext);
extern void BattleVisual_RequestActionItemEffectResources(BattleActionResult *actionContext, void *itemEffectResources);
extern s32 BattleVisual_AreEffectHandlesReadyOrAbsent(void *itemEffectResources);
extern void BattleVisual_CreateItemEffectInstances(BattleActionResult *actionContext, void *itemEffectResources);
extern void UnitActor_QueueTurnByUnit(u32 unit, u32 direction, u32 turnStepDelay);
extern u32 UnitActor_PrepareAbilityAnimation(void *actorContext, u8 *unitActor, u32 itemId, u32 abilityId, u32 unused, s32 *animationLayerChangeIssuedOut, BattleTask *yieldTask);
extern void UnitActor_QueueAnimationByUnit(u32 unit, u32 animationId, u32 direction, u8 commandFlags, u32 forceCacheCleanup);
extern void UnitActor_QueueAnimationWaitByUnit(u32 unit);
extern void *Task_Create(u32 heapId, void *taskFunction, u32 stackByteCount, u32 taskId);
extern void BattleVisual_PlayActorAnimationSoundsTask(void *soundTask);
extern void *BattleScript_LoadProgramAndCreateVm(BattleTask *yieldTask, u32 scriptResourceId);
extern u32 Efx_RequestMagicResource(u32 magicResourceId, u32 resourceVariant);
extern void Efx_WaitForHandleReadyOrAbsent(u32 effectHandle, BattleTask *yieldTask);
extern void Task_Kill(void *task);

#define WAIT_FREE() do { battleContext->task->yield(1); } while (Battle_GetContext()->spriteResourceCache.pendingLoads != 0)
#define WAIT_LOAD(n) goto c##n; b##n: battleContext->task->yield(1); c##n: if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, actionContext->actingUnit) == 0) goto b##n;

u32 BattleVisual_PrepareAndPlayActionAnimations(BattleContext *battleContext, BattleActionResult *actionContext, ActionAnimationResourceStorage *animationResources)
{
    struct { u8 unitTilePositionBytes[4]; s32 variantScriptByteCount; u32 fixedScriptByteCount; s32 animationLayerChangeIssued; ActionAnimationSoundTaskArguments soundTaskArguments; u8 scriptPathBuffer[0x40]; } animationWorkspace;
    void *animationSoundTask;
    AbilityVisualEntry *abilityVisualEntry;
    u8 *actingUnitActor;
    u32 visualAbilityId;

    animationWorkspace.animationLayerChangeIssued = 0;
    visualAbilityId = BattleVisual_GetEffectiveAbilityId(actionContext);
    if (actionContext->actionResultFlags & 0x10) visualAbilityId = actionContext->replacementAbilityId;
    abilityVisualEntry = SystemData_GetAbilityVisualEntry(visualAbilityId);
    MI_CpuFill8(animationResources, 0, 0xa0);
    *(u32 *)animationResources->itemEffectResourceStorage = 0;
    animationSoundTask = 0;
    if (actionContext->actingUnit != 0) {
        actingUnitActor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, actionContext->actingUnit);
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
    BattleVisual_PlayFlaggedUnitEffects(actionContext, battleContext->task);
    if (actionContext->actionResultFlags & 4) BattleVisual_PlayAnimationAndUnitEffect(actionContext->actingUnit, 3, actionContext->facingDirection, battleContext->task);
    if (BattleVisual_UsesReactionAbilityPresentation(actionContext) != 0) goto end;
    if (Battle_UsesItemArcTargetResolution(actionContext->primaryWeaponId, visualAbilityId) != 0) {
        BattleUnitResult *arrowUnitResult = Battle_GetPrimaryActionUnitList(actionContext);
        if (arrowUnitResult == 0) {
            Unit_GetTilePosition(actionContext->actingUnit, &animationWorkspace.unitTilePositionBytes[3], &animationWorkspace.unitTilePositionBytes[2]);
            Battle_LoadArrowFrameFromTilePositions(animationWorkspace.unitTilePositionBytes[3], animationWorkspace.unitTilePositionBytes[2], actionContext->descriptor.targetTileX, actionContext->descriptor.targetTileY, 0, battleContext->task);
        } else {
            s32 startWorldX = _ffix(_fmul(100.0f, arrowUnitResult->itemArc.points[0].x));
            s32 startWorldZ = _ffix(_fmul(100.0f, arrowUnitResult->itemArc.points[0].z));
            s32 endWorldX = _ffix(_fmul(100.0f, arrowUnitResult->itemArc.points[2].x));
            s32 endWorldZ = _ffix(_fmul(100.0f, arrowUnitResult->itemArc.points[2].z));
            Battle_LoadArrowFrameFromWorldPositions((s16)startWorldX, (s16)startWorldZ, (s16)endWorldX, (s16)endWorldZ, 0, battleContext->task);
        }
    } else if (Battle_UsesTypeTwentyFourItemArrowCurve(actionContext->primaryWeaponId, visualAbilityId) != 0) {
        Battle_LoadArrowFrameFromTilePositions(0, 0, 0, 0, 1, battleContext->task);
    }
    if (actionContext->actionPresentationMode != 7 && actionContext->actionPresentationMode != 8) goto notgame;
    animationResources->animationScriptVm = ScriptVm_Create(File_ReadAllocated((void *)gBattleMburstScriptPath, &animationWorkspace.fixedScriptByteCount, battleContext->task, 1), 0x800, BattleScript_DispatchNative);
    goto afterstr;
notgame:
    {
        u32 scriptVariantIndex = actionContext->descriptor.commandId;
        if (scriptVariantIndex != 0 && scriptVariantIndex <= 4) {
            OS_SPrintf(animationWorkspace.scriptPathBuffer, gBattleSpaScriptPathFmt, scriptVariantIndex);
            animationResources->animationScriptVm = ScriptVm_Create(File_ReadAllocated(animationWorkspace.scriptPathBuffer, &animationWorkspace.variantScriptByteCount, battleContext->task, 1), 0x800, BattleScript_DispatchNative);
        }
    }
afterstr:
    animationResources->weaponAnimationId = 0xff;
    if (actionContext->actingUnit != 0 && actionContext->actionPresentationMode != 4 && actionContext->actionPresentationMode != 5 && actionContext->actionPresentationMode != 6) {
        u8 *weaponAnimationActor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, actionContext->actingUnit);
        u16 secondaryWeaponId;
        BattleUnitResult *primaryUnitResult;
        Unit_GetTilePosition(actionContext->actingUnit, &animationWorkspace.unitTilePositionBytes[1], &animationWorkspace.unitTilePositionBytes[0]);
        animationResources->tileHeightDifferenceClass = Map_ClassifyTileHeightDifference(animationWorkspace.unitTilePositionBytes[1], animationWorkspace.unitTilePositionBytes[0], actionContext->descriptor.targetTileX, actionContext->descriptor.targetTileY);
        secondaryWeaponId = 0;
        primaryUnitResult = Battle_GetPrimaryActionUnitList(actionContext);
        if (primaryUnitResult != 0) {
            if (actionContext->actionPresentationMode == 1) secondaryWeaponId = primaryUnitResult->steps[1].weaponId;
        }
        if ((actionContext->actionResultFlags & 1) && actionContext->reactionAbilityId == 0x340) {
            animationResources->weaponAnimationId = 0xfffe;
        } else {
            u32 useSecondaryWeaponLayers = actionContext->actionPresentationMode == 1;
            u16 storedAbilityId = BattleVisual_GetStoredAbilityId(actionContext);
            animationResources->weaponAnimationId = UnitActor_PrepareWeaponAnimationLayers((u8 *)&battleContext->actorManager, weaponAnimationActor, actionContext->primaryWeaponId, secondaryWeaponId, storedAbilityId, (u8)animationResources->tileHeightDifferenceClass, useSecondaryWeaponLayers, battleContext->task);
        }
        if (abilityVisualEntry->hasItemEffect) {
            ResourceHeap_EnsureAllocatedRegion();
            if (abilityVisualEntry->weaponAnimationOperation == 0xffff || abilityVisualEntry->weaponAnimationOperation == 0xfffd) {
                if (BattleVisual_UsesActionAnimationEffects(actionContext) != 0) BattleVisual_RequestActionItemEffectResources(actionContext, animationResources->itemEffectResourceStorage);
            }
            do { battleContext->task->yield(1); } while (BattleVisual_AreEffectHandlesReadyOrAbsent(animationResources->itemEffectResourceStorage) == 0);
        }
        if (abilityVisualEntry->weaponAnimationOperation == 0xffff || abilityVisualEntry->weaponAnimationOperation == 0xfffd) {
            WAIT_FREE();
            battleContext->task->yield(1);
            BattleVisual_CreateItemEffectInstances(actionContext, animationResources->itemEffectResourceStorage);
            battleContext->task->yield(1);
        }
        if (actionContext->descriptor.abilityArgument == 0) {
            UnitActor_QueueTurnByUnit(actionContext->actingUnit, actionContext->facingDirection, 4);
            do { battleContext->task->yield(1); } while (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, actionContext->actingUnit) == 0);
            WAIT_FREE();
            return 0;
        }
    }
    {
        u32 abilityAnimationId;
        AbilityEntry_GetData((u16)actionContext->descriptor.abilityArgument);
        actingUnitActor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, actionContext->actingUnit);
        if (actingUnitActor != 0 && actionContext->actionPresentationMode != 4 && actionContext->actionPresentationMode != 5 && actionContext->actionPresentationMode != 6) {
            if ((actionContext->actionResultFlags & 1) && actionContext->reactionAbilityId == 0x340) {
                abilityAnimationId = 7;
            } else {
                abilityAnimationId = UnitActor_PrepareAbilityAnimation((u8 *)&battleContext->actorManager, actingUnitActor, actionContext->primaryWeaponId, (u16)actionContext->descriptor.abilityArgument, BattleVisual_GetStoredAbilityId(actionContext), &animationWorkspace.animationLayerChangeIssued, battleContext->task);
            }
        } else {
            abilityAnimationId = 0xff;
        }
        if (actionContext->actingUnit != 0) UnitActor_QueueTurnByUnit(actionContext->actingUnit, actionContext->facingDirection, 4);
        if (abilityAnimationId != 0xff) {
            u8 *animationSoundActor;
            WAIT_FREE();
            do { battleContext->task->yield(1); } while (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, actionContext->actingUnit) == 0);
            if (actionContext->actionPresentationMode != 4 && actionContext->actionPresentationMode != 5 && actionContext->actionPresentationMode != 6) {
                void *createdSoundTask;
                BattleContext *soundTaskStartContext;
                animationSoundActor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, actionContext->actingUnit);
                UnitActor_QueueAnimationByUnit(actionContext->actingUnit, abilityAnimationId, actionContext->facingDirection, animationWorkspace.animationLayerChangeIssued != 0 ? 0x40 : 0, 0);
                goto cA;
bA: battleContext->task->yield(1);
cA: if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, actionContext->actingUnit) == 0) goto bA;
                UnitActor_QueueAnimationWaitByUnit(actionContext->actingUnit);
                soundTaskStartContext = Battle_GetContext();
                soundTaskStartContext->runtimeActivityCount = soundTaskStartContext->runtimeActivityCount + 1;
                createdSoundTask = Task_Create(0xc, BattleVisual_PlayActorAnimationSoundsTask, 0x400, 0xa9);
                ((ActionAnimationSoundTaskArguments **)createdSoundTask)[2] = &animationWorkspace.soundTaskArguments;
                animationWorkspace.soundTaskArguments.actor = animationSoundActor;
                animationSoundTask = createdSoundTask;
                animationWorkspace.soundTaskArguments.itemId = actionContext->primaryWeaponId;
            }
        }
    }
    if (actionContext->actionPresentationMode != 7 && actionContext->actionPresentationMode != 8 && abilityVisualEntry->scriptId != 0) {
        if (BattleVisual_UsesActionAnimationEffects(actionContext) != 0) animationResources->animationScriptVm = BattleScript_LoadProgramAndCreateVm(battleContext->task, abilityVisualEntry->scriptId);
    }
    animationResources->magicEffectHandle = 0;
    if (abilityVisualEntry->magicResourceId != 0 && BattleVisual_UsesActionAnimationEffects(actionContext) != 0) {
        ScriptVm *animationScriptVm = animationResources->animationScriptVm;
        u32 magicResourceVariant = abilityVisualEntry->magicResourceVariant;
        if (animationScriptVm != 0) {
            animationScriptVm->nativeCallback = BattleScript_DispatchNative;
            ScriptVm_PushArguments(animationResources->animationScriptVm, gBattleVisualActionAnimationScriptArgumentFormat, actionContext->actingUnit, actionContext->facingDirection);
            {
                s32 scriptEntryResult = ScriptVm_CallFunction(animationResources->animationScriptVm, 0, 1);
                if (scriptEntryResult > 0) magicResourceVariant = (u8)scriptEntryResult;
            }
        }
        if (actionContext->actionPresentationMode == 5) animationResources->magicEffectHandle = Efx_RequestMagicResource(0x80, magicResourceVariant);
        else if (actionContext->actionPresentationMode == 6) animationResources->magicEffectHandle = Efx_RequestMagicResource(0x146, magicResourceVariant);
        else animationResources->magicEffectHandle = Efx_RequestMagicResource(abilityVisualEntry->magicResourceId, magicResourceVariant);
    }
    if (animationResources->magicEffectHandle != 0) Efx_WaitForHandleReadyOrAbsent(animationResources->magicEffectHandle, battleContext->task);
    WAIT_FREE();
    if (actionContext->actingUnit != 0) {
        do { battleContext->task->yield(1); } while (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, actionContext->actingUnit) == 0);
    }
    if (animationSoundTask != 0) {
        BattleContext *soundTaskEndContext;
        battleContext->task->yield(1);
        Task_Kill(animationSoundTask);
        soundTaskEndContext = Battle_GetContext();
        soundTaskEndContext->runtimeActivityCount = soundTaskEndContext->runtimeActivityCount - 1;
    }
end:
    return animationResources->magicEffectHandle;
}
