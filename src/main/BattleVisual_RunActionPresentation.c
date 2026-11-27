#include "types.h"
typedef struct { u8 pad[0xc]; void (*yield)(s32); } PresentationTaskAccess;
typedef struct { u8 pad0[0x3dec]; u8 f3dec[0x10]; u8 pad[0xc000 + 0x90c - 0x3dfc]; PresentationTaskAccess *task; } ActionPresentationContextAccess;
typedef struct { u8 pad[0x1c]; u32 f1c; u8 pad2[0xc]; u16 f2c; u8 pad3[0xa]; u8 *unit; } ActionPresentationInputAccess;
typedef struct { u8 pad[0x14]; u16 scriptId; } ActionScriptResourceAccess;
typedef struct { u8 equipmentBackupStorage[0xc]; u8 resourceStorage[0xa0]; } ActionPresentationWorkspace;
extern void SpriteAnim_SetUnsortedDrawEnabled(void *, s32);
extern ActionScriptResourceAccess *SystemData_GetAbilityVisualEntry(u32);
extern s32 Battle_GetContext(void);
extern void MI_CpuCopy8(void *, void *, s32);
extern void Unit_ClearEquippedWeapons(void *);
extern void MI_CpuFill8(void *, s32, s32);
extern void BattleVisual_PrepareAndPlayActionAnimations(ActionPresentationContextAccess *, ActionPresentationInputAccess *, void *);
extern s32 BattleVisual_UsesReactionAbilityPresentation(ActionPresentationInputAccess *);
extern void BattleVisual_RunReactionAbilityPresentation(ActionPresentationContextAccess *, ActionPresentationInputAccess *);
extern s32 BattleVisual_UsesActionAnimationEffects(ActionPresentationInputAccess *);
extern void BattleVisual_RunActionAnimationEffects(ActionPresentationContextAccess *, ActionPresentationInputAccess *, void *);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
extern void BattleVisual_RequestItemEffectHandleReleases(void *);
extern void BattleVisual_QueueAnimationAndWaitForQueues(ActionPresentationContextAccess *, ActionPresentationInputAccess *);
extern void Battle_ClearArrowFrameAndInstances(void);
extern s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void);
extern void BattleVisual_ReleaseDisplayRuntime(void);
extern void BattleVisual_PruneActorAnimationCaches(void);
extern void Battle_StartActorResourceRefreshTask(void);
extern s32 Battle_IsActorResourceRefreshTaskAbsent(void);
extern void BattleVisual_AllocateAndFreeLargestHeap6Block(void);
extern void BattleVisual_EnsureDisplayRuntime(void *);
void BattleVisual_RunActionPresentation(ActionPresentationContextAccess *battleContext, ActionPresentationInputAccess *actionContext)
{
    ActionPresentationWorkspace workspace;
    ActionScriptResourceAccess *visualDefinition;
    s32 queuesEmpty;
    SpriteAnim_SetUnsortedDrawEnabled(battleContext->f3dec, 0);
    visualDefinition = SystemData_GetAbilityVisualEntry((u16)actionContext->f1c);
    if (visualDefinition->scriptId != 0) {
        u8 *battleContextBytes = (u8 *)Battle_GetContext();
        *(s8 *)(battleContextBytes + 0xc93c) = *(s8 *)(battleContextBytes + 0xc93c) + 1;
    }
    if (actionContext->unit != 0) {
        MI_CpuCopy8(actionContext->unit + 0x44, &workspace.equipmentBackupStorage, 10);
        if (actionContext->f2c & 0x40) {
            Unit_ClearEquippedWeapons(actionContext->unit);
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
        } while (*(s32 *)(Battle_GetContext() + 0x3dd0) != 0);
        if (Battle_GetContext() == 0) {
            queuesEmpty = 1;
        } else {
            queuesEmpty = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x9db8);
        }
    } while (queuesEmpty == 0);
    BattleVisual_RequestItemEffectHandleReleases(&workspace.resourceStorage[0xc]);
    BattleVisual_QueueAnimationAndWaitForQueues(battleContext, actionContext);
    Battle_ClearArrowFrameAndInstances();
    do {
        do {
            battleContext->task->yield(1);
        } while (*(s32 *)(Battle_GetContext() + 0x3dd0) != 0);
        if (Battle_GetContext() == 0) {
            queuesEmpty = 1;
        } else {
            queuesEmpty = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x9db8);
        }
    } while (queuesEmpty == 0);
    for (;;) {
        if (BattleVisual_IsActiveDisplayListEmptyOrAbsent() != 0) break;
        battleContext->task->yield(1);
    }
    BattleVisual_ReleaseDisplayRuntime();
    if (actionContext->unit != 0 && (actionContext->f2c & 0x40)) {
        MI_CpuCopy8(&workspace.equipmentBackupStorage, actionContext->unit + 0x44, 10);
    }
    if (visualDefinition->scriptId != 0) {
        u8 *battleContextBytes = (u8 *)Battle_GetContext();
        *(s8 *)(battleContextBytes + 0xc93c) = *(s8 *)(battleContextBytes + 0xc93c) - 1;
    }
    SpriteAnim_SetUnsortedDrawEnabled(battleContext->f3dec, 1);
    goto c1;
b1:
    battleContext->task->yield(1);
c1:
    if (*(s32 *)(Battle_GetContext() + 0x3dd0) != 0) goto b1;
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
