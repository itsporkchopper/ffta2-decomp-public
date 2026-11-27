#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad[0xc93d]; s8 f93d; } S;
extern s32 Battle_GetContext(void);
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
extern void BattleVisual_EnsureDisplayRuntime(T *);
extern void UnitActorManager_ClearUnitFlagRenderModes(s32);
extern void UnitActorManager_SetTileVertexColorUpdatesEnabled(s32, s32);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
void BattleVisual_BeginPresentationContext(S *s, u8 flag, T *t)
{
/*D0*/
    s32 i;
    s32 ok;
    s32 v;
/*D1*/
    s->f93d = s->f93d + 1;
    if (s->f93d > 1) return;
    UnitActorManager_QueueStateAnimationTransitions(Battle_GetContext() + 0x9db8, 1, 1);
    UnitActorManager_SetRecycledAnimationCachePreference((s32)s + 0x9db8, 0);
    Battle_SetActorPaletteEffectsEnabled(0);
    goto c1;
b1:
    t->f0c(1);
c1:
    if (Battle_IsActorPaletteEffectWaitGateClear() == 0) goto b1;
    EfxAux_SetPlaybackBuffersSuspended(1);
    Battle_DisableCursorHeightWindow();
    Battle_SetUnitWindowSelection(0, 0, 0, 0);
    Battle_SetUnitWindowSelection(0, 0, 1, 0);
w1:
    ok = 1;
    i = 0;
    goto c2;
b2:
    if (UiWindow_GetSharedMessageWindowState(i) == 6) goto n2;
    if (UiWindow_GetSharedMessageWindowState(i) != 0) {
        ok = 0;
        goto e2;
    }
n2:
    i++;
c2:
    if (i < 2) goto b2;
e2:
    if (ok == 0) {
        t->f0c(1);
        goto w1;
    }
    for (;;) {
        if (UiWindow_GetFixedPointValueState() == 6) break;
        if (UiWindow_GetFixedPointValueState() == 0) break;
        t->f0c(1);
    }
    goto c3;
b3:
    t->f0c(1);
c3:
    if (FileEntry_AreAllDone() == 0) goto b3;
    goto c4;
b4:
    t->f0c(1);
c4:
    if (UiWindow_AreSharedFaceTextureSlotsEmpty() == 0) goto b4;
    if (flag == 0) {
        Efx_BeginBattlePresentationOverrides(0);
    } else {
        Efx_BeginBattlePresentationOverrides(flag);
    }
w5:
    if (Scene_SwitchSharedWindowTextureResources(0) == 0) {
        t->f0c(1);
        goto w5;
    }
    GraphicsHeap_IsSharedTextureHeapEmpty();
    BattleVisual_EnsureDisplayRuntime(t);
    UnitActorManager_ClearUnitFlagRenderModes((s32)s + 0x9db8);
    UnitActorManager_SetTileVertexColorUpdatesEnabled((s32)s + 0x9db8, 0);
    for (;;) {
        if (Battle_GetContext() == 0) {
            v = 1;
        } else {
            v = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x9db8);
        }
        if (v != 0) return;
        t->f0c(1);
    }
}
