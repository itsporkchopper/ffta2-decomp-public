#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

typedef struct G {
    s32 currentFadeValuesFx12[2];
    s32 targetFadeValuesFx12[2];
    s32 fadeStepsFx12[2];
    u32 elapsedTransformSteps;
    u8 pad1[0x2b6 - 0x1c];
    u8 actorPaletteCount;
    u8 paletteBuffersInitialized;
    u8 transformPercent;
    u8 pad2[0x2c0 - 0x2b9];
    s32 mainBrightnessUpdatePending;
    s8 mainBlendBrightness;
    u8 pad3[3];
    s32 subBrightnessUpdatePending;
    s8 subBlendBrightness;
    u8 pad4[3];
    u32 mainFadeOverlayEnabled : 1;
} G;

typedef struct T {
    u32 paletteByteCount;
    u16 *baseColors;
    s32 *redStepsFx12;
    s32 *greenStepsFx12;
    s32 *blueStepsFx12;
    u16 *outputColors;
    u32 paletteAddressOffset;
    u32 componentStepsInitialized : 1;
} T;

typedef struct U {
    u16 *baseColors;
    s32 *redStepsFx12;
    s32 *greenStepsFx12;
    s32 *blueStepsFx12;
    u16 *outputColors;
    u8 colorCount;
} U;

typedef struct Nd {
    struct Nd *next;
} Nd;

extern G gGraphicsCurrentScreenFadeValues;
typedef s8 FadeByte;
extern FadeByte gGraphicsPreviousScreenFadeLevelsStorage[];
extern T gGraphicsFirstActorPaletteTransformBufferState[];
extern T gGraphicsMapPaletteTransformState[];
extern U gGraphicsBackdropPaletteTransformBuffers;
extern struct { u8 pad[0xb4]; u16 transformStepCount; } gGraphicsActorFifteenPaletteTransformRecordTail;

extern u8 *Battle_GetContext(void);
extern u32 PaletteHeap_GetMappedAddress(u32 paletteAddressOffset);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32 a, u16 *p);
extern s32 Color_CalculateLumaFx32(s32 red, s32 green, s32 blue);
extern u16 Color_ConvertLumaChromaToBgr555(s32 y, s32 u, s32 v, u8 *redOut, u8 *greenOut, u8 *blueOut);
extern s32 TransferQueue_Push(u32 a, u32 b, u16 *c, u32 size);
extern s32 Scene3D_HasWeatherResource(void);

#define CALC(t, vr, vg, vb) { \
    u16 p = (t)->baseColors[paletteColorIndex]; \
    vb = (u8)((p & 0x7c00) >> 10); \
    vg = (u8)((p & 0x3e0) >> 5); \
    vr = p & 0x1f; \
    Color_ConvertLumaChromaToBgr555(Color_CalculateLumaFx32(vr, vg, vb), -11563, 0x1bbb, &transformedRed, &transformedGreen, &transformedBlue); \
    (t)->redStepsFx12[paletteColorIndex] = (((transformedRed - vr) << 12) * gGraphicsCurrentScreenFadeValues.transformPercent / gGraphicsActorFifteenPaletteTransformRecordTail.transformStepCount) / 100; \
    (t)->greenStepsFx12[paletteColorIndex] = (((transformedGreen - vg) << 12) * gGraphicsCurrentScreenFadeValues.transformPercent / gGraphicsActorFifteenPaletteTransformRecordTail.transformStepCount) / 100; \
    (t)->blueStepsFx12[paletteColorIndex] = (((transformedBlue - vb) << 12) * gGraphicsCurrentScreenFadeValues.transformPercent / gGraphicsActorFifteenPaletteTransformRecordTail.transformStepCount) / 100; \
}
/* Each channel's extract (xr, xg, xb) and delta (dr, dg, db) is read once, so
 * expression propagation folds both into the sum, delta first. Summing into the
 * extract's own variable would keep red's extract a separate earlier statement:
 * r8's first clamp test shares the block, a second use. */
#define APPLY(t, jj, r8) { \
    u16 p = (t)->baseColors[jj]; \
    s32 dr, dg, db; \
    u8 xr, xg, xb; \
    xr = p & 0x1f; \
    xg = (p & 0x3e0) >> 5; \
    xb = (p & 0x7c00) >> 10; \
    dr = (gGraphicsCurrentScreenFadeValues.elapsedTransformSteps * (t)->redStepsFx12[jj]) >> 12; \
    dg = (gGraphicsCurrentScreenFadeValues.elapsedTransformSteps * (t)->greenStepsFx12[jj]) >> 12; \
    db = (gGraphicsCurrentScreenFadeValues.elapsedTransformSteps * (t)->blueStepsFx12[jj]) >> 12; \
    r8 = dr + xr; \
    outputGreenByte = dg + xg; \
    outputBlueByte = db + xb; \
    if (r8 > 0x1f) r8 = 0x1f; \
    if (outputGreenByte > 0x1f) outputGreenByte = 0x1f; \
    if (outputBlueByte > 0x1f) outputBlueByte = 0x1f; \
    (t)->outputColors[jj] = r8 | (outputGreenByte << 5) | (outputBlueByte << 10); \
}

void Graphics_UpdateFadesAndPaletteTransforms(void)
{
    T *actorPaletteTransform;
    s32 i;
    s32 mapPaletteIndex;
    u8 transformedRed;
    u8 transformedGreen;
    u32 paletteColorIndex;
    T *mapPaletteTransform;
    s32 mapBaseRed;
    s32 mapBaseGreen;
    Nd *actorNode;
    U *backdropTransform;
    u8 actorBaseBlue;
    s32 actorBaseRed;
    s32 actorBaseGreen;
    u8 mapBaseBlue;
    u8 transformedBlue;
    u8 actorOutputRed, mapOutputRed, backdropOutputRed;
    u8 outputGreenByte, outputBlueByte;

    i = 0;
    goto c0;
b0:
    if (gGraphicsCurrentScreenFadeValues.fadeStepsFx12[i] != 0) {
        gGraphicsCurrentScreenFadeValues.currentFadeValuesFx12[i] = gGraphicsCurrentScreenFadeValues.currentFadeValuesFx12[i] + gGraphicsCurrentScreenFadeValues.fadeStepsFx12[i];
        if ((gGraphicsCurrentScreenFadeValues.fadeStepsFx12[i] > 0 && gGraphicsCurrentScreenFadeValues.currentFadeValuesFx12[i] >= gGraphicsCurrentScreenFadeValues.targetFadeValuesFx12[i])
            || (gGraphicsCurrentScreenFadeValues.fadeStepsFx12[i] < 0 && gGraphicsCurrentScreenFadeValues.currentFadeValuesFx12[i] <= gGraphicsCurrentScreenFadeValues.targetFadeValuesFx12[i])) {
            gGraphicsCurrentScreenFadeValues.currentFadeValuesFx12[i] = gGraphicsCurrentScreenFadeValues.targetFadeValuesFx12[i];
            gGraphicsCurrentScreenFadeValues.fadeStepsFx12[i] = 0;
        }
    }
    if (gGraphicsPreviousScreenFadeLevelsStorage[i] != (gGraphicsCurrentScreenFadeValues.currentFadeValuesFx12[i] >> 12)) {
        gGraphicsPreviousScreenFadeLevelsStorage[i] = gGraphicsCurrentScreenFadeValues.currentFadeValuesFx12[i] >> 12;
        if (i == 0 && gGraphicsCurrentScreenFadeValues.mainFadeOverlayEnabled == 0) {
            gGraphicsCurrentScreenFadeValues.mainBrightnessUpdatePending = 1;
            gGraphicsCurrentScreenFadeValues.mainBlendBrightness = gGraphicsPreviousScreenFadeLevelsStorage[0];
        } else if (i == 1) {
            gGraphicsCurrentScreenFadeValues.subBrightnessUpdatePending = 1;
            gGraphicsCurrentScreenFadeValues.subBlendBrightness = gGraphicsPreviousScreenFadeLevelsStorage[1];
        }
    }
    i++;
c0:
    if (i < 2) goto b0;

    if (gGraphicsCurrentScreenFadeValues.elapsedTransformSteps >= gGraphicsActorFifteenPaletteTransformRecordTail.transformStepCount) {
        return;
    }
    actorNode = *(Nd **)(Battle_GetContext() + 0xc358);
    *(volatile u32 *)&gGraphicsCurrentScreenFadeValues.elapsedTransformSteps = gGraphicsCurrentScreenFadeValues.elapsedTransformSteps + 1;
    if (actorNode == 0) goto done1;
    i = 0;
    goto c1;
b1:
    if (actorNode == 0) goto done1;
    actorPaletteTransform = &gGraphicsFirstActorPaletteTransformBufferState[i];
    if (actorPaletteTransform->componentStepsInitialized == 0 && GraphicsTransferQueue_ContainsTransfer(PaletteHeap_GetMappedAddress(actorPaletteTransform->paletteAddressOffset), actorPaletteTransform->baseColors) == 0) {
        actorPaletteTransform->componentStepsInitialized = 1;
        paletteColorIndex = 0;
        goto cd1;
    bd1:
        CALC(actorPaletteTransform, actorBaseRed, actorBaseGreen, actorBaseBlue)
        paletteColorIndex++;
    cd1:
        if (paletteColorIndex < actorPaletteTransform->paletteByteCount / 2) goto bd1;
    } else if (actorPaletteTransform->componentStepsInitialized == 0) {
        goto skip1;
    }
    paletteColorIndex = 0;
    goto cd2;
bd2:
    APPLY(actorPaletteTransform, paletteColorIndex, actorOutputRed)
    paletteColorIndex++;
cd2:
    if (paletteColorIndex < actorPaletteTransform->paletteByteCount / 2) goto bd2;
    TransferQueue_Push(1, actorPaletteTransform->paletteAddressOffset, actorPaletteTransform->outputColors, actorPaletteTransform->paletteByteCount);
skip1:
    actorNode = actorNode->next;
    i++;
c1:
    if (i < gGraphicsCurrentScreenFadeValues.actorPaletteCount) goto b1;
done1:
    mapPaletteIndex = 0;
    goto cd5;
bd5:
    if (mapPaletteIndex == 1 && Scene3D_HasWeatherResource() == 0) goto nx5;
    mapPaletteTransform = &gGraphicsMapPaletteTransformState[mapPaletteIndex];
    if (mapPaletteTransform->componentStepsInitialized == 0 && GraphicsTransferQueue_ContainsTransfer(PaletteHeap_GetMappedAddress(mapPaletteTransform->paletteAddressOffset), mapPaletteTransform->baseColors) == 0) {
        mapPaletteTransform->componentStepsInitialized = 1;
        paletteColorIndex = 0;
        goto cd3;
    bd3:
        CALC(mapPaletteTransform, mapBaseRed, mapBaseGreen, mapBaseBlue)
        paletteColorIndex++;
    cd3:
        if (paletteColorIndex < mapPaletteTransform->paletteByteCount / 2) goto bd3;
    }
    if (mapPaletteTransform->componentStepsInitialized == 1) {
        paletteColorIndex = 0;
        goto cd4;
    bd4:
        APPLY(mapPaletteTransform, paletteColorIndex, mapOutputRed)
        paletteColorIndex++;
    cd4:
        if (paletteColorIndex < mapPaletteTransform->paletteByteCount / 2) goto bd4;
        TransferQueue_Push(1, mapPaletteTransform->paletteAddressOffset, mapPaletteTransform->outputColors, mapPaletteTransform->paletteByteCount);
    }
nx5:
    mapPaletteIndex++;
cd5:
    if (mapPaletteIndex < 2) goto bd5;
    backdropTransform = &gGraphicsBackdropPaletteTransformBuffers;
    i = 0;
    goto cd6;
bd6:
    APPLY(backdropTransform, i, backdropOutputRed)
    i++;
cd6:
    if (i < backdropTransform->colorCount) goto bd6;
}
