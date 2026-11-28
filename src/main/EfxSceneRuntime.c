#include "types.h"

struct {
    u32 state;
    u32 newSpriteTextureXFlipEnabled;
} gEfxSceneRuntimeControl;

extern struct {
    u8 b0;
    u8 b1;
} gEfxSceneRuntimeInitClearedBytePair;
extern struct {
    u8 actorAlphaTransitionPhase;
    u8 pad[0x33];
    s8 sceneActorAlphaFactor;
} gEfxSceneActorAlphaTransitionPhaseStorage;
extern void Efx_InitInstanceAndResourceState(void);
extern void Efx_ResetDrawControlCodeAndValueThunk(void);
extern void EfxPool_InitializeEntries(void);
extern void EfxCommon_InitForScene(void);
extern void EfxMap_Init(void);
extern void Rand_SeedLcg(u32);
extern void EfxAudio_InitArchiveCache(void);
extern void Efx_SetNewSpriteTextureXFlipEnabled(u32);
extern void EfxElement_SetSceneOffsetScale(u32);
extern void Mem_ResetAllocMode(void);
extern void Efx_ResetTextureResourceHeapSelection(void);

void Efx_InitializeSceneRuntime(void)
{
    vu16 *d;

    Efx_InitInstanceAndResourceState();
    Efx_ResetDrawControlCodeAndValueThunk();
    EfxPool_InitializeEntries();
    EfxCommon_InitForScene();
    EfxMap_Init();
    Rand_SeedLcg(0x11b9);
    gEfxSceneRuntimeInitClearedBytePair.b0 = 0;
    gEfxSceneRuntimeInitClearedBytePair.b1 = 0;
    EfxAudio_InitArchiveCache();
    gEfxSceneActorAlphaTransitionPhaseStorage.sceneActorAlphaFactor = 0x1f;
    Efx_SetNewSpriteTextureXFlipEnabled(0);
    EfxElement_SetSceneOffsetScale(0x1000);
    gEfxSceneRuntimeControl.state = 0;
    d = (vu16 *)0x4000060;
    *d = (*d & ~0x3000) | 4;
    *(vu16 *)0x4000340 = 0;
    *d = (*d & ~0x3000) | 8;
    Mem_ResetAllocMode();
    Efx_ResetTextureResourceHeapSelection();
}

#pragma optimization_level 3
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { s32 redFx12, greenFx12, blueFx12; } EfxPaletteRgbFx12;
typedef struct { u8 pad[0x14]; } Pad14;

extern u32 gEfxSceneRuntimeLoadsUpdatedFlag;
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
typedef struct { s32 componentFx12; u32 p[7]; } EfxActorColorComponentStrideView;

extern void Efx_SetTextureResourceHeapId(u32);
extern void Mem_SetAllocMode(u32);
extern void EfxMap_UpdateLoads(void);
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
    gEfxSceneRuntimeLoadsUpdatedFlag = 1;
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
                u32 restorePaletteByteCount = UnitActor_GetPaletteData(battleContext + 0x1b8 + 0x9c00, restoreActor, &actorPaletteSourceAddress);
                TransferQueue_Push(1, UnitActor_GetPaletteAddress(restoreActor), actorPaletteSourceAddress, restorePaletteByteCount);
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
                s32 actorRedFx12 = transitionStep * ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 4))[actorTransitionIndex].componentFx12 + ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 8))[actorTransitionIndex].componentFx12;
                s32 actorGreenFx12 = transitionStep * ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 12))[actorTransitionIndex].componentFx12 + ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 16))[actorTransitionIndex].componentFx12;
                s32 actorBlueFx12 = transitionStep * ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 20))[actorTransitionIndex].componentFx12 + ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 24))[actorTransitionIndex].componentFx12;
                alphaValueFx12 = transitionStep * ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 28))[actorTransitionIndex].componentFx12 + ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 32))[actorTransitionIndex].componentFx12;
                ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 8))[actorTransitionIndex].componentFx12 = actorRedFx12;
                ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 16))[actorTransitionIndex].componentFx12 = actorGreenFx12;
                ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 24))[actorTransitionIndex].componentFx12 = actorBlueFx12;
                ((EfxActorColorComponentStrideView *)((u8 *)&gEfxScenePaletteTransitionControlStorage + 32))[actorTransitionIndex].componentFx12 = alphaValueFx12;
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
                    EfxPaletteVectorPointerStrideView *paletteStepRecords; EfxPaletteVectorPointerStrideView *paletteValueRecords; EfxPaletteBufferPointerStrideView *paletteBufferRecords; EfxPaletteVectorPointerStrideView *actorPaletteStepRecord; EfxPaletteVectorPointerStrideView *actorPaletteValueRecord; EfxPaletteBufferPointerStrideView *actorPaletteBufferRecord; EfxPaletteByteCountStrideView *paletteByteCountRecords; EfxPaletteByteCountStrideView *actorPaletteByteCountRecord;
                    k = 0;
                    goto gc;
                gb:
                    {
                        s32 transitionStep; s32 previousGreenFx12; s32 updatedRedFx12; s32 updatedGreenFx12; s32 updatedBlueFx12; u32 paletteRgbVectorByteOffset;
                        paletteRgbVectorByteOffset = k * 12;
                        paletteStepRecords = gEfxFirstActorPaletteTransitionSteps;
                        actorPaletteStepRecord = paletteStepRecords + actorTransitionIndex;
                        transitionStep = *(s32 *)&gEfxSceneColorTransitionStep;
                        paletteValueRecords = gEfxFirstActorPaletteTransitionValues;
                        actorPaletteValueRecord = paletteValueRecords + actorTransitionIndex;
                        updatedRedFx12 = actorPaletteStepRecord->colorVectorsFx12[k].redFx12 * transitionStep + actorPaletteValueRecord->colorVectorsFx12[k].redFx12;
                        previousGreenFx12 = ((EfxPaletteRgbFx12 *)((u8 *)actorPaletteValueRecord->colorVectorsFx12 + paletteRgbVectorByteOffset))->greenFx12;
                        updatedGreenFx12 = ((EfxPaletteRgbFx12 *)((u8 *)actorPaletteStepRecord->colorVectorsFx12 + paletteRgbVectorByteOffset))->greenFx12 * transitionStep + previousGreenFx12;
                        updatedBlueFx12 = ((EfxPaletteRgbFx12 *)((u8 *)actorPaletteStepRecord->colorVectorsFx12 + paletteRgbVectorByteOffset))->blueFx12 * transitionStep + ((EfxPaletteRgbFx12 *)((u8 *)actorPaletteValueRecord->colorVectorsFx12 + paletteRgbVectorByteOffset))->blueFx12;
                        actorPaletteValueRecord->colorVectorsFx12[k].redFx12 = updatedRedFx12;
                        actorPaletteValueRecord->colorVectorsFx12[k].greenFx12 = updatedGreenFx12;
                        actorPaletteValueRecord->colorVectorsFx12[k].blueFx12 = updatedBlueFx12;
                        paletteBufferRecords = gEfxFirstActorPaletteTransitionBuffer;
                        actorPaletteBufferRecord = paletteBufferRecords + actorTransitionIndex;
                        actorPaletteBufferRecord->paletteColors[k] = (u16)((updatedRedFx12 >> 12 & 0x1f) | ((updatedGreenFx12 >> 12 & 0x1f) << 5) | ((updatedBlueFx12 >> 12 & 0x1f) << 10));
                    }
                    k++;
                gc:
                    paletteByteCountRecords = gEfxFirstActorPaletteTransitionByteCount;
                    actorPaletteByteCountRecord = paletteByteCountRecords + actorTransitionIndex;
                    transferByteCount = actorPaletteByteCountRecord->paletteByteCount;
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
                s32 transitionStep = *(s32 *)&gEfxSceneColorTransitionStep;
                s32 layerRedFx12 = gEfxScenePaletteTransitionControlStorage.w[0] * transitionStep + gEfxScenePaletteTransitionControlStorage.w[1];
                s32 layerGreenFx12 = gEfxScenePaletteTransitionControlStorage.w[8] * transitionStep + gEfxScenePaletteTransitionControlStorage.w[9];
                s32 layerBlueFx12 = gEfxScenePaletteTransitionControlStorage.w[16] * transitionStep + gEfxScenePaletteTransitionControlStorage.w[17];
                gEfxScenePaletteTransitionControlStorage.w[1] = layerRedFx12;
                gEfxScenePaletteTransitionControlStorage.w[9] = layerGreenFx12;
                gEfxScenePaletteTransitionControlStorage.w[17] = layerBlueFx12;
                Map_SetLayerColor(0, (u16)((layerRedFx12 >> 12 & 0x1f) | ((layerGreenFx12 >> 12 & 0x1f) << 5) | ((layerBlueFx12 >> 12 & 0x1f) << 10)));
            }
            {
                s32 transitionStep = *(s32 *)&gEfxSceneColorTransitionStep;
                s32 layerRedFx12 = gEfxScenePaletteTransitionControlStorage.w[2] * transitionStep + gEfxScenePaletteTransitionControlStorage.w[3];
                s32 layerGreenFx12 = gEfxScenePaletteTransitionControlStorage.w[10] * transitionStep + gEfxScenePaletteTransitionControlStorage.w[11];
                s32 layerBlueFx12 = gEfxScenePaletteTransitionControlStorage.w[18] * transitionStep + gEfxScenePaletteTransitionControlStorage.w[19];
                gEfxScenePaletteTransitionControlStorage.w[3] = layerRedFx12;
                gEfxScenePaletteTransitionControlStorage.w[11] = layerGreenFx12;
                gEfxScenePaletteTransitionControlStorage.w[19] = layerBlueFx12;
                Map_SetLayerColor(2, (u16)((layerRedFx12 >> 12 & 0x1f) | ((layerGreenFx12 >> 12 & 0x1f) << 5) | ((layerBlueFx12 >> 12 & 0x1f) << 10)));
            }
            {
                s32 transitionStep = *(s32 *)&gEfxSceneColorTransitionStep;
                s32 layerRedFx12 = gEfxScenePaletteTransitionControlStorage.w[4] * transitionStep + gEfxScenePaletteTransitionControlStorage.w[5];
                s32 layerGreenFx12 = gEfxScenePaletteTransitionControlStorage.w[12] * transitionStep + gEfxScenePaletteTransitionControlStorage.w[13];
                s32 layerBlueFx12 = gEfxScenePaletteTransitionControlStorage.w[20] * transitionStep + gEfxScenePaletteTransitionControlStorage.w[21];
                u16 environmentLayerColor;
                gEfxScenePaletteTransitionControlStorage.w[5] = layerRedFx12;
                gEfxScenePaletteTransitionControlStorage.w[13] = layerGreenFx12;
                gEfxScenePaletteTransitionControlStorage.w[21] = layerBlueFx12;
                environmentLayerColor = (layerRedFx12 >> 12 & 0x1f) | ((layerGreenFx12 >> 12 & 0x1f) << 5) | ((layerBlueFx12 >> 12 & 0x1f) << 10);
                alphaValueFx12 = gEfxScenePaletteTransitionControlStorage.w[28] * transitionStep + gEfxScenePaletteTransitionControlStorage.w[29];
                gEfxScenePaletteTransitionControlStorage.w[29] = alphaValueFx12;
                Map_SetLayerColor(1, environmentLayerColor);
                Map_SetEnvironmentLayerAlpha(1, (alphaValueFx12 >> 12) & 0xff);
            }
        }
    }

    switch (gEfxSceneRuntimeControl.state) {
    case 0:
        return;
    case 1: {
        s8 environmentAlpha = Map_GetEnvironmentLayerAlpha(1);
        environmentAlpha = environmentAlpha - 1;
        if (environmentAlpha <= 1) environmentAlpha = 1;
        Map_SetEnvironmentLayerAlpha(1, (u8)environmentAlpha);
        break;
    }
    case 2: {
        s8 environmentAlpha = Map_GetEnvironmentLayerAlpha(1);
        environmentAlpha = environmentAlpha + 1;
        if (environmentAlpha > 0x1f) {
            gEfxSceneRuntimeControl.state = 0;
            environmentAlpha = 0x1f;
        }
        Map_SetEnvironmentLayerAlpha(1, (u8)environmentAlpha);
        break;
    }
    }
}

#pragma optimization_level 4
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset

extern void Efx_DrawInstancesByType(u32);
extern void EfxAux_DrawSharedPlaybackLists(void);

void Efx_DrawSceneInstances(void)
{
    if (EfxCommon_GetScenePlaybackGate() != 0) {
        Efx_DrawInstancesByType(2);
    }
    Efx_DrawInstancesByType(1);
    Efx_DrawInstancesByType(3);
    EfxAux_DrawSharedPlaybackLists();
}

extern void Efx_ReleaseAllResourcesAndInstancesThunk(void);
extern void Efx_NoopSceneRuntimeCleanupHook(void);
extern void EfxAudio_ResetArchiveCache(void);
extern void EfxCommon_ClearInstancesAndAuxiliaryResources(void);

void Efx_ReleaseSceneRuntimeResources(void)
{
    Efx_ReleaseAllResourcesAndInstancesThunk();
    Efx_NoopSceneRuntimeCleanupHook();
    EfxAudio_ResetArchiveCache();
    EfxCommon_ClearInstancesAndAuxiliaryResources();
}


void Efx_SetNewSpriteTextureXFlipEnabled(u32 v)
{
    gEfxSceneRuntimeControl.newSpriteTextureXFlipEnabled = v;
}


u32 Efx_GetNewSpriteTextureXFlipEnabled(void)
{
    return gEfxSceneRuntimeControl.newSpriteTextureXFlipEnabled;
}


void Efx_SetSceneRuntimeState(u32 sceneRuntimeState)
{
    gEfxSceneRuntimeControl.state = sceneRuntimeState;
}


u32 Efx_GetSceneRuntimeState(void)
{
    return gEfxSceneRuntimeControl.state;
}
