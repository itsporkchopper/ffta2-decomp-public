#include "types.h"
#pragma optimization_level 3
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { s32 redFx12, greenFx12, blueFx12; } EfxPaletteRgbFx12;
typedef struct { u8 pad[0x14]; } Pad14;

extern u32 data_02128768;
extern u32 gEfxSceneRuntimeControl;
extern struct {
    u8 actorAlphaTransitionPhase;
    u8 pad[0x33];
    s8 sceneActorAlphaFactor;
} gEfxSceneActorAlphaTransitionPhaseStorage;
extern u32 gEfxSceneActorAlphaExclusionsAndValueStorage[];
extern struct {
    s16 remainingTransitionAmount;
    u8 paletteTransitionActive : 1;
    u8 actorPaletteTransfersEnabled : 1;
    u8 pad[0x3a9];
    s32 w[30];
} gEfxScenePaletteTransitionControlStorage;
extern const s32 gEfxSceneColorTransitionStep;
typedef struct { u32 paletteByteCount; u32 p[4]; } EfxPaletteByteCountStrideView;
typedef struct { EfxPaletteRgbFx12 *colorVectorsFx12; u32 p[4]; } EfxPaletteVectorPointerStrideView;
typedef struct { u16 *paletteColors; u32 p[4]; } EfxPaletteBufferPointerStrideView;
extern EfxPaletteByteCountStrideView gEfxFirstActorPaletteTransitionByteCount[];
extern EfxPaletteVectorPointerStrideView gEfxFirstActorPaletteTransitionSteps[];
extern EfxPaletteVectorPointerStrideView gEfxFirstActorPaletteTransitionValues[];
extern EfxPaletteBufferPointerStrideView gEfxFirstActorPaletteTransitionBuffer[];
extern struct { u8 paletteTransferPhase; u8 p[0x13]; } gEfxFirstActorPaletteTransitionState[];
typedef struct { s32 v; u32 p[7]; } E32;

extern void Efx_SetTextureResourceHeapId(u32);
extern void Mem_SetAllocMode(u32);
extern void EfxMap_UpdateLoads(void);
extern void Efx_ResetTextureResourceHeapSelection(void);
extern void Mem_ResetAllocMode(void);
extern void EfxPool_UpdateLoads(void);
extern s32 EfxCommon_GetScenePlaybackGate(void);
extern void Efx_UpdateInstancesByType(u32);
extern void EfxAux_UpdateSharedPlaybackCurves(void);
extern void UnitActor_LockAlphaFactorByUnit(u32);
extern void UnitActor_UnlockAlphaFactorByUnit(u32);
extern void Battle_SetActorManagerAlphaFactor(s32);
extern u8 *Battle_GetContext(void);
extern void UnitActor_SetColor(void *, u32);
extern void UnitActor_SetAlpha(void *, u32);
extern u32 UnitActor_GetPaletteData(void *, void *, void *);
extern u32 UnitActor_GetPaletteAddress(void *);
extern void TransferQueue_Push(u32, u32, u32, u32);
extern void UnitActor_SetPaletteUpdatesEnabled(void *, u32);
extern void Map_SetLayerColor(u32, u32);
extern void Map_SetLayerColorIntensity(u32, u32);
extern void Map_SetLayerColorMode(u32, u32);
extern void Map_SetEnvironmentLayerAlpha(u32, u32);
extern s32 Map_GetEnvironmentLayerAlpha(u32);
extern void Mem_FreeAny(void *);
extern void MI_CpuFill8(void *, u32, u32);
extern void EfxAudio_RequestArchiveReleaseAll(void);
extern u32 PaletteHeap_GetMappedAddress(u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32, u32);
extern s32 _s32_div_f(s32, s32);

void Efx_UpdateSceneRuntime(void)
{
    u32 k;
    u8 paletteGreen;
    u8 paletteBlue;
    u32 excludedUnit;
    u8 excludedUnitIndex;
    u8 actorTransitionIndex;
    u32 *restoreActor;
    u32 *transitionActor;
    u32 actorPaletteSourceAddress;
    u8 *battleContext;
    u32 transferByteCount;
    s32 alphaValueFx12;

    Efx_SetTextureResourceHeapId(2);
    Mem_SetAllocMode(4);
    EfxMap_UpdateLoads();
    Efx_ResetTextureResourceHeapSelection();
    Mem_ResetAllocMode();
    EfxPool_UpdateLoads();
    data_02128768 = 1;
    if (EfxCommon_GetScenePlaybackGate() != 0) {
        Efx_SetTextureResourceHeapId(0);
        Mem_SetAllocMode(6);
        Efx_UpdateInstancesByType(2);
        EfxAux_UpdateSharedPlaybackCurves();
        Efx_ResetTextureResourceHeapSelection();
        Mem_ResetAllocMode();
    }
    Efx_UpdateInstancesByType(1);
    Efx_SetTextureResourceHeapId(2);
    Mem_SetAllocMode(4);
    Efx_UpdateInstancesByType(3);
    Efx_ResetTextureResourceHeapSelection();
    Mem_ResetAllocMode();

    if (gEfxSceneActorAlphaTransitionPhaseStorage.actorAlphaTransitionPhase == 1) {
        excludedUnitIndex = 0;
        goto c1;
    b1:
        UnitActor_LockAlphaFactorByUnit(excludedUnit);
        excludedUnitIndex++;
    c1:
        if ((excludedUnit = gEfxSceneActorAlphaExclusionsAndValueStorage[excludedUnitIndex]) != 0) goto b1;
        gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor = gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor - 1;
        if (gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor < 1) {
            gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor = 1;
            gEfxSceneActorAlphaTransitionPhaseStorage.actorAlphaTransitionPhase = 0;
        }
        Battle_SetActorManagerAlphaFactor(gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor);
        excludedUnitIndex = 0;
        goto c2;
    b2:
        UnitActor_UnlockAlphaFactorByUnit(excludedUnit);
        excludedUnitIndex++;
    c2:
        if ((excludedUnit = gEfxSceneActorAlphaExclusionsAndValueStorage[excludedUnitIndex]) != 0) goto b2;
    } else if (gEfxSceneActorAlphaTransitionPhaseStorage.actorAlphaTransitionPhase == 2) {
        excludedUnitIndex = 0;
        goto c3;
    b3:
        UnitActor_LockAlphaFactorByUnit(excludedUnit);
        excludedUnitIndex++;
    c3:
        if ((excludedUnit = gEfxSceneActorAlphaExclusionsAndValueStorage[excludedUnitIndex]) != 0) goto b3;
        gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor = gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor + 1;
        if (gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor > 0x1f) {
            gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor = 0x1f;
            gEfxSceneActorAlphaTransitionPhaseStorage.actorAlphaTransitionPhase = 0;
        }
        Battle_SetActorManagerAlphaFactor(gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor);
        excludedUnitIndex = 0;
        goto c4;
    b4:
        UnitActor_UnlockAlphaFactorByUnit(excludedUnit);
        excludedUnitIndex++;
    c4:
        if ((excludedUnit = gEfxSceneActorAlphaExclusionsAndValueStorage[excludedUnitIndex]) != 0) goto b4;
    }

    if (gEfxScenePaletteTransitionControlStorage.paletteTransitionActive == 1) {
        if (gEfxSceneActorAlphaTransitionPhaseStorage.actorAlphaTransitionPhase == 0 && gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor == 1) {
            gEfxSceneActorAlphaTransitionPhaseStorage.actorAlphaTransitionPhase = 2;
        }
        gEfxScenePaletteTransitionControlStorage.remainingTransitionAmount = gEfxScenePaletteTransitionControlStorage.remainingTransitionAmount - *(s32 *)&gEfxSceneColorTransitionStep;
        if (gEfxScenePaletteTransitionControlStorage.remainingTransitionAmount <= 0) {
            battleContext = Battle_GetContext();
            restoreActor = *(u32 **)(battleContext + 0xc358);
            goto lc;
        lb:
            UnitActor_SetColor(restoreActor, 0x7fff);
            UnitActor_SetAlpha(restoreActor, 0x1f);
            if (gEfxScenePaletteTransitionControlStorage.actorPaletteTransfersEnabled == 1) {
                u32 r6 = UnitActor_GetPaletteData(battleContext + 0x1b8 + 0x9c00, restoreActor, &actorPaletteSourceAddress);
                TransferQueue_Push(1, UnitActor_GetPaletteAddress(restoreActor), actorPaletteSourceAddress, r6);
                UnitActor_SetPaletteUpdatesEnabled(restoreActor, 1);
            }
            restoreActor = (u32 *)*restoreActor;
        lc:
            if (restoreActor != 0) goto lb;
            Map_SetLayerColor(0, 0x7fff);
            Map_SetLayerColorIntensity(0, 0x1f);
            Map_SetLayerColorMode(0, 0);
            Map_SetLayerColor(2, 0x7fff);
            Map_SetLayerColorIntensity(2, 0x1f);
            Map_SetLayerColorMode(2, 0);
            Map_SetLayerColor(1, 0x7fff);
            Map_SetEnvironmentLayerAlpha(1, 0x1f);
            Map_SetLayerColorIntensity(1, 0x1f);
            Map_SetLayerColorMode(1, 0);
            k = 0;
            goto dc;
        db:
            {
                if (gEfxFirstActorPaletteTransitionSteps[k].colorVectorsFx12 != 0) {
                    Mem_FreeAny(gEfxFirstActorPaletteTransitionSteps[k].colorVectorsFx12);
                    gEfxFirstActorPaletteTransitionSteps[k].colorVectorsFx12 = 0;
                }
                if (gEfxFirstActorPaletteTransitionValues[k].colorVectorsFx12 != 0) {
                    Mem_FreeAny(gEfxFirstActorPaletteTransitionValues[k].colorVectorsFx12);
                    gEfxFirstActorPaletteTransitionValues[k].colorVectorsFx12 = 0;
                }
                if (gEfxFirstActorPaletteTransitionBuffer[k].paletteColors != 0) {
                    Mem_FreeAny(gEfxFirstActorPaletteTransitionBuffer[k].paletteColors);
                    gEfxFirstActorPaletteTransitionBuffer[k].paletteColors = 0;
                }
                MI_CpuFill8(&gEfxFirstActorPaletteTransitionByteCount[k], 0, 0x14);
            }
            k++;
        dc:
            if (k < 0x12) goto db;
            gEfxScenePaletteTransitionControlStorage.paletteTransitionActive = 0;
            EfxAudio_RequestArchiveReleaseAll();
        } else {
            actorTransitionIndex = 0;
            transitionActor = *(u32 **)(Battle_GetContext() + 0xc358);
            goto ec;
        eb:
            {
                s32 transitionStep = *(s32 *)&gEfxSceneColorTransitionStep;
                s32 actorRedFx12 = transitionStep * ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 4))[actorTransitionIndex].v + ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 8))[actorTransitionIndex].v;
                s32 actorGreenFx12 = transitionStep * ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 12))[actorTransitionIndex].v + ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 16))[actorTransitionIndex].v;
                s32 actorBlueFx12 = transitionStep * ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 20))[actorTransitionIndex].v + ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 24))[actorTransitionIndex].v;
                alphaValueFx12 = transitionStep * ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 28))[actorTransitionIndex].v + ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 32))[actorTransitionIndex].v;
                ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 8))[actorTransitionIndex].v = actorRedFx12;
                ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 16))[actorTransitionIndex].v = actorGreenFx12;
                ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 24))[actorTransitionIndex].v = actorBlueFx12;
                ((E32 *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 32))[actorTransitionIndex].v = alphaValueFx12;
                UnitActor_SetColor(transitionActor, (u16)((actorRedFx12 >> 12 & 0x1f) | ((actorGreenFx12 >> 12 & 0x1f) << 5) | ((actorBlueFx12 >> 12 & 0x1f) << 10)));
                UnitActor_SetAlpha(transitionActor, (alphaValueFx12 >> 12) & 0xff);
            }
            if (gEfxScenePaletteTransitionControlStorage.actorPaletteTransfersEnabled == 1) {
                if (gEfxFirstActorPaletteTransitionState[actorTransitionIndex].paletteTransferPhase == 0) {
                    if (GraphicsTransferQueue_ContainsTransfer(PaletteHeap_GetMappedAddress(UnitActor_GetPaletteAddress(transitionActor)), (u32)gEfxFirstActorPaletteTransitionBuffer[actorTransitionIndex].paletteColors) == 0) {
                        gEfxFirstActorPaletteTransitionState[actorTransitionIndex].paletteTransferPhase = 1;
                    }
                } else if (gEfxFirstActorPaletteTransitionState[actorTransitionIndex].paletteTransferPhase == 1) {
                    k = 0;
                    goto fc;
                fb:
                    {
                        u16 sourcePaletteColor = gEfxFirstActorPaletteTransitionBuffer[actorTransitionIndex].paletteColors[k];
                        u8 paletteRed = sourcePaletteColor & 0x1f;
                        paletteGreen = (sourcePaletteColor & 0x3e0) >> 5;
                        paletteBlue = (sourcePaletteColor & 0x7c00) >> 10;
                        gEfxFirstActorPaletteTransitionSteps[actorTransitionIndex].colorVectorsFx12[k].redFx12 = (gEfxFirstActorPaletteTransitionValues[actorTransitionIndex].colorVectorsFx12[k].redFx12 - (paletteRed << 12)) / gEfxScenePaletteTransitionControlStorage.remainingTransitionAmount;
                        gEfxFirstActorPaletteTransitionSteps[actorTransitionIndex].colorVectorsFx12[k].greenFx12 = (gEfxFirstActorPaletteTransitionValues[actorTransitionIndex].colorVectorsFx12[k].greenFx12 - (paletteGreen << 12)) / gEfxScenePaletteTransitionControlStorage.remainingTransitionAmount;
                        gEfxFirstActorPaletteTransitionSteps[actorTransitionIndex].colorVectorsFx12[k].blueFx12 = (gEfxFirstActorPaletteTransitionValues[actorTransitionIndex].colorVectorsFx12[k].blueFx12 - (paletteBlue << 12)) / gEfxScenePaletteTransitionControlStorage.remainingTransitionAmount;
                        gEfxFirstActorPaletteTransitionValues[actorTransitionIndex].colorVectorsFx12[k].redFx12 = paletteRed << 12;
                        gEfxFirstActorPaletteTransitionValues[actorTransitionIndex].colorVectorsFx12[k].greenFx12 = paletteGreen << 12;
                        gEfxFirstActorPaletteTransitionValues[actorTransitionIndex].colorVectorsFx12[k].blueFx12 = paletteBlue << 12;
                    }
                    k++;
                fc:
                    if (k < (((volatile u32 *)&gEfxFirstActorPaletteTransitionByteCount[actorTransitionIndex].paletteByteCount)[0] >> 1)) goto fb;
                    gEfxFirstActorPaletteTransitionState[actorTransitionIndex].paletteTransferPhase = 2;
                } else if (gEfxFirstActorPaletteTransitionState[actorTransitionIndex].paletteTransferPhase == 2) {
                    EfxPaletteVectorPointerStrideView *b88; EfxPaletteVectorPointerStrideView *b8c; EfxPaletteBufferPointerStrideView *b90; EfxPaletteVectorPointerStrideView *e88; EfxPaletteVectorPointerStrideView *e8c; EfxPaletteBufferPointerStrideView *e90; EfxPaletteByteCountStrideView *b84; EfxPaletteByteCountStrideView *e84;
                    k = 0;
                    goto gc;
                gb:
                    {
                        s32 dt; s32 py; s32 x; s32 y; s32 z; u32 kk;
                        kk = k * 12;
                        b88 = gEfxFirstActorPaletteTransitionSteps;
                        e88 = b88 + actorTransitionIndex;
                        dt = *(s32 *)&gEfxSceneColorTransitionStep;
                        b8c = gEfxFirstActorPaletteTransitionValues;
                        e8c = b8c + actorTransitionIndex;
                        x = e88->colorVectorsFx12[k].redFx12 * dt + e8c->colorVectorsFx12[k].redFx12;
                        py = ((EfxPaletteRgbFx12 *)((u8 *)e8c->colorVectorsFx12 + kk))->greenFx12;
                        y = ((EfxPaletteRgbFx12 *)((u8 *)e88->colorVectorsFx12 + kk))->greenFx12 * dt + py;
                        z = ((EfxPaletteRgbFx12 *)((u8 *)e88->colorVectorsFx12 + kk))->blueFx12 * dt + ((EfxPaletteRgbFx12 *)((u8 *)e8c->colorVectorsFx12 + kk))->blueFx12;
                        e8c->colorVectorsFx12[k].redFx12 = x;
                        e8c->colorVectorsFx12[k].greenFx12 = y;
                        e8c->colorVectorsFx12[k].blueFx12 = z;
                        b90 = gEfxFirstActorPaletteTransitionBuffer;
                        e90 = b90 + actorTransitionIndex;
                        e90->paletteColors[k] = (u16)((x >> 12 & 0x1f) | ((y >> 12 & 0x1f) << 5) | ((z >> 12 & 0x1f) << 10));
                    }
                    k++;
                gc:
                    b84 = gEfxFirstActorPaletteTransitionByteCount;
                    e84 = b84 + actorTransitionIndex;
                    transferByteCount = e84->paletteByteCount;
                    if (k < (transferByteCount >> 1)) goto gb;
                    {
                        u32 actorPaletteRecordByteOffset = actorTransitionIndex * 20;
                        TransferQueue_Push(1, UnitActor_GetPaletteAddress(transitionActor), *(u32 *)((u8 *)gEfxFirstActorPaletteTransitionBuffer + actorPaletteRecordByteOffset), transferByteCount);
                    }
                }
            }
            transitionActor = (u32 *)*transitionActor;
            actorTransitionIndex++;
        ec:
            if (transitionActor != 0) goto eb;
            {
                s32 dt = *(s32 *)&gEfxSceneColorTransitionStep;
                s32 a = gEfxScenePaletteTransitionControlStorage.w[0] * dt + gEfxScenePaletteTransitionControlStorage.w[1];
                s32 b = gEfxScenePaletteTransitionControlStorage.w[8] * dt + gEfxScenePaletteTransitionControlStorage.w[9];
                s32 c = gEfxScenePaletteTransitionControlStorage.w[16] * dt + gEfxScenePaletteTransitionControlStorage.w[17];
                gEfxScenePaletteTransitionControlStorage.w[1] = a;
                gEfxScenePaletteTransitionControlStorage.w[9] = b;
                gEfxScenePaletteTransitionControlStorage.w[17] = c;
                Map_SetLayerColor(0, (u16)((a >> 12 & 0x1f) | ((b >> 12 & 0x1f) << 5) | ((c >> 12 & 0x1f) << 10)));
            }
            {
                s32 dt = *(s32 *)&gEfxSceneColorTransitionStep;
                s32 a = gEfxScenePaletteTransitionControlStorage.w[2] * dt + gEfxScenePaletteTransitionControlStorage.w[3];
                s32 b = gEfxScenePaletteTransitionControlStorage.w[10] * dt + gEfxScenePaletteTransitionControlStorage.w[11];
                s32 c = gEfxScenePaletteTransitionControlStorage.w[18] * dt + gEfxScenePaletteTransitionControlStorage.w[19];
                gEfxScenePaletteTransitionControlStorage.w[3] = a;
                gEfxScenePaletteTransitionControlStorage.w[11] = b;
                gEfxScenePaletteTransitionControlStorage.w[19] = c;
                Map_SetLayerColor(2, (u16)((a >> 12 & 0x1f) | ((b >> 12 & 0x1f) << 5) | ((c >> 12 & 0x1f) << 10)));
            }
            {
                s32 dt = *(s32 *)&gEfxSceneColorTransitionStep;
                s32 a = gEfxScenePaletteTransitionControlStorage.w[4] * dt + gEfxScenePaletteTransitionControlStorage.w[5];
                s32 b = gEfxScenePaletteTransitionControlStorage.w[12] * dt + gEfxScenePaletteTransitionControlStorage.w[13];
                s32 c = gEfxScenePaletteTransitionControlStorage.w[20] * dt + gEfxScenePaletteTransitionControlStorage.w[21];
                u16 environmentLayerColor;
                gEfxScenePaletteTransitionControlStorage.w[5] = a;
                gEfxScenePaletteTransitionControlStorage.w[13] = b;
                gEfxScenePaletteTransitionControlStorage.w[21] = c;
                environmentLayerColor = (a >> 12 & 0x1f) | ((b >> 12 & 0x1f) << 5) | ((c >> 12 & 0x1f) << 10);
                alphaValueFx12 = gEfxScenePaletteTransitionControlStorage.w[28] * dt + gEfxScenePaletteTransitionControlStorage.w[29];
                gEfxScenePaletteTransitionControlStorage.w[29] = alphaValueFx12;
                Map_SetLayerColor(1, environmentLayerColor);
                Map_SetEnvironmentLayerAlpha(1, (alphaValueFx12 >> 12) & 0xff);
            }
        }
    }

    switch (gEfxSceneRuntimeControl) {
    case 0:
        return;
    case 1: {
        s8 v = Map_GetEnvironmentLayerAlpha(1);
        v = v - 1;
        if (v <= 1) v = 1;
        Map_SetEnvironmentLayerAlpha(1, (u8)v);
        break;
    }
    case 2: {
        s8 v = Map_GetEnvironmentLayerAlpha(1);
        v = v + 1;
        if (v > 0x1f) {
            gEfxSceneRuntimeControl = 0;
            v = 0x1f;
        }
        Map_SetEnvironmentLayerAlpha(1, (u8)v);
        break;
    }
    }
}
