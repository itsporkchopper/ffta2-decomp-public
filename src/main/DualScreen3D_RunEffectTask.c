#include "types.h"
#define CAT2(a, b) a##b
#define CAT(a, b) CAT2(a, b)
typedef struct { u32 a, b, c; void (*yieldCallback)(s32); } DualScreenEffectTaskYieldPrefixView;
typedef struct { u32 next; u32 p4; u32 p8; u32 unit; u8 pad[0x4a]; u8 alpha; } DualScreenEffectActorPrefixView;
extern struct { u16 effectResourceId; u16 p2; u32 effectRenderingEnabled; u32 effectHandle; u32 audioPlayer; u32 hBlankLayerSplitMode; u32 swapCount; u32 dualScreenEnabled; } gDualScreen3D;
extern struct { u32 callbackTickCount; u32 callbackStepCount; u8 *sequenceBattleSlots; s32 sequenceBattleSlotCount; } gDualScreen3DSequenceRequestState;
extern u32 gDualScreen3DEffectStatus;
extern void G3X_SetClearColor(s32, s32, s32, s32, s32);
extern u8 *Battle_GetContext(void);
extern u32 Unit_GetByBattleSlot(u32);
extern void UnitActor_SetAlpha(void *, u32);
extern u32 Map_GetEnvironmentLayerAlpha(s32);
extern void Map_SetEnvironmentLayerAlpha(s32, u32);
extern void Map_GetViewPosition(s16 *, s16 *);
extern void Map_FitViewToMapBounds(s32);
extern void Graphics_FadeToBlack(s32, s32);
extern s32 Map_IsFittedViewMoving(void);
extern s32 Graphics_IsScreenFadeComplete(s32);
extern s32 AudioStream_GetVolumePercent(void);
extern void AudioStream_FadeVolumePercent(s32, s32);
extern void Scene_PauseRuntimeTaskSubset(s32);
extern void MenuGraphics_ReleaseSubDisplayResourcesForDualScreen3D(void);
extern void GX_SetBankForLCDC(s32);
extern void DualScreen3D_LoadEfxAudioArchive(DualScreenEffectTaskYieldPrefixView *);
extern u32 GraphicsHeap_ResolveVramAddress(s32, s32);
extern void MI_CpuCopy8(u32, u32, s32);
extern void GX_SetBankForTex(s32);
extern void GraphicsHeap_ConfigureDualScreenEffectLayout(void);
extern void DualScreen3D_InitSubOamGrid(void *);
extern void GraphicsTransfer_SetImmediateMode(s32);
extern void DualScreen3D_RequestEffectResourceLoad(void);
extern s32 DualScreen3D_IsEffectResourceReady(void);
extern s32 SndPlayer_FinishArchiveLoad(void);
extern void DualScreen3D_CreateEffectInstance(void);
extern s32 DualScreen3D_IsEffectActive(void);
extern void Graphics_RequestBlackModeFadeIn(s32, s32);
extern s32 DualScreen3D_PollEffectFinished(void);
extern void Graphics_FadeToWhite(s32, s32);
extern s32 GraphicsHeap_GetUsedSizeById(s32);
extern void SndPlayer_FadeOutAndStop(u32, s32);
extern void DualScreen3D_UnloadArchiveAndRequestCommonBanks(DualScreenEffectTaskYieldPrefixView *);
extern void GX_SetGraphicsMode(s32, s32, s32);
extern void Bg_ConfigureSubLayout(s32);
extern void Bg_SetSubScrollEnabled(s32, s32);
extern void Map_ClearViewFitAndResetScale(void);
extern void Map_SetViewPosition(s32, s32);
extern void GX_SetBankForSubOBJ(s32);
extern void GraphicsHeap_RestoreAfterDualScreenEffect(void);
extern void Scene_ResumeRuntimeTaskSubset(s32);
extern void Battle_StartActorAuxiliaryGraphicsLoad(void);
extern s32 Battle_AreActorAuxiliaryGraphicsLoaded(void);
extern void MenuGraphics_RequestPostDualScreenRestoration(void);
extern s32 MenuGraphics_IsSubDisplayStateSeven(void);
extern void Map_RequestTexturePaletteReload(void);
extern s32 Map_IsTexturePaletteReloadPending(void);
extern s32 Map_IsLoaded(void);
extern s32 DualScreen3D_FinishCommonBankLoads(void);
extern void Graphics_RequestWhiteModeFadeIn(s32, s32);
extern s32 DualScreen3D_StepTimedSequenceCallback(void);

#define WAIT(n) (self->yieldCallback)(n)
#define UNTIL(c) goto CAT(e, __LINE__); CAT(b, __LINE__): WAIT(1); CAT(e, __LINE__): if ((c) == 0) goto CAT(b, __LINE__);
#define WHILE(c) goto CAT(e, __LINE__); CAT(b, __LINE__): WAIT(1); CAT(e, __LINE__): if ((c) != 0) goto CAT(b, __LINE__);

void DualScreen3D_RunEffectTask(DualScreenEffectTaskYieldPrefixView *self)
{
    u8 subOamGridBuffer[0x400];
    s16 savedMapViewX, savedMapViewY;
    DualScreenEffectActorPrefixView *actorCursor;
    u8 *battleContext;
    u32 environmentLayerAlpha;
    u32 actorUnit;
    u32 environmentAlphaUpdateNotRequested;
    u32 actorAlpha;
    s32 savedStreamVolumePercent;
    u32 actorAlphaUpdateNotRequested;
    s32 sequenceSlotIndex;
    gDualScreen3D.effectRenderingEnabled = 0;
    for (;;) {
        if (gDualScreen3D.swapCount >= 1) {
            G3X_SetClearColor(0, 0, 0x7fff, 0x3f, 0);
            break;
        }
        WAIT(1);
    }
    WAIT(0x1e);
    battleContext = Battle_GetContext();
    for (;;) {
        actorAlphaUpdateNotRequested = 1;
        environmentAlphaUpdateNotRequested = 1;
        actorCursor = *(DualScreenEffectActorPrefixView **)(battleContext + 0xc358);
        goto lc;
    lb:
        actorUnit = actorCursor->unit;
        actorAlpha = actorCursor->alpha;
        if (actorUnit != 0 && actorAlpha > 1) {
            sequenceSlotIndex = 0;
            goto ic;
        ib:
            if (actorUnit == Unit_GetByBattleSlot(gDualScreen3DSequenceRequestState.sequenceBattleSlots[sequenceSlotIndex])) goto id;
            sequenceSlotIndex++;
        ic:
            if (sequenceSlotIndex < gDualScreen3DSequenceRequestState.sequenceBattleSlotCount) goto ib;
        id:
            if (sequenceSlotIndex == gDualScreen3DSequenceRequestState.sequenceBattleSlotCount) {
                UnitActor_SetAlpha(actorCursor, (u8)(actorAlpha - 1));
                actorAlphaUpdateNotRequested = 0;
            }
        }
        actorCursor = (DualScreenEffectActorPrefixView *)actorCursor->next;
    lc:
        if (actorCursor != 0) goto lb;
        environmentLayerAlpha = Map_GetEnvironmentLayerAlpha(1);
        if (environmentLayerAlpha > 1) {
            Map_SetEnvironmentLayerAlpha(1, (u8)(environmentLayerAlpha - 1));
            environmentAlphaUpdateNotRequested = 0;
        }
        if (actorAlphaUpdateNotRequested != 0 && environmentAlphaUpdateNotRequested != 0) break;
        WAIT(1);
    }
    Map_GetViewPosition(&savedMapViewX, &savedMapViewY);
    Map_FitViewToMapBounds(0x3c);
    WAIT(0x32);
    Graphics_FadeToBlack(3, 0x3c);
    WHILE(Map_IsFittedViewMoving());
    UNTIL(Graphics_IsScreenFadeComplete(3));
    savedStreamVolumePercent = AudioStream_GetVolumePercent();
    AudioStream_FadeVolumePercent(0x78, savedStreamVolumePercent / 4);
    Scene_PauseRuntimeTaskSubset(0);
    MenuGraphics_ReleaseSubDisplayResourcesForDualScreen3D();
    WAIT(1);
    GX_SetBankForLCDC(4);
    *(vu32 *)0x4000064 = 0x81320010;
    DualScreen3D_LoadEfxAudioArchive(self);
    WAIT(1);
    Scene_PauseRuntimeTaskSubset(1);
    WAIT(1);
    GX_SetBankForLCDC(0xf);
    MI_CpuCopy8(GraphicsHeap_ResolveVramAddress(0xb, 0x54000), 0x6858000, 0x4000);
    MI_CpuCopy8(GraphicsHeap_ResolveVramAddress(2, 0x2a000), 0x685c000, 0x4000);
    MI_CpuCopy8(0x6840000, 0x6800000, 0x18000);
    GX_SetBankForTex(3);
    GraphicsHeap_ConfigureDualScreenEffectLayout();
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
    DualScreen3D_InitSubOamGrid(subOamGridBuffer);
    WAIT(1);
    gDualScreen3D.effectRenderingEnabled = 1;
    GraphicsTransfer_SetImmediateMode(1);
    DualScreen3D_RequestEffectResourceLoad();
    for (;;) {
        if (DualScreen3D_IsEffectResourceReady() != 0 && gDualScreen3D.audioPlayer != 0 && SndPlayer_FinishArchiveLoad() != 0) {
            GraphicsTransfer_SetImmediateMode(0);
            DualScreen3D_CreateEffectInstance();
            break;
        }
        WAIT(1);
    }
    do { WAIT(1); } while (DualScreen3D_IsEffectActive() == 0);
    Graphics_RequestBlackModeFadeIn(3, 0xa);
    for (;;) {
        if (DualScreen3D_PollEffectFinished() != 0) {
            Graphics_FadeToWhite(3, 0);
            AudioStream_FadeVolumePercent(0x78, savedStreamVolumePercent);
            break;
        }
        WAIT(1);
    }
    for (;;) {
        if (GraphicsHeap_GetUsedSizeById(1) == 0) {
            SndPlayer_FadeOutAndStop(gDualScreen3D.audioPlayer, 4);
            WAIT(6);
            DualScreen3D_UnloadArchiveAndRequestCommonBanks(self);
            break;
        }
        WAIT(1);
    }
    gDualScreen3D.swapCount = 0;
    gDualScreen3D.dualScreenEnabled = 0;
    gDualScreen3D.effectRenderingEnabled = 0;
    gDualScreen3D.effectResourceId = 0;
    WAIT(1);
    {
        vu16 *r = (vu16 *)0x4000304;
        *r = *r & ~0x8000;
    }
    GX_SetGraphicsMode(1, 5, 1);
    Bg_ConfigureSubLayout(0);
    Bg_SetSubScrollEnabled(2, 1);
    Bg_SetSubScrollEnabled(3, 1);
    Map_ClearViewFitAndResetScale();
    Map_SetViewPosition(savedMapViewX, savedMapViewY);
    GX_SetBankForLCDC(0xe);
    MI_CpuCopy8(0x6858000, GraphicsHeap_ResolveVramAddress(0xb, 0x54000), 0x4000);
    MI_CpuCopy8(0x685c000, GraphicsHeap_ResolveVramAddress(2, 0x2a000), 0x4000);
    GX_SetBankForTex(0xb);
    GX_SetBankForSubOBJ(0x100);
    GraphicsHeap_RestoreAfterDualScreenEffect();
    GraphicsTransfer_SetImmediateMode(1);
    Scene_ResumeRuntimeTaskSubset(2);
    Battle_StartActorAuxiliaryGraphicsLoad();
    Scene_ResumeRuntimeTaskSubset(3);
    UNTIL(Battle_AreActorAuxiliaryGraphicsLoaded());
    MenuGraphics_RequestPostDualScreenRestoration();
    UNTIL(MenuGraphics_IsSubDisplayStateSeven());
    Map_RequestTexturePaletteReload();
    UNTIL(Map_IsTexturePaletteReloadPending());
    UNTIL(Map_IsLoaded());
    UNTIL(DualScreen3D_FinishCommonBankLoads());
    battleContext = Battle_GetContext();
    actorCursor = *(DualScreenEffectActorPrefixView **)(battleContext + 0xc358);
    goto lc2;
lb2:
    if (actorCursor->unit != 0) UnitActor_SetAlpha(actorCursor, 0x1f);
    actorCursor = (DualScreenEffectActorPrefixView *)actorCursor->next;
lc2:
    if (actorCursor != 0) goto lb2;
    Map_SetEnvironmentLayerAlpha(1, 0x1f);
    GraphicsTransfer_SetImmediateMode(0);
    Graphics_RequestWhiteModeFadeIn(3, 0x3c);
    UNTIL(Graphics_IsScreenFadeComplete(3));
    WHILE(DualScreen3D_StepTimedSequenceCallback());
    gDualScreen3DEffectStatus = 5;
}
