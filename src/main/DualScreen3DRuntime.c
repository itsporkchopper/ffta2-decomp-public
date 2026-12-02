#include "dual_screen_3d_state.h"
#include "unit_actor.h"
#include "battle_context.h"
#include "snd_player.h"

/* The compiler lays out .bss in reverse definition order. */
DualScreen3DRenderState gDualScreen3DRenderState;
DualScreen3DSequenceState gDualScreen3DSequenceRequestState;
DualScreen3DControl gDualScreen3D;

extern void DualScreen3D_LoadAudioArchive(const u8 *archiveName, u32 skipArchiveLoad);
extern void DualScreen3D_UnloadAudioArchive(void);

typedef struct {
    u32 reserved00;
    u32 reserved04;
    u32 reserved08;
    void (*yieldCallback)(s32);
} DualScreenEffectTaskYieldPrefixView;

typedef struct { u8 bytes[14]; } DualScreen3DArchivePathPrefix;
typedef struct {
    char names[13][25];
    u8 directoryAlignment[3];
    DualScreen3DArchivePathPrefix directory;
    u8 trailingAlignment[2];
} DualScreen3DAudioArchiveNames;
extern DualScreen3DAudioArchiveNames gDualScreen3DEfxAudioArchiveNameStorage;
extern void Sound_UnloadCommonBanks(s32);
void DualScreen3D_LoadEfxAudioArchive(DualScreenEffectTaskYieldPrefixView *unusedTask)
{
    u32 effectResourceId;
    Sound_UnloadCommonBanks(3);
    effectResourceId = gDualScreen3D.effectResourceId;
    if (effectResourceId == 0) return;
    DualScreen3D_LoadAudioArchive((const u8 *)gDualScreen3DEfxAudioArchiveNameStorage.names[effectResourceId - 0x152], 0);
}

extern void Sound_RequestCommonBanks(s32);
void DualScreen3D_UnloadArchiveAndRequestCommonBanks(DualScreenEffectTaskYieldPrefixView *unusedTask)
{
    DualScreen3D_UnloadAudioArchive();
    Sound_RequestCommonBanks(3);
}

extern s32 Sound_FinishCommonBankLoads(s32);
BOOL DualScreen3D_FinishCommonBankLoads(void)
{
    s32 firstBankReady = Sound_FinishCommonBankLoads(1);
    s32 secondBankReady = Sound_FinishCommonBankLoads(2);
    return firstBankReady * secondBankReady != 0;
}

extern void Sound_PlayBattleEffect(u32 soundId);
BOOL DualScreen3D_StepTimedSequenceCallback(void)
{
    u32 tickCount, stepCount;
    s32 callbackResult;
    DualScreen3DSequenceCallback sequenceCallback = gDualScreen3DSequenceRequestState.callback;
    if (sequenceCallback != 0) {
        tickCount = gDualScreen3DSequenceRequestState.callbackTickCount;
        gDualScreen3DSequenceRequestState.callbackTickCount = tickCount + 1;
        if (tickCount % 15 == 0) {
            stepCount = gDualScreen3DSequenceRequestState.callbackStepCount + 1;
            gDualScreen3DSequenceRequestState.callbackStepCount = stepCount;
            if (stepCount == gDualScreen3DSequenceRequestState.sequenceBattleSlotCount) {
                callbackResult = sequenceCallback(gDualScreen3DSequenceRequestState.callbackArgument, (gDualScreen3DSequenceRequestState.sequenceBattleSlots + gDualScreen3DSequenceRequestState.sequenceBattleSlotCount)[-1], 0, gDualScreen3DSequenceRequestState.sequenceBattleSlotCount - 1);
                if (callbackResult > 0) Sound_PlayBattleEffect((u32)callbackResult);
                return 0;
            }
            callbackResult = sequenceCallback(gDualScreen3DSequenceRequestState.callbackArgument, (gDualScreen3DSequenceRequestState.sequenceBattleSlots + stepCount)[-1], gDualScreen3DSequenceRequestState.sequenceBattleSlots[stepCount], stepCount - 1);
            if (callbackResult > 0) Sound_PlayBattleEffect((u32)callbackResult);
        }
        goto ret1;
    }
    return 0;
ret1:
    return 1;
}

extern u32 EfxPool_CreateLoadRequest(s32, u32, s32);
void DualScreen3D_RequestEffectResourceLoad(void)
{
    gDualScreen3D.effectHandle = EfxPool_CreateLoadRequest(3, gDualScreen3D.effectResourceId, 1);
}

extern s32 Efx_GetHandleStatus(u32);
BOOL DualScreen3D_IsEffectResourceReady(void)
{
    if (gDualScreen3D.effectHandle == 0) return 0;
    return Efx_GetHandleStatus(gDualScreen3D.effectHandle) == 2;
}

extern void MI_CpuFill8(void *, s32, s32);
extern void EfxPool_CreateInstance(void *);
void DualScreen3D_CreateEffectInstance(void)
{
    struct { u32 a[12]; } instanceRequest;
    if (gDualScreen3D.effectHandle == 0) return;
    MI_CpuFill8(&instanceRequest, 0, 0x30);
    instanceRequest.a[3] = gDualScreen3D.effectHandle;
    EfxPool_CreateInstance(&instanceRequest);
}

BOOL DualScreen3D_PollEffectFinished(void)
{
    if (gDualScreen3D.effectHandle == 0) return 0;
    if (Efx_GetHandleStatus(gDualScreen3D.effectHandle) != 5) return 0;
    gDualScreen3D.effectHandle = 0;
    return 1;
}

BOOL DualScreen3D_IsEffectActive(void)
{
    if (gDualScreen3D.effectHandle == 0) return 0;
    return Efx_GetHandleStatus(gDualScreen3D.effectHandle) == 3;
}

#define CAT2(a, b) a##b
#define CAT(a, b) CAT2(a, b)
extern u32 gDualScreen3DEffectStatus;
extern void G3X_SetClearColor(u32 color, u32 alpha, u16 depth, u32 polygonId, u32 fogEnabled);
extern BattleContext *Battle_GetContext(void);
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
extern u32 GraphicsHeap_ResolveVramAddress(s32, s32);
extern void MI_CpuCopy8(u32, u32, s32);
extern void GX_SetBankForTex(s32);
extern void GraphicsHeap_ConfigureDualScreenEffectLayout(void);
extern void DualScreen3D_InitSubOamGrid(void *);
extern void GraphicsTransfer_SetImmediateMode(s32);
extern s32 SndPlayer_FinishArchiveLoad(SndPlayer *player);
extern void Graphics_RequestBlackModeFadeIn(s32, s32);
extern void Graphics_FadeToWhite(s32, s32);
extern s32 GraphicsHeap_GetUsedSizeById(s32);
extern void SndPlayer_FadeOutAndStop(u32, s32);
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
extern void Graphics_RequestWhiteModeFadeIn(s32, s32);

#define WAIT(n) (self->yieldCallback)(n)
#define UNTIL(c) goto CAT(e, __LINE__); CAT(b, __LINE__): WAIT(1); CAT(e, __LINE__): if ((c) == 0) goto CAT(b, __LINE__);
#define WHILE(c) goto CAT(e, __LINE__); CAT(b, __LINE__): WAIT(1); CAT(e, __LINE__): if ((c) != 0) goto CAT(b, __LINE__);

void DualScreen3D_RunEffectTask(DualScreenEffectTaskYieldPrefixView *self)
{
    u8 subOamGridBuffer[0x400];
    s16 savedMapViewX, savedMapViewY;
    UnitActor *actorCursor;
    BattleContext *battleContext;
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
        actorCursor = battleContext->actorManager.activeActorHead;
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
        actorCursor = actorCursor->next;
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
        SndPlayer *audioPlayer;
        if (DualScreen3D_IsEffectResourceReady() != 0 &&
            (audioPlayer = (SndPlayer *)gDualScreen3D.audioPlayer) != 0 &&
            SndPlayer_FinishArchiveLoad(audioPlayer) != 0) {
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
        vu16 *powerControlRegister = (vu16 *)0x4000304;
        *powerControlRegister = *powerControlRegister & ~0x8000;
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
    actorCursor = battleContext->actorManager.activeActorHead;
    goto lc2;
lb2:
    if (actorCursor->unit != 0) UnitActor_SetAlpha(actorCursor, 0x1f);
    actorCursor = actorCursor->next;
lc2:
    if (actorCursor != 0) goto lb2;
    Map_SetEnvironmentLayerAlpha(1, 0x1f);
    GraphicsTransfer_SetImmediateMode(0);
    Graphics_RequestWhiteModeFadeIn(3, 0x3c);
    UNTIL(Graphics_IsScreenFadeComplete(3));
    WHILE(DualScreen3D_StepTimedSequenceCallback());
    gDualScreen3DEffectStatus = 5;
}
#undef CAT2
#undef CAT
#undef WAIT
#undef UNTIL
#undef WHILE

typedef struct { u32 displayControl; u8 pad[8]; u16 bg2Control; } DualScreen3DSubDisplayRegisters;
extern s32 Graphics_GetBufferSwapPending(void);
extern void Graphics_SetBufferSwapPending(s32);
extern void OS_SpinWait(s32);
extern void GX_SetBankForSubBG(s32);
extern void GXS_SetGraphicsMode(s32);
extern void Graphics_ConfigureDualScreenHBlankLayerSplit(s32, s32, s32);

void DualScreen3D_SwapOnVBlank(void)
{
    s32 scanline;
    if (gDualScreen3D.dualScreenEnabled == 0) return;
    scanline = *(vu16 *)0x4000006;
    if (scanline <= 0xc1) OS_SpinWait(0x310);
    if ((*(vu32 *)0x4000600 & 0x8000000) != 0) return;
    if (Graphics_GetBufferSwapPending() == 0) return;
    Graphics_SetBufferSwapPending(0);
    if (gDualScreen3D.effectRenderingEnabled != 0 && (gDualScreen3D.swapCount & 1) == 0) {
        *(vu16 *)0x4000304 |= 0x8000;
        GX_SetBankForSubBG(4);
        GXS_SetGraphicsMode(5);
        {
            DualScreen3DSubDisplayRegisters *subDisplayRegisters = (DualScreen3DSubDisplayRegisters *)0x4001000;
            subDisplayRegisters->displayControl = (subDisplayRegisters->displayControl & ~0x1f00) | 0x400;
            subDisplayRegisters->bg2Control = (subDisplayRegisters->bg2Control & 0x43) | 0x84 | 0x4000;
        }
        if (DualScreen3D_IsEffectActive() != 0 && Graphics_IsScreenFadeComplete(3) != 0) {
            GX_SetGraphicsMode(0xe, 5, 1);
        } else {
            GX_SetGraphicsMode(1, 5, 1);
        }
        GX_SetBankForLCDC(8);
        *(vu32 *)0x4000064 = gDualScreen3DRenderState.captureBlendCoefficientA | (0xc0330000 | (gDualScreen3DRenderState.captureBlendCoefficientB << 8));
    } else if (gDualScreen3D.effectRenderingEnabled != 0) {
        *(vu16 *)0x4000304 &= ~0x8000;
        GX_SetBankForSubOBJ(8);
        GXS_SetGraphicsMode(5);
        {
            DualScreen3DSubDisplayRegisters *subDisplayRegisters = (DualScreen3DSubDisplayRegisters *)0x4001000;
            subDisplayRegisters->displayControl = (subDisplayRegisters->displayControl & ~0x1f00) | 0x1000;
        }
        if (DualScreen3D_IsEffectActive() != 0 && Graphics_IsScreenFadeComplete(3) != 0) {
            GX_SetGraphicsMode(0xa, 5, 1);
        } else {
            GX_SetGraphicsMode(1, 5, 1);
        }
        GX_SetBankForLCDC(4);
        *(vu32 *)0x4000064 = gDualScreen3DRenderState.captureBlendCoefficientA | (0xc0320000 | (gDualScreen3DRenderState.captureBlendCoefficientB << 8));
    }
    gDualScreen3D.swapCount++;
    switch (gDualScreen3D.hBlankLayerSplitMode) {
    case 0: Graphics_ConfigureDualScreenHBlankLayerSplit(0, 0, 0); return;
    case 1: Graphics_ConfigureDualScreenHBlankLayerSplit(1, 0, 1); return;
    case 2: Graphics_ConfigureDualScreenHBlankLayerSplit(1, 0, 0); return;
    case 3: Graphics_ConfigureDualScreenHBlankLayerSplit(1, 1, 1); return;
    case 4: Graphics_ConfigureDualScreenHBlankLayerSplit(1, 1, 0); return;
    }
}

extern void Task_Create(u32, void *, u32, u32);

void DualScreen3D_StartEffectTask(void)
{
    gDualScreen3D.dualScreenEnabled = 1;
    gDualScreen3D.swapCount = 0;
    gDualScreen3DEffectStatus = 3;
    Task_Create(3, DualScreen3D_RunEffectTask, 0x4000, 0xae);
    DualScreen3D_InitRenderState();
    Bg_SetSubScrollEnabled(2, 0);
    Bg_SetSubScrollEnabled(3, 0);
}

u32 DualScreen3D_IsEnabled(void)
{
    return gDualScreen3D.dualScreenEnabled;
}

BOOL DualScreen3D_GetSwapParity(void)
{
    return (gDualScreen3D.swapCount & 1) != 0;
}

typedef struct { u32 polygonMode; u8 alpha; u32 c, textureFormat, textureCoordinateGenerationMode, textureWidthCode, textureHeightCode, textureRepeatMode, textureFlipMode, transparentPaletteZero, textureBaseByteOffset, l, m; } DualScreen3DQuadMaterial;
typedef struct { s16 v[12]; } DualScreen3DQuadVertices;
typedef struct { s32 v[12]; } DualScreen3DQuadTextureCoordinates;
extern void Graphics_QueueTexturedFourVertexPrimitive(DualScreen3DQuadMaterial *, void *, DualScreen3DQuadVertices *, u32, DualScreen3DQuadTextureCoordinates *, u32, u32, u32, u32, u32, u32, u32);
void DualScreen3D_DrawRenderStateQuad(void)
{
    DualScreen3DQuadMaterial primitiveParameters;
    DualScreen3DQuadVertices vertices;
    DualScreen3DQuadTextureCoordinates textureCoordinates;
    u8 alpha;
    if (DualScreen3D_IsEnabled() == 0 || gDualScreen3D.effectRenderingEnabled == 0) return;
    alpha = gDualScreen3DRenderState.alpha;
    if (alpha <= 1) return;
    primitiveParameters.polygonMode = 0;
    primitiveParameters.alpha = alpha;
    primitiveParameters.c = 0;
    primitiveParameters.textureFormat = 7;
    primitiveParameters.textureCoordinateGenerationMode = 0;
    primitiveParameters.textureWidthCode = 5;
    primitiveParameters.textureHeightCode = 5;
    primitiveParameters.textureRepeatMode = 3;
    primitiveParameters.textureFlipMode = 0;
    primitiveParameters.transparentPaletteZero = 0;
    primitiveParameters.textureBaseByteOffset = 0;
    vertices.v[0] = -0x147a;
    vertices.v[1] = 0xf5c;
    vertices.v[2] = 0;
    vertices.v[3] = -0x147a;
    vertices.v[4] = -0xf5c;
    vertices.v[5] = 0;
    vertices.v[6] = 0x147a;
    vertices.v[7] = -0xf5c;
    vertices.v[8] = 0;
    vertices.v[9] = 0x147a;
    vertices.v[10] = 0xf5c;
    vertices.v[11] = 0;
    textureCoordinates.v[0] = 0;
    textureCoordinates.v[1] = 0;
    textureCoordinates.v[2] = 0;
    textureCoordinates.v[3] = 0;
    textureCoordinates.v[4] = 0xc0000;
    textureCoordinates.v[5] = 0;
    textureCoordinates.v[6] = 0x100000;
    textureCoordinates.v[7] = 0xc0000;
    textureCoordinates.v[8] = 0;
    textureCoordinates.v[9] = 0x100000;
    textureCoordinates.v[10] = 0;
    textureCoordinates.v[11] = 0;
    Graphics_QueueTexturedFourVertexPrimitive(&primitiveParameters, &gDualScreen3DRenderState, &vertices, gDualScreen3DRenderState.color, &textureCoordinates, 0x20, gDualScreen3DRenderState.sortDepthOffset, 0, 0, 0, 0, 1);
}

extern void MTX_Identity44_(void *);
extern void MTX_TransApply44(void *, void *, u32, u32, u32);
void DualScreen3D_InitRenderState(void)
{
    MTX_Identity44_(&gDualScreen3DRenderState);
    MTX_TransApply44(&gDualScreen3DRenderState, &gDualScreen3DRenderState, 0, 0, 0);
    gDualScreen3DRenderState.color = 0x7fff;
    gDualScreen3DRenderState.alpha = 0x1f;
    gDualScreen3DRenderState.captureBlendCoefficientA = 0x10;
    gDualScreen3DRenderState.captureBlendCoefficientB = 0;
}

typedef struct { s32 m[16]; } DualScreen3DMatrix44;
extern const s16 gFxSinCosTable[];
extern void MTX_RotX44_(DualScreen3DMatrix44 *, s32, s32);
extern void MTX_RotY44_(DualScreen3DMatrix44 *, s32, s32);
extern void MTX_RotZ44_(DualScreen3DMatrix44 *, s32, s32);
extern void MTX_Concat44(DualScreen3DMatrix44 *, void *, void *);
extern void MTX_ScaleApply44(void *, void *, s32, s32, s32);
#pragma opt_propagation off
void DualScreen3D_SetTransform(DualScreen3DVector translation, DualScreen3DVector rotation, DualScreen3DVector scale)
{
    DualScreen3DMatrix44 rotationMatrixX, rotationMatrixY, rotationMatrixZ;
    s32 rotationY = rotation.y;
    s32 rotationZ = rotation.z;
    s32 xSinCosIndex = ((s32)(u16)rotation.x >> 4) * 2;
    s32 ySinCosIndex, zSinCosIndex;
    s32 cosAngle, sinAngle;
    cosAngle = gFxSinCosTable[xSinCosIndex + 1]; sinAngle = gFxSinCosTable[xSinCosIndex];
    MTX_RotX44_(&rotationMatrixX, sinAngle, cosAngle);
    ySinCosIndex = ((s32)(u16)rotationY >> 4) * 2;
    cosAngle = gFxSinCosTable[ySinCosIndex + 1]; sinAngle = gFxSinCosTable[ySinCosIndex];
    MTX_RotY44_(&rotationMatrixY, sinAngle, cosAngle);
    zSinCosIndex = ((s32)(u16)rotationZ >> 4) * 2;
    cosAngle = gFxSinCosTable[zSinCosIndex + 1]; sinAngle = gFxSinCosTable[zSinCosIndex];
    MTX_RotZ44_(&rotationMatrixZ, sinAngle, cosAngle);
    MTX_Identity44_((u8 *)&gDualScreen3DRenderState);
    MTX_TransApply44((u8 *)&gDualScreen3DRenderState, (u8 *)&gDualScreen3DRenderState, translation.x, translation.y, translation.z);
    MTX_Concat44(&rotationMatrixX, (u8 *)&gDualScreen3DRenderState, (u8 *)&gDualScreen3DRenderState);
    MTX_Concat44(&rotationMatrixY, (u8 *)&gDualScreen3DRenderState, (u8 *)&gDualScreen3DRenderState);
    MTX_Concat44(&rotationMatrixZ, (u8 *)&gDualScreen3DRenderState, (u8 *)&gDualScreen3DRenderState);
    { u8 *p = (u8 *)&gDualScreen3DRenderState; MTX_ScaleApply44(p, p, scale.x, scale.y, scale.z); }
}
#pragma opt_propagation reset

DualScreen3DRenderState *DualScreen3D_GetRenderState(void)
{
    return &gDualScreen3DRenderState;
}

void DualScreen3D_SetSortDepthOffset(u32 sortDepthOffset)
{
    gDualScreen3DRenderState.sortDepthOffset = sortDepthOffset;
}

void DualScreen3D_SetColorAndAlpha(u32 red, u32 green, u32 blue, u32 alpha)
{
    if (red > 0x1f) red = 0x1f;
    if (green > 0x1f) green = 0x1f;
    if (blue > 0x1f) blue = 0x1f;
    gDualScreen3DRenderState.color = red | (green << 5) | (blue << 10);
    if (alpha < 1) alpha = 1;
    else if (alpha > 0x1f) alpha = 0x1f;
    gDualScreen3DRenderState.alpha = alpha;
}

void DualScreen3D_SetCaptureBlendCoefficients(u32 coefficientA, u32 coefficientB)
{
    if (coefficientA > 0x10) coefficientA = 0x10;
    if (coefficientB > 0x10) coefficientB = 0x10;
    gDualScreen3DRenderState.captureBlendCoefficientA = coefficientA;
    gDualScreen3DRenderState.captureBlendCoefficientB = coefficientB;
}

void DualScreen3D_SetHBlankLayerSplitMode(u32 hBlankLayerSplitMode)
{
    gDualScreen3D.hBlankLayerSplitMode = hBlankLayerSplitMode;
}

void DualScreen3D_SetEffectRequest(u32 *requestWords)
{
    MI_CpuFill8(&gDualScreen3DSequenceRequestState, 0, 0x18);
    gDualScreen3DSequenceRequestState.sequenceBattleSlots = (u8 *)requestWords[1];
    gDualScreen3DSequenceRequestState.sequenceBattleSlotCount = requestWords[2];
    gDualScreen3DSequenceRequestState.callback = (DualScreen3DSequenceCallback)requestWords[4];
    gDualScreen3DSequenceRequestState.callbackArgument = requestWords[5];
}

void DualScreen3D_SetEffectResourceId(u16 effectResourceId)
{
    gDualScreen3D.effectResourceId = effectResourceId;
}

u32 gDualScreen3DEffectStatus = 2;

u32 DualScreen3D_GetEffectStatus(void)
{
    return gDualScreen3DEffectStatus;
}

void DualScreen3D_SetEffectStatus(u32 effectStatus)
{
    gDualScreen3DEffectStatus = effectStatus;
}

u32 DualScreen3D_GetAudioPlayer(void)
{
    return gDualScreen3D.audioPlayer;
}

#pragma opt_propagation off
extern DualScreen3DArchivePathPrefix gDualScreen3DAudioArchivePathBuffer;
extern const DualScreen3DArchivePathPrefix gDualScreen3DAudioArchiveDirectoryStorage;
extern void strcat(void *, u32);
extern u32 SndPlayer_LoadArchive(void *, u32);
void DualScreen3D_LoadAudioArchive(const u8 *archiveName, u32 skipArchiveLoad)
{
    DualScreen3DArchivePathPrefix *pathBuffer;
    const DualScreen3DArchivePathPrefix *directoryPrefix;
    if (gDualScreen3D.audioPlayer != 0) return;
    pathBuffer = &gDualScreen3DAudioArchivePathBuffer;
    directoryPrefix = &gDualScreen3DAudioArchiveDirectoryStorage;
    *pathBuffer = *directoryPrefix;
    strcat(&gDualScreen3DAudioArchivePathBuffer, (u32)archiveName);
    if (skipArchiveLoad != 0) {
        gDualScreen3D.audioPlayer = 0;
    } else {
        gDualScreen3D.audioPlayer = SndPlayer_LoadArchive(&gDualScreen3DAudioArchivePathBuffer, 7);
    }
}
#pragma opt_propagation reset

void DualScreen3D_UnloadAudioArchive(void)
{
    if (gDualScreen3D.audioPlayer != 0) {
        SndPlayer_UnloadArchive((SndPlayer *)gDualScreen3D.audioPlayer);
    }
    gDualScreen3D.audioPlayer = 0;
}

// linker-alias: gDualScreen3DAudioArchiveDirectoryStorage gDualScreen3DEfxAudioArchiveNameStorage 0x148 .data
DualScreen3DAudioArchiveNames gDualScreen3DEfxAudioArchiveNameStorage = {
    {
        "sumn_belias.sdat",
        "sumn_mateus.sdat",
        "sumn_shemhazal.sdat",
        "sumn_hashmal.sdat",
        "sumn_famfrit.sdat",
        "sumn_adrammelech.sdat",
        "sumn_cuchlainn.sdat",
        "sumn_zalera.sdat",
        "sumn_chaos.sdat",
        "sumn_zeromus.sdat",
        "sumn_exodus.sdat",
        "sumn_ultima.sdat",
        "sumn_zodiark.sdat",
    },
    { 0 },
    { "sound/summon/" },
    { 0 },
};
