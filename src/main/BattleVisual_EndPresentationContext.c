#include "battle_context.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
typedef struct { u8 pad[0xc]; void (*wait)(s32); } TaskYieldPrefixView;
typedef struct { u8 pad0[0xc000 + 0x90c]; TaskYieldPrefixView *taskContext; } TaskBattleContextPrefixView;
extern BattleContext *Battle_GetContext(void);
extern void UnitActorManager_SetTileVertexColorUpdatesEnabled(s32, s32);
extern void BattleVisual_ReleaseDisplayRuntime(void);
extern void UnitActorManager_QueueStateAnimationTransitions(s32, s32, s32);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
extern void BattleVisual_ReconcileActorsAfterPresentation(s32, s32, TaskYieldPrefixView *);
extern void GraphicsHeap_IsSharedTextureHeapEmpty(void);
extern s32 Scene_SwitchSharedWindowTextureResources(s32);
extern void Efx_EndBattlePresentationOverrides(void);
extern void Battle_ClearArrowFrameAndInstances(void);
extern void UnitActorManager_SetPaletteUpdatesWithRefresh(s32, s32);
extern void UnitActorManager_RefreshActorResources(s32, void *);
extern void UnitActor_SyncAllBattleSlotDirectionsAndPlacements(void);
extern void EfxAux_SetPlaybackBuffersSuspended(s32);
extern void UnitActorManager_SetRecycledAnimationCachePreference(s32, s32);
extern void Battle_RebuildActorPaletteEffects(void);
extern void Battle_SetActorPaletteEffectsEnabled(s32);
extern s32 Battle_IsActorPaletteEffectWaitGateClear(void);
extern void Battle_SetActorManagerAlphaFactor(s32);
extern void UnitActorManager_SetPaletteUpdatesEnabled(s32, s32);
extern s32 MenuGraphics_GetUnitStripState(void);
extern void MenuGraphics_ReloadCachedUnitResources(void);
void BattleVisual_EndPresentationContext(BattleContext *battleContext, TaskYieldPrefixView *yieldContext, s32 a, s32 b, s32 e)
{
    s32 queuesEmpty;
    battleContext->presentationDepth = battleContext->presentationDepth - 1;
    if (battleContext->presentationDepth > 0) return;
    if (battleContext->presentationDepth < 0) {
        battleContext->presentationDepth = 0;
        return;
    }
    UnitActorManager_SetTileVertexColorUpdatesEnabled((s32)&battleContext->actorManager, 1);
    BattleVisual_ReleaseDisplayRuntime();
    if (a == 0) {
        UnitActorManager_QueueStateAnimationTransitions((s32)&Battle_GetContext()->actorManager, b, 0);
        for (;;) {
            if (Battle_GetContext() == 0) {
                queuesEmpty = 1;
            } else {
                queuesEmpty = UnitActor_AreAllQueuesEmpty((s32)&Battle_GetContext()->actorManager);
            }
            if (queuesEmpty != 0) break;
            yieldContext->wait(1);
        }
    }
    for (;;) {
        if (Battle_GetContext()->spriteResourceCache.pendingLoads == 0) break;
        yieldContext->wait(1);
    }
    BattleVisual_ReconcileActorsAfterPresentation((s32)&battleContext->actorManager, e, yieldContext);
    GraphicsHeap_IsSharedTextureHeapEmpty();
    for (;;) {
        if (Scene_SwitchSharedWindowTextureResources(1) != 0) break;
        yieldContext->wait(1);
    }
    Efx_EndBattlePresentationOverrides();
    Battle_ClearArrowFrameAndInstances();
    UnitActorManager_SetPaletteUpdatesWithRefresh((s32)&battleContext->actorManager, 1);
    UnitActorManager_RefreshActorResources((s32)&battleContext->actorManager, ((TaskBattleContextPrefixView *)(void *)battleContext)->taskContext);
    UnitActor_SyncAllBattleSlotDirectionsAndPlacements();
    do {
        yieldContext->wait(1);
        if (Battle_GetContext() == 0) {
            queuesEmpty = 1;
        } else {
            queuesEmpty = UnitActor_AreAllQueuesEmpty((s32)&Battle_GetContext()->actorManager);
        }
    } while (queuesEmpty == 0);
    EfxAux_SetPlaybackBuffersSuspended(0);
    UnitActorManager_SetRecycledAnimationCachePreference((s32)&battleContext->actorManager, 1);
    Battle_RebuildActorPaletteEffects();
    Battle_SetActorPaletteEffectsEnabled(1);
    goto c3;
b3:
    yieldContext->wait(1);
c3:
    if (Battle_IsActorPaletteEffectWaitGateClear() == 0) goto b3;
    Battle_SetActorManagerAlphaFactor(0x1f);
    UnitActorManager_SetPaletteUpdatesEnabled((s32)&battleContext->actorManager, 1);
    if (MenuGraphics_GetUnitStripState() == 0) return;
    MenuGraphics_ReloadCachedUnitResources();
}
