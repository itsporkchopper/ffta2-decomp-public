#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad[0xc93d]; s8 f93d; } S;
typedef struct { u8 pad0[0xc000 + 0x90c]; T *f90c; } Z;
extern s32 Battle_GetContext(void);
extern void UnitActorManager_SetTileVertexColorUpdatesEnabled(s32, s32);
extern void BattleVisual_ReleaseDisplayRuntime(void);
extern void UnitActorManager_QueueStateAnimationTransitions(s32, s32, s32);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
extern void BattleVisual_ReconcileActorsAfterPresentation(s32, s32, T *);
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
void BattleVisual_EndPresentationContext(S *s, T *t, s32 a, s32 b, s32 e)
{
    s32 v;
    s->f93d = s->f93d - 1;
    if (s->f93d > 0) return;
    if (s->f93d < 0) {
        s->f93d = 0;
        return;
    }
    UnitActorManager_SetTileVertexColorUpdatesEnabled((s32)s + 0x9db8, 1);
    BattleVisual_ReleaseDisplayRuntime();
    if (a == 0) {
        UnitActorManager_QueueStateAnimationTransitions(Battle_GetContext() + 0x9db8, b, 0);
        for (;;) {
            if (Battle_GetContext() == 0) {
                v = 1;
            } else {
                v = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x9db8);
            }
            if (v != 0) break;
            t->f0c(1);
        }
    }
    for (;;) {
        if (*(s32 *)(Battle_GetContext() + 0x3dd0) == 0) break;
        t->f0c(1);
    }
    BattleVisual_ReconcileActorsAfterPresentation((s32)s + 0x9db8, e, t);
    GraphicsHeap_IsSharedTextureHeapEmpty();
    for (;;) {
        if (Scene_SwitchSharedWindowTextureResources(1) != 0) break;
        t->f0c(1);
    }
    Efx_EndBattlePresentationOverrides();
    Battle_ClearArrowFrameAndInstances();
    UnitActorManager_SetPaletteUpdatesWithRefresh((s32)s + 0x9db8, 1);
    UnitActorManager_RefreshActorResources((s32)s + 0x9db8, ((Z *)s)->f90c);
    UnitActor_SyncAllBattleSlotDirectionsAndPlacements();
    do {
        t->f0c(1);
        if (Battle_GetContext() == 0) {
            v = 1;
        } else {
            v = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x9db8);
        }
    } while (v == 0);
    EfxAux_SetPlaybackBuffersSuspended(0);
    UnitActorManager_SetRecycledAnimationCachePreference((s32)s + 0x9db8, 1);
    Battle_RebuildActorPaletteEffects();
    Battle_SetActorPaletteEffectsEnabled(1);
    goto c3;
b3:
    t->f0c(1);
c3:
    if (Battle_IsActorPaletteEffectWaitGateClear() == 0) goto b3;
    Battle_SetActorManagerAlphaFactor(0x1f);
    UnitActorManager_SetPaletteUpdatesEnabled((s32)s + 0x9db8, 1);
    if (MenuGraphics_GetUnitStripState() == 0) return;
    MenuGraphics_ReloadCachedUnitResources();
}
