#include "battle_context.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
typedef struct { u8 pad[0xc]; void (*wait)(s32); } TaskYieldPrefixView;
extern BattleContext *Battle_GetContext(void);
extern void UnitActorManager_QueueStateAnimationTransitions(s32, s32, s32);
extern void UnitActorManager_SetRecycledAnimationCachePreference(s32, s32);
extern void Battle_SetActorPaletteEffectsEnabled(s32);
extern s32 Battle_IsActorPaletteEffectWaitGateClear(void);
extern void EfxAux_SetPlaybackBuffersSuspended(s32);
extern void Battle_DisableCursorHeightWindow(void);
extern void Battle_SetUnitWindowSelection(s32, s32, s32, s32);
extern s32 UiWindow_GetSharedMessageWindowState(s32);
extern s32 UiWindow_GetFixedPointValueState(void);
extern s32 FileEntry_AreAllDone(void);
extern s32 UiWindow_AreSharedFaceTextureSlotsEmpty(void);
extern void Efx_BeginBattlePresentationOverrides(s32);
extern s32 Scene_SwitchSharedWindowTextureResources(s32);
extern void GraphicsHeap_IsSharedTextureHeapEmpty(void);
extern void BattleVisual_EnsureDisplayRuntime(TaskYieldPrefixView *);
extern void UnitActorManager_ClearUnitFlagRenderModes(s32);
extern void UnitActorManager_SetTileVertexColorUpdatesEnabled(s32, s32);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
void BattleVisual_BeginPresentationContext(BattleContext *battleContext, u8 flag, TaskYieldPrefixView *yieldContext)
{
/*D0*/
    s32 i;
    s32 messageWindowsIdle;
    s32 queuesEmpty;
/*D1*/
    battleContext->presentationDepth = battleContext->presentationDepth + 1;
    if (battleContext->presentationDepth > 1) return;
    UnitActorManager_QueueStateAnimationTransitions((s32)&Battle_GetContext()->actorManager, 1, 1);
    UnitActorManager_SetRecycledAnimationCachePreference((s32)&battleContext->actorManager, 0);
    Battle_SetActorPaletteEffectsEnabled(0);
    goto c1;
b1:
    yieldContext->wait(1);
c1:
    if (Battle_IsActorPaletteEffectWaitGateClear() == 0) goto b1;
    EfxAux_SetPlaybackBuffersSuspended(1);
    Battle_DisableCursorHeightWindow();
    Battle_SetUnitWindowSelection(0, 0, 0, 0);
    Battle_SetUnitWindowSelection(0, 0, 1, 0);
w1:
    messageWindowsIdle = 1;
    i = 0;
    goto c2;
b2:
    if (UiWindow_GetSharedMessageWindowState(i) == 6) goto n2;
    if (UiWindow_GetSharedMessageWindowState(i) != 0) {
        messageWindowsIdle = 0;
        goto e2;
    }
n2:
    i++;
c2:
    if (i < 2) goto b2;
e2:
    if (messageWindowsIdle == 0) {
        yieldContext->wait(1);
        goto w1;
    }
    for (;;) {
        if (UiWindow_GetFixedPointValueState() == 6) break;
        if (UiWindow_GetFixedPointValueState() == 0) break;
        yieldContext->wait(1);
    }
    goto c3;
b3:
    yieldContext->wait(1);
c3:
    if (FileEntry_AreAllDone() == 0) goto b3;
    goto c4;
b4:
    yieldContext->wait(1);
c4:
    if (UiWindow_AreSharedFaceTextureSlotsEmpty() == 0) goto b4;
    if (flag == 0) {
        Efx_BeginBattlePresentationOverrides(0);
    } else {
        Efx_BeginBattlePresentationOverrides(flag);
    }
w5:
    if (Scene_SwitchSharedWindowTextureResources(0) == 0) {
        yieldContext->wait(1);
        goto w5;
    }
    GraphicsHeap_IsSharedTextureHeapEmpty();
    BattleVisual_EnsureDisplayRuntime(yieldContext);
    UnitActorManager_ClearUnitFlagRenderModes((s32)&battleContext->actorManager);
    UnitActorManager_SetTileVertexColorUpdatesEnabled((s32)&battleContext->actorManager, 0);
    for (;;) {
        if (Battle_GetContext() == 0) {
            queuesEmpty = 1;
        } else {
            queuesEmpty = UnitActor_AreAllQueuesEmpty((s32)&Battle_GetContext()->actorManager);
        }
        if (queuesEmpty != 0) return;
        yieldContext->wait(1);
    }
}
