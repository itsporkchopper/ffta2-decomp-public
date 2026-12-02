#include "ability_data.h"
#include "battle_context.h"
#include "battle_action.h"
typedef struct { u8 equipmentBackupStorage[0xc]; u8 resourceStorage[0xa0]; } ActionPresentationWorkspace;
extern void SpriteAnim_SetUnsortedDrawEnabled(void *, s32);
extern BattleContext *Battle_GetContext(void);
extern void MI_CpuCopy8(void *, void *, s32);
extern void Unit_ClearEquippedWeapons(u32);
extern void MI_CpuFill8(void *, s32, s32);
extern void BattleVisual_PrepareAndPlayActionAnimations(BattleContext *, BattleActionResult *, void *);
extern s32 BattleVisual_UsesReactionAbilityPresentation(BattleActionResult *);
extern void BattleVisual_RunReactionAbilityPresentation(BattleContext *, BattleActionResult *);
extern s32 BattleVisual_UsesActionAnimationEffects(BattleActionResult *);
extern void BattleVisual_RunActionAnimationEffects(BattleContext *, BattleActionResult *, void *);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
extern void BattleVisual_RequestItemEffectHandleReleases(void *);
extern void BattleVisual_QueueAnimationAndWaitForQueues(BattleContext *, BattleActionResult *);
extern void Battle_ClearArrowFrameAndInstances(void);
extern s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void);
extern void BattleVisual_ReleaseDisplayRuntime(void);
extern void BattleVisual_PruneActorAnimationCaches(void);
extern void Battle_StartActorResourceRefreshTask(void);
extern s32 Battle_IsActorResourceRefreshTaskAbsent(void);
extern void BattleVisual_AllocateAndFreeLargestHeap6Block(void);
extern void BattleVisual_EnsureDisplayRuntime(void *);
void BattleVisual_RunActionPresentation(BattleContext *battleContext, BattleActionResult *actionContext)
{
    ActionPresentationWorkspace workspace;
    AbilityVisualEntry *visualDefinition;
    s32 queuesEmpty;
    SpriteAnim_SetUnsortedDrawEnabled(&battleContext->spriteAnimManager, 0);
    visualDefinition = SystemData_GetAbilityVisualEntry((u16)actionContext->descriptor.abilityId);
    if (visualDefinition->scriptId != 0) {
        u8 *battleContextBytes = (u8 *)(s32)Battle_GetContext();
        *(s8 *)(battleContextBytes + 0xc93c) = *(s8 *)(battleContextBytes + 0xc93c) + 1;
    }
    if (actionContext->actingUnit != 0) {
        MI_CpuCopy8((u8 *)actionContext->actingUnit + 0x44, &workspace.equipmentBackupStorage, 10);
        if (actionContext->actionResultFlags & 0x40) {
            Unit_ClearEquippedWeapons(actionContext->actingUnit);
        }
    }
    MI_CpuFill8(&workspace.resourceStorage, 0, 0xa0);
    BattleVisual_PrepareAndPlayActionAnimations(battleContext, actionContext, &workspace.resourceStorage);
    if (BattleVisual_UsesReactionAbilityPresentation(actionContext) != 0) {
        BattleVisual_RunReactionAbilityPresentation(battleContext, actionContext);
    } else if (BattleVisual_UsesActionAnimationEffects(actionContext) != 0) {
        BattleVisual_RunActionAnimationEffects(battleContext, actionContext, &workspace.resourceStorage);
    }
    do {
        do {
            battleContext->task->yield(1);
        } while (Battle_GetContext()->spriteResourceCache.pendingLoads != 0);
        if (Battle_GetContext() == 0) {
            queuesEmpty = 1;
        } else {
            queuesEmpty = UnitActor_AreAllQueuesEmpty((s32)&Battle_GetContext()->actorManager);
        }
    } while (queuesEmpty == 0);
    BattleVisual_RequestItemEffectHandleReleases(&workspace.resourceStorage[0xc]);
    BattleVisual_QueueAnimationAndWaitForQueues(battleContext, actionContext);
    Battle_ClearArrowFrameAndInstances();
    do {
        do {
            battleContext->task->yield(1);
        } while (Battle_GetContext()->spriteResourceCache.pendingLoads != 0);
        if (Battle_GetContext() == 0) {
            queuesEmpty = 1;
        } else {
            queuesEmpty = UnitActor_AreAllQueuesEmpty((s32)&Battle_GetContext()->actorManager);
        }
    } while (queuesEmpty == 0);
    for (;;) {
        if (BattleVisual_IsActiveDisplayListEmptyOrAbsent() != 0) break;
        battleContext->task->yield(1);
    }
    BattleVisual_ReleaseDisplayRuntime();
    if (actionContext->actingUnit != 0 && (actionContext->actionResultFlags & 0x40)) {
        MI_CpuCopy8(&workspace.equipmentBackupStorage, (u8 *)actionContext->actingUnit + 0x44, 10);
    }
    if (visualDefinition->scriptId != 0) {
        u8 *battleContextBytes = (u8 *)(s32)Battle_GetContext();
        *(s8 *)(battleContextBytes + 0xc93c) = *(s8 *)(battleContextBytes + 0xc93c) - 1;
    }
    SpriteAnim_SetUnsortedDrawEnabled(&battleContext->spriteAnimManager, 1);
    goto c1;
b1:
    battleContext->task->yield(1);
c1:
    if (Battle_GetContext()->spriteResourceCache.pendingLoads != 0) goto b1;
    BattleVisual_PruneActorAnimationCaches();
    Battle_StartActorResourceRefreshTask();
    goto c2;
b2:
    battleContext->task->yield(1);
c2:
    if (Battle_IsActorResourceRefreshTaskAbsent() == 0) goto b2;
    BattleVisual_AllocateAndFreeLargestHeap6Block();
    BattleVisual_EnsureDisplayRuntime(battleContext->task);
}
