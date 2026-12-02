#include "graphics_fade_state.h"
#include "unit_actor.h"
#include "battle_context.h"

/* .bss is laid out in reverse definition order: sub BG scroll, then fade state. */
// linker-alias: gGraphicsTargetScreenFadeValues gGraphicsCurrentScreenFadeValues 0x8 .bss
// linker-alias: gGraphicsScreenFadeSteps gGraphicsCurrentScreenFadeValues 0x10 .bss
// linker-alias: gGraphicsPaletteTransformElapsedSteps gGraphicsCurrentScreenFadeValues 0x18 .bss
// linker-alias: gGraphicsFirstActorPaletteTransformBufferState gGraphicsCurrentScreenFadeValues 0x1c .bss
// linker-alias: gGraphicsFirstActorPaletteTransformAddress gGraphicsCurrentScreenFadeValues 0x34 .bss
// linker-alias: gGraphicsFirstActorPaletteTransformReadyFlagStorage gGraphicsCurrentScreenFadeValues 0x38 .bss
// linker-alias: gGraphicsActorPaletteTransformRecordsOneThroughFourteen gGraphicsCurrentScreenFadeValues 0x3c .bss
// linker-alias: gGraphicsActorFifteenPaletteTransformByteCount gGraphicsCurrentScreenFadeValues 0x1fc .bss
// linker-alias: gGraphicsActorFifteenPaletteTransformRecordTail gGraphicsCurrentScreenFadeValues 0x200 .bss
// linker-alias: gGraphicsActorPaletteTransformRecordsSixteenAndSeventeen gGraphicsCurrentScreenFadeValues 0x21c .bss
// linker-alias: gGraphicsMapPaletteTransformState gGraphicsCurrentScreenFadeValues 0x25c .bss
// linker-alias: gGraphicsWeatherPaletteTransformState gGraphicsCurrentScreenFadeValues 0x27c .bss
// linker-alias: gGraphicsBackdropPaletteTransformBuffers gGraphicsCurrentScreenFadeValues 0x29c .bss
// linker-alias: gGraphicsBackdropPaletteColorCount gGraphicsCurrentScreenFadeValues 0x2b0 .bss
// linker-alias: gGraphicsBackdropPaletteColorCountResetGap gGraphicsCurrentScreenFadeValues 0x2b1 .bss
// linker-alias: gGraphicsPaletteTransformStepCount gGraphicsCurrentScreenFadeValues 0x2b4 .bss
// linker-alias: gGraphicsActorPaletteTransformCount gGraphicsCurrentScreenFadeValues 0x2b6 .bss
// linker-alias: gGraphicsScenePaletteTransformActive gGraphicsCurrentScreenFadeValues 0x2b7 .bss
// linker-alias: gGraphicsPaletteTransformStrengthPercent gGraphicsCurrentScreenFadeValues 0x2b8 .bss
// linker-alias: gGraphicsPaletteTransformStrengthPercentResetGap gGraphicsCurrentScreenFadeValues 0x2b9 .bss
// linker-alias: gGraphicsUntrackedPaletteAllocationKey gGraphicsCurrentScreenFadeValues 0x2bc .bss
// linker-alias: gGraphicsMainBrightnessUpdatePending gGraphicsCurrentScreenFadeValues 0x2c0 .bss
// linker-alias: gGraphicsMainBlendBrightness gGraphicsCurrentScreenFadeValues 0x2c4 .bss
// linker-alias: gGraphicsMainBlendBrightnessResetGap gGraphicsCurrentScreenFadeValues 0x2c5 .bss
// linker-alias: gGraphicsSubBrightnessUpdatePending gGraphicsCurrentScreenFadeValues 0x2c8 .bss
// linker-alias: gGraphicsSubBlendBrightness gGraphicsCurrentScreenFadeValues 0x2cc .bss
// linker-alias: gGraphicsSubBlendBrightnessResetGap gGraphicsCurrentScreenFadeValues 0x2cd .bss
// linker-alias: gGraphicsScreenFadeControlFlags gGraphicsCurrentScreenFadeValues 0x2d0 .bss
// linker-alias: gGraphicsScreenFadeControlFlagsResetTailWord gGraphicsCurrentScreenFadeValues 0x2d4 .bss
GraphicsFadeState gGraphicsCurrentScreenFadeValues;

// linker-alias: gSubBgScrollX gSubBgScrollEnabled 4 .bss
// linker-alias: gSubBgScrollY gSubBgScrollEnabled 20 .bss
struct {
    u8 enabled[4];
    u32 x[4];
    u32 y[4];
} gSubBgScrollEnabled;

extern u32 gSubBgScrollX[4];
extern u32 gSubBgScrollY[4];

typedef struct {
    u32 screenMask;
    u32 mode;
    u8 targetPercent;
    u8 reserved09;
    u16 frameCount;
    u8 showMainOverlay;
} ScreenFadeDescriptor;


typedef struct {
    u32 mode;
    u8 transformPercent;
    u8 reserved05;
    u16 stepCountMinusOne;
} ScenePaletteTransformParameters;

typedef struct {
    s32 paletteAddressOffset;
    u8 remainingRecordBytes[28];
} ActorPaletteTransformAddressView;

extern s32 gGraphicsScreenFadeSteps[];
extern s32 gGraphicsTargetScreenFadeValues[];
extern s8 gGraphicsPreviousScreenFadeLevelsStorage[];
extern ScenePaletteTransformEntry gGraphicsFirstActorPaletteTransformBufferState[];
extern ScenePaletteTransformEntry gGraphicsMapPaletteTransformState[];
extern BackdropPaletteTransformView gGraphicsBackdropPaletteTransformBuffers;
extern struct {
    u8 precedingStateBytes[0xb4];
    u16 transformStepCount;
} gGraphicsActorFifteenPaletteTransformRecordTail;
extern ActorPaletteTransformAddressView gGraphicsFirstActorPaletteTransformAddress[];
extern u8 gGraphicsPaletteTransformElapsedSteps[];

extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern s32 Mem_FreeAny(s32 address);

void Graphics_InitializeFadeState(void)
{
    MI_CpuFill8(&gGraphicsCurrentScreenFadeValues, 0, 0x2d8);
    gGraphicsCurrentScreenFadeValues.untrackedPaletteAllocationKey = -1;
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

extern BattleContext *Battle_GetContext(void);
extern u32 PaletteHeap_GetMappedAddress(u32 paletteAddressOffset);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32 sourceBuffer, u16 *destination);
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
    ScenePaletteTransformEntry *actorPaletteTransform;
    s32 i;
    s32 mapPaletteIndex;
    u8 transformedRed;
    u8 transformedGreen;
    u32 paletteColorIndex;
    ScenePaletteTransformEntry *mapPaletteTransform;
    s32 mapBaseRed;
    s32 mapBaseGreen;
    UnitActor *actorNode;
    BackdropPaletteTransformView *backdropTransform;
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
    actorNode = Battle_GetContext()->actorManager.activeActorHead;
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
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
#pragma opt_loop_invariants reset
#undef CALC
#undef APPLY

extern void Graphics_SetScreenBlendBrightness(s32 blendBrightness, s32 screenSelectMask);

void Graphics_FlushPendingScreenBrightness(void)
{
    if (gGraphicsCurrentScreenFadeValues.mainBrightnessUpdatePending != 0) {
        gGraphicsCurrentScreenFadeValues.mainBrightnessUpdatePending = 0;
        Graphics_SetScreenBlendBrightness(gGraphicsCurrentScreenFadeValues.mainBlendBrightness, 2);
    }
    if (gGraphicsCurrentScreenFadeValues.subBrightnessUpdatePending != 0) {
        gGraphicsCurrentScreenFadeValues.subBrightnessUpdatePending = 0;
        Graphics_SetScreenBlendBrightness(gGraphicsCurrentScreenFadeValues.subBlendBrightness, 4);
    }
}

s32 Graphics_IsScreenFadeComplete(s32 screenMask)
{
    switch (screenMask) {
    case 1:
    case 2:
        return gGraphicsScreenFadeSteps[screenMask - 1] == 0;
    case 3:
        return gGraphicsCurrentScreenFadeValues.fadeStepsFx12[0] == 0 && gGraphicsCurrentScreenFadeValues.fadeStepsFx12[1] == 0;
    default:
        return 1;
    }
}

extern s32 _s32_div_f(s32 a, s32 b);

s32 Graphics_CalculateFadeStep(s32 screenId, s32 frameCount)
{
    return _s32_div_f(gGraphicsTargetScreenFadeValues[screenId - 1] - gGraphicsCurrentScreenFadeValues.currentFadeValuesFx12[screenId - 1], frameCount + 1);
}

s32 Graphics_ConfigureScreenFadeFromDescriptor(ScreenFadeDescriptor *descriptor)
{
    u32 targetPercent = descriptor->targetPercent;
    if (targetPercent > 100) {
        targetPercent = 100;
    }
    descriptor->targetPercent = targetPercent;
    if (descriptor->screenMask & 1) {
        if (gGraphicsCurrentScreenFadeValues.suppressNextMainFade == 0) {
            switch (descriptor->mode) {
            case 1:
            case 2:
                gGraphicsCurrentScreenFadeValues.targetFadeValuesFx12[0] = ((descriptor->targetPercent - 100) << 16) / 100;
                break;
            case 3:
            case 4:
                gGraphicsCurrentScreenFadeValues.targetFadeValuesFx12[0] = (descriptor->targetPercent << 16) / 100;
                break;
            }
            gGraphicsCurrentScreenFadeValues.fadeStepsFx12[0] = Graphics_CalculateFadeStep(1, descriptor->frameCount);
            gGraphicsCurrentScreenFadeValues.mainFadeOverlayEnabled = descriptor->showMainOverlay;
            if (descriptor->mode == 1 || descriptor->mode == 4) {
                if (gGraphicsCurrentScreenFadeValues.fadeStepsFx12[0] < 0) {
                    goto n1;
                }
            }
            if (descriptor->mode == 2) { if (descriptor == 0) goto n1; goto n1; }
n1:
            ;
        } else {
            gGraphicsCurrentScreenFadeValues.suppressNextMainFade = 0;
        }
    }
    if (descriptor->screenMask & 2) {
        if (gGraphicsCurrentScreenFadeValues.suppressNextSubFade == 0) {
            switch (descriptor->mode) {
            case 1:
            case 2:
                gGraphicsCurrentScreenFadeValues.targetFadeValuesFx12[1] = ((descriptor->targetPercent - 100) << 16) / 100;
                break;
            case 3:
            case 4:
                gGraphicsCurrentScreenFadeValues.targetFadeValuesFx12[1] = (descriptor->targetPercent << 16) / 100;
                break;
            }
            gGraphicsCurrentScreenFadeValues.fadeStepsFx12[1] = Graphics_CalculateFadeStep(2, descriptor->frameCount);
            if (descriptor->mode == 1 || descriptor->mode == 4) {
                if (gGraphicsCurrentScreenFadeValues.fadeStepsFx12[1] < 0) {
                    goto n2;
                }
            }
            if (descriptor->mode == 2) { if (descriptor == 0) goto n2; goto n2; }
n2:
            ;
        } else {
            gGraphicsCurrentScreenFadeValues.suppressNextSubFade = 0;
        }
    }
    return 1;
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

extern void *Mem_AllocByCategory(u32 n, u32 z);
extern void MI_CpuCopy8(void *s, void *d, u32 n);
extern u32 UnitActor_GetPaletteData(void *manager, void *node, void *out);
extern u32 UnitActor_GetPaletteAddress(void *node);
extern void UnitActor_SetPaletteUpdatesEnabled(void *node, u32 z);
extern void TransferQueue_PushPriority(u32 a, void *b, u32 c, u32 d);
extern void Map_GetPaletteAddressAndSize(void *paletteAddressOut, void *paletteSizeOut);
extern void Scene3D_GetWeatherResourceName(void *out, void *n);
extern u8 *UiTexture_FindByName(void *k);
extern u32 UiTexture_GetPaletteAddress(void *a, u32 i);
extern u16 *Scene3D_GetBackdropGradientColors(u8 *gradientStopCountOut);

#define FREE5(t) { \
    if ((t)->baseColors != 0) Mem_FreeAny((s32)(t)->baseColors); \
    if ((t)->outputColors != 0) Mem_FreeAny((s32)(t)->outputColors); \
    if ((t)->redStepsFx12 != 0) Mem_FreeAny((s32)(t)->redStepsFx12); \
    if ((t)->greenStepsFx12 != 0) Mem_FreeAny((s32)(t)->greenStepsFx12); \
    if ((t)->blueStepsFx12 != 0) Mem_FreeAny((s32)(t)->blueStepsFx12); \
}
#define ALLOC4(t) { \
    (t)->outputColors = Mem_AllocByCategory((t)->paletteByteCount, 0); \
    (t)->redStepsFx12 = Mem_AllocByCategory(((t)->paletteByteCount >> 1) << 2, 0); \
    (t)->greenStepsFx12 = Mem_AllocByCategory(((t)->paletteByteCount >> 1) << 2, 0); \
    (t)->blueStepsFx12 = Mem_AllocByCategory(((t)->paletteByteCount >> 1) << 2, 0); \
}

/* Locals are deliberately shared across unrelated roles (one counter j0 for every
 * outer loop, one ScenePaletteTransformEntry pointer t, reused channel/clamp temps): under opt_lifetimes off
 * this sharing reproduces the original register allocation. */
s32 Graphics_ConfigureScenePaletteTransform(ScenePaletteTransformParameters *parametersInput)
{
    u8 clampedActorGreen;
    ScenePaletteTransformEntry *t0;
    s32 backdropBaseColor;
    s32 backdropBaseRed;
    s32 r;
    u8 y2;
    u32 actorPaletteDataAddress;
    u8 redComponentValue;
    UnitActor *actorRebaseNode;
    u32 clampedBackdropRed;
    s32 basePaletteColor;
    BackdropPaletteTransformView *backdropTransform;
    BattleContext *battleContext;
    u8 b2;
    u32 x1;
    ScenePaletteTransformParameters *parameters;
    u8 transformedRed;
    u8 weatherResourceName[0x40];
    u8 transformedGreen;
    ScenePaletteTransformEntry *t;
    s32 i0;
    s32 baseGreen;
    s32 j0;
    u32 clampedActorBlue;
    u32 clampedBackdropBlue;
    u16 baseBlue;
    u8 *weatherTexture;
    u32 clampedBackdropGreen;
    u32 weatherNameBufferSize;
    u8 transformedBlue;
    u8 clampedActorRed;
    UnitActor *actorSetupNode;

    parameters = parametersInput;
    {
        u32 clampedTransformPercent = parameters->transformPercent;
        if (clampedTransformPercent > 100) {
            clampedTransformPercent = 100;
        }
        parameters->transformPercent = clampedTransformPercent;
    }
    switch (parameters->mode) {
    case 1:
        if (gGraphicsCurrentScreenFadeValues.paletteBuffersInitialized == 1) {
            j0 = 0;
            goto cd1;
        bd1:
            t0 = &gGraphicsFirstActorPaletteTransformBufferState[j0];
            FREE5(t0)
            j0++;
        cd1:
            if (j0 < gGraphicsCurrentScreenFadeValues.actorPaletteCount) goto bd1;
            j0 = 0;
            goto cd2;
        bd2:
            if (j0 == 1 && Scene3D_HasWeatherResource() == 0) goto nx2;
            t = &gGraphicsMapPaletteTransformState[j0];
            FREE5(t)
        nx2:
            j0++;
        cd2:
            if (j0 < 2) goto bd2;
            t = (ScenePaletteTransformEntry *)&gGraphicsBackdropPaletteTransformBuffers;
            if (((BackdropPaletteTransformView *)t)->baseColors != 0) Mem_FreeAny((s32)((BackdropPaletteTransformView *)t)->baseColors);
            if (((BackdropPaletteTransformView *)t)->redStepsFx12 != 0) Mem_FreeAny((s32)((BackdropPaletteTransformView *)t)->redStepsFx12);
            if (((BackdropPaletteTransformView *)t)->greenStepsFx12 != 0) Mem_FreeAny((s32)((BackdropPaletteTransformView *)t)->greenStepsFx12);
            if (((BackdropPaletteTransformView *)t)->blueStepsFx12 != 0) Mem_FreeAny((s32)((BackdropPaletteTransformView *)t)->blueStepsFx12);
            MI_CpuFill8(gGraphicsPaletteTransformElapsedSteps, 0, 0x2a8);
            gGraphicsCurrentScreenFadeValues.untrackedPaletteAllocationKey = -1;
        }
        battleContext = Battle_GetContext();
        actorSetupNode = battleContext->actorManager.activeActorHead;
        gGraphicsCurrentScreenFadeValues.actorPaletteCount = 0;
        goto wc;
    wb:
        gGraphicsCurrentScreenFadeValues.actorPaletteCount++;
        actorSetupNode = actorSetupNode->next;
    wc:
        if (actorSetupNode != 0) goto wb;
        actorSetupNode = battleContext->actorManager.activeActorHead;
        j0 = 0;
        goto cd3;
    bd3:
        t = &gGraphicsFirstActorPaletteTransformBufferState[j0];
        t->paletteByteCount = UnitActor_GetPaletteData((u8 *)&battleContext->actorManager, actorSetupNode, &actorPaletteDataAddress);
        t->paletteAddressOffset = UnitActor_GetPaletteAddress(actorSetupNode);
        t->baseColors = Mem_AllocByCategory(t->paletteByteCount, 0);
        TransferQueue_PushPriority(0x24, t->baseColors, PaletteHeap_GetMappedAddress(t->paletteAddressOffset), t->paletteByteCount);
        ALLOC4(t)
        UnitActor_SetPaletteUpdatesEnabled(actorSetupNode, 0);
        actorSetupNode = actorSetupNode->next;
        j0++;
    cd3:
        if (j0 < gGraphicsCurrentScreenFadeValues.actorPaletteCount) goto bd3;
        t = &gGraphicsMapPaletteTransformState[0];
        Map_GetPaletteAddressAndSize(&t->paletteAddressOffset, t);
        TransferQueue_PushPriority(0x24, t->baseColors = Mem_AllocByCategory(t->paletteByteCount, 0), t->paletteAddressOffset + 0x6894000, t->paletteByteCount);
        ALLOC4(t)
        if (Scene3D_HasWeatherResource() != 0) {
            weatherNameBufferSize = 0x40;
            Scene3D_GetWeatherResourceName(weatherResourceName, &weatherNameBufferSize);
            t = &gGraphicsMapPaletteTransformState[1];
            weatherTexture = UiTexture_FindByName(weatherResourceName);
            t->paletteAddressOffset = UiTexture_GetPaletteAddress(weatherTexture, 0);
            t->paletteByteCount = *(u16 *)(weatherTexture + 0x12);
            TransferQueue_PushPriority(0x24, t->baseColors = Mem_AllocByCategory(t->paletteByteCount, 0), t->paletteAddressOffset + 0x6894000, t->paletteByteCount);
            ALLOC4(t)
        }
        backdropTransform = &gGraphicsBackdropPaletteTransformBuffers;
        backdropTransform->outputColors = Scene3D_GetBackdropGradientColors(&backdropTransform->colorCount);
        backdropTransform->baseColors = Mem_AllocByCategory(backdropTransform->colorCount * 2, 0);
        MI_CpuCopy8(backdropTransform->outputColors, backdropTransform->baseColors, backdropTransform->colorCount * 2);
        backdropTransform->redStepsFx12 = Mem_AllocByCategory(backdropTransform->colorCount * 4, 0);
        backdropTransform->greenStepsFx12 = Mem_AllocByCategory(backdropTransform->colorCount * 4, 0);
        backdropTransform->blueStepsFx12 = Mem_AllocByCategory(backdropTransform->colorCount * 4, 0);
        j0 = 0;
        goto cd4;
    bd4:
        {
        i0 = backdropTransform->baseColors[j0];
        backdropBaseRed = i0 & 0x1f;
        y2 = (u8)((i0 & 0x3e0) >> 5);
        r = (u8)((i0 & 0x7c00) >> 10);
        Color_ConvertLumaChromaToBgr555(Color_CalculateLumaFx32(backdropBaseRed, y2, r), -11563, 0x1bbb, &transformedRed, &transformedGreen, &transformedBlue);
        backdropTransform->redStepsFx12[j0] = ((((s32)transformedRed - (s32)backdropBaseRed) * 4096) * parameters->transformPercent / (parameters->stepCountMinusOne + 1)) / 100;
        backdropTransform->greenStepsFx12[j0] = ((((s32)transformedGreen - (s32)y2) * 4096) * parameters->transformPercent / (parameters->stepCountMinusOne + 1)) / 100;
        backdropTransform->blueStepsFx12[j0] = ((((s32)transformedBlue - (s32)r) * 4096) * parameters->transformPercent / (parameters->stepCountMinusOne + 1)) / 100;
        }
        j0++;
    cd4:
        if (j0 < backdropTransform->colorCount) goto bd4;
        break;
    case 0:
        if (gGraphicsCurrentScreenFadeValues.paletteBuffersInitialized == 0) {
            return 0;
        }
        actorRebaseNode = Battle_GetContext()->actorManager.activeActorHead;
        j0 = 0;
        goto cd6;
    bd6:
        if (actorRebaseNode == 0) goto ex6;
        t = &gGraphicsFirstActorPaletteTransformBufferState[j0];
        i0 = 0;
        goto cd5;
    bd5:
        {
        basePaletteColor = t->baseColors[i0];
        x1 = gGraphicsActorFifteenPaletteTransformRecordTail.transformStepCount;
        redComponentValue = basePaletteColor & 0x1f;
        baseGreen = (u8)((basePaletteColor & 0x3e0) >> 5);
        baseBlue = (u8)((basePaletteColor & 0x7c00) >> 10);
        transformedRed = redComponentValue + ((s32)((u32)x1 * (u32)t->redStepsFx12[i0]) >> 12);
        transformedGreen = baseGreen + ((s32)((u32)x1 * (u32)t->greenStepsFx12[i0]) >> 12);
        transformedBlue = baseBlue + ((s32)((u32)x1 * (u32)t->blueStepsFx12[i0]) >> 12);
        t->redStepsFx12[i0] = ((((s32)redComponentValue - (s32)transformedRed) * 4096) * (100 - parameters->transformPercent) / (parameters->stepCountMinusOne + 1)) / 100;
        t->greenStepsFx12[i0] = ((((s32)baseGreen - (s32)transformedGreen) * 4096) * (100 - parameters->transformPercent) / (parameters->stepCountMinusOne + 1)) / 100;
        t->blueStepsFx12[i0] = ((((s32)baseBlue - (s32)transformedBlue) * 4096) * (100 - parameters->transformPercent) / (parameters->stepCountMinusOne + 1)) / 100;
        { clampedActorBlue = transformedBlue; clampedActorGreen = transformedGreen; clampedActorRed = transformedRed;
        if (clampedActorRed > 0x1f) clampedActorRed = 0x1f;
        if (clampedActorGreen > 0x1f) clampedActorGreen = 0x1f;
        if (clampedActorBlue > 0x1f) clampedActorBlue = 0x1f;
        t->baseColors[i0] = clampedActorRed | (clampedActorGreen << 5) | (clampedActorBlue << 10); }
        }
        i0++;
    cd5:
        if ((u32)i0 < t->paletteByteCount / 2) goto bd5;
        actorRebaseNode = actorRebaseNode->next;
        j0++;
    cd6:
        if (j0 < gGraphicsCurrentScreenFadeValues.actorPaletteCount) goto bd6;
    ex6:
        j0 = 0;
        goto cd8;
    bd8:
        if (j0 == 1 && Scene3D_HasWeatherResource() == 0) goto nx8;
        t = &gGraphicsMapPaletteTransformState[j0];
        r = 0;
        goto cd7;
    bd7:
        {
        basePaletteColor = t->baseColors[r];
        x1 = gGraphicsActorFifteenPaletteTransformRecordTail.transformStepCount;
        y2 = basePaletteColor & 0x1f;
        baseGreen = (u8)((basePaletteColor & 0x3e0) >> 5);
        baseBlue = (u8)((basePaletteColor & 0x7c00) >> 10);
        transformedRed = y2 + ((s32)((u32)x1 * (u32)t->redStepsFx12[r]) >> 12);
        transformedGreen = baseGreen + ((s32)((u32)x1 * (u32)t->greenStepsFx12[r]) >> 12);
        transformedBlue = baseBlue + ((s32)((u32)x1 * (u32)t->blueStepsFx12[r]) >> 12);
        t->redStepsFx12[r] = ((((s32)y2 - (s32)transformedRed) * 4096) * (100 - parameters->transformPercent) / (parameters->stepCountMinusOne + 1)) / 100;
        t->greenStepsFx12[r] = ((((s32)baseGreen - (s32)transformedGreen) * 4096) * (100 - parameters->transformPercent) / (parameters->stepCountMinusOne + 1)) / 100;
        t->blueStepsFx12[r] = ((((s32)baseBlue - (s32)transformedBlue) * 4096) * (100 - parameters->transformPercent) / (parameters->stepCountMinusOne + 1)) / 100;
        { x1 = transformedBlue; b2 = transformedGreen; redComponentValue = transformedRed;
        if (redComponentValue > 0x1f) redComponentValue = 0x1f;
        if (b2 > 0x1f) b2 = 0x1f;
        if (x1 > 0x1f) x1 = 0x1f;
        t->baseColors[r] = redComponentValue | (b2 << 5) | (x1 << 10); }
        }
        r++;
    cd7:
        if ((u32)r < t->paletteByteCount / 2) goto bd7;
    nx8:
        j0++;
    cd8:
        if (j0 < 2) goto bd8;
        t0 = (ScenePaletteTransformEntry *)&gGraphicsBackdropPaletteTransformBuffers;
        j0 = 0;
        goto cd9;
    bd9:
        {
        backdropBaseColor = ((BackdropPaletteTransformView *)t0)->baseColors[j0];
        b2 = backdropBaseColor & 0x1f;
        x1 = gGraphicsActorFifteenPaletteTransformRecordTail.transformStepCount;
        baseGreen = (u8)((backdropBaseColor & 0x3e0) >> 5);
        baseBlue = (u8)((backdropBaseColor & 0x7c00) >> 10);
        transformedRed = b2 + ((s32)((u32)x1 * (u32)((BackdropPaletteTransformView *)t0)->redStepsFx12[j0]) >> 12);
        transformedGreen = baseGreen + ((s32)((u32)x1 * (u32)((BackdropPaletteTransformView *)t0)->greenStepsFx12[j0]) >> 12);
        transformedBlue = baseBlue + ((s32)((u32)x1 * (u32)((BackdropPaletteTransformView *)t0)->blueStepsFx12[j0]) >> 12);
        ((BackdropPaletteTransformView *)t0)->redStepsFx12[j0] = ((((s32)b2 - (s32)transformedRed) * 4096) * (100 - parameters->transformPercent) / (parameters->stepCountMinusOne + 1)) / 100;
        ((BackdropPaletteTransformView *)t0)->greenStepsFx12[j0] = ((((s32)baseGreen - (s32)transformedGreen) * 4096) * (100 - parameters->transformPercent) / (parameters->stepCountMinusOne + 1)) / 100;
        ((BackdropPaletteTransformView *)t0)->blueStepsFx12[j0] = ((((s32)baseBlue - (s32)transformedBlue) * 4096) * (100 - parameters->transformPercent) / (parameters->stepCountMinusOne + 1)) / 100;
        { clampedBackdropBlue = transformedBlue; clampedBackdropGreen = transformedGreen; clampedBackdropRed = transformedRed;
        if (clampedBackdropRed > 0x1f) clampedBackdropRed = 0x1f;
        if (clampedBackdropGreen > 0x1f) clampedBackdropGreen = 0x1f;
        if (clampedBackdropBlue > 0x1f) clampedBackdropBlue = 0x1f;
        ((BackdropPaletteTransformView *)t0)->baseColors[j0] = clampedBackdropRed | (clampedBackdropGreen << 5) | (clampedBackdropBlue << 10); }
        }
        j0++;
    cd9:
        if (j0 < ((BackdropPaletteTransformView *)t0)->colorCount) goto bd9;
        break;
    default:
        return 0;
    }
    gGraphicsCurrentScreenFadeValues.paletteBuffersInitialized = 1;
    gGraphicsActorFifteenPaletteTransformRecordTail.transformStepCount = parameters->stepCountMinusOne + 1;
    gGraphicsCurrentScreenFadeValues.transformPercent = parameters->transformPercent;
    gGraphicsCurrentScreenFadeValues.elapsedTransformSteps = 0;
    return 1;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
#undef FREE5
#undef ALLOC4

s32 Graphics_IsPaletteTransformComplete(void)
{
    return gGraphicsCurrentScreenFadeValues.elapsedTransformSteps >= gGraphicsActorFifteenPaletteTransformRecordTail.transformStepCount;
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Graphics_ReleasePaletteTransformBuffers(void)
{
    s32 paletteEntryIndex;
    ScenePaletteTransformEntry *actorPaletteTransform;
    UnitActor *actorCursor;
    ScenePaletteTransformEntry *mapPaletteTransform;
    u32 *backdropBufferAddresses;

    actorCursor = Battle_GetContext()->actorManager.activeActorHead;
    if (Graphics_IsPaletteTransformComplete() == 0) {
        return;
    }
    paletteEntryIndex = 0;
    goto c1;
b1:
    actorPaletteTransform = &gGraphicsFirstActorPaletteTransformBufferState[paletteEntryIndex];
    if (actorPaletteTransform->baseColors) Mem_FreeAny((s32)actorPaletteTransform->baseColors);
    if (actorPaletteTransform->outputColors) Mem_FreeAny((s32)actorPaletteTransform->outputColors);
    if (actorPaletteTransform->redStepsFx12) Mem_FreeAny((s32)actorPaletteTransform->redStepsFx12);
    if (actorPaletteTransform->greenStepsFx12) Mem_FreeAny((s32)actorPaletteTransform->greenStepsFx12);
    if (actorPaletteTransform->blueStepsFx12) Mem_FreeAny((s32)actorPaletteTransform->blueStepsFx12);
    if (actorCursor != 0) {
        UnitActor_SetPaletteUpdatesEnabled(actorCursor, 1);
        actorCursor = actorCursor->next;
    }
    paletteEntryIndex++;
c1:
    if (paletteEntryIndex < gGraphicsCurrentScreenFadeValues.actorPaletteCount) goto b1;
    paletteEntryIndex = 0;
    goto c2;
b2:
    if (paletteEntryIndex == 1) {
        if (Scene3D_HasWeatherResource() == 0) goto n2;
    }
    mapPaletteTransform = &gGraphicsMapPaletteTransformState[paletteEntryIndex];
    if (mapPaletteTransform->baseColors) Mem_FreeAny((s32)mapPaletteTransform->baseColors);
    if (mapPaletteTransform->outputColors) Mem_FreeAny((s32)mapPaletteTransform->outputColors);
    if (mapPaletteTransform->redStepsFx12) Mem_FreeAny((s32)mapPaletteTransform->redStepsFx12);
    if (mapPaletteTransform->greenStepsFx12) Mem_FreeAny((s32)mapPaletteTransform->greenStepsFx12);
    if (mapPaletteTransform->blueStepsFx12) Mem_FreeAny((s32)mapPaletteTransform->blueStepsFx12);
n2:
    paletteEntryIndex++;
c2:
    if (paletteEntryIndex < 2) goto b2;
    backdropBufferAddresses = (u32 *)&gGraphicsBackdropPaletteTransformBuffers;
    if (backdropBufferAddresses[0]) Mem_FreeAny((s32)backdropBufferAddresses[0]);
    if (backdropBufferAddresses[1]) Mem_FreeAny((s32)backdropBufferAddresses[1]);
    if (backdropBufferAddresses[2]) Mem_FreeAny((s32)backdropBufferAddresses[2]);
    if (backdropBufferAddresses[3]) Mem_FreeAny((s32)backdropBufferAddresses[3]);
    MI_CpuFill8(gGraphicsPaletteTransformElapsedSteps, 0, 0x2a8);
    gGraphicsCurrentScreenFadeValues.untrackedPaletteAllocationKey = -1;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset

#pragma opt_common_subs off
#pragma opt_loop_invariants off

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Graphics_RecordUntrackedPaletteAllocation(s32 key)
{
    s32 actorPaletteIndex = 0;
    goto cond;
body:
    if (key == gGraphicsFirstActorPaletteTransformAddress[actorPaletteIndex].paletteAddressOffset) {
        return;
    }
    actorPaletteIndex++;
cond:
    if (actorPaletteIndex < gGraphicsCurrentScreenFadeValues.actorPaletteCount) goto body;
    gGraphicsCurrentScreenFadeValues.untrackedPaletteAllocationKey = key;
}
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset

extern u16 gGraphicsLumaChromaPaletteUploadStorage[];
extern void DC_FlushRange(void *p, u32 n);
extern void GX_BeginLoadTexPltt(void);
extern void GX_LoadTexPltt(void *p, u32 d, u32 n);
extern void GX_EndLoadTexPltt(void);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void GraphicsTransfer_LoadLumaChromaTexturePalette(u16 *sourceColors, u32 paletteAddressOffset, u32 byteCount)
{
    s32 i;
    u8 outputRed;
    u8 outputGreen;
    u8 outputBlue;
    s32 n1;
    s32 red, green, blue;

    if (gGraphicsCurrentScreenFadeValues.paletteBuffersInitialized != 1 || byteCount != 0x40) {
        return;
    }
    i = 0;
    goto c1;
b1:
    if (paletteAddressOffset == gGraphicsFirstActorPaletteTransformAddress[i].paletteAddressOffset) {
        return;
    }
    i++;
c1:
    if (i < gGraphicsCurrentScreenFadeValues.actorPaletteCount) goto b1;
    MI_CpuFill8(gGraphicsLumaChromaPaletteUploadStorage, 0, byteCount);
    i = 0;
    goto c2;
b2:
    red = ((volatile u16 *)sourceColors)[i] & 0x1f;
    outputRed = red;
    green = ((((volatile u16 *)sourceColors)[i] & 0x3e0) >> 5) & 0xff;
    outputGreen = green;
    blue = ((((volatile u16 *)sourceColors)[i] & 0x7c00) >> 10) & 0xff;
    outputBlue = blue;
    Color_ConvertLumaChromaToBgr555(Color_CalculateLumaFx32(red, green, blue), -0x2d2b, 0x1bbb, &outputRed, &outputGreen, &outputBlue);
    gGraphicsLumaChromaPaletteUploadStorage[i] = outputRed | (outputGreen << 5) | (outputBlue << 10);
    i++;
c2:
    if (i < byteCount / 2) goto b2;
    DC_FlushRange(gGraphicsLumaChromaPaletteUploadStorage, 0x40);
    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(gGraphicsLumaChromaPaletteUploadStorage, paletteAddressOffset, byteCount);
    GX_EndLoadTexPltt();
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
#pragma opt_loop_invariants reset

s32 Graphics_HasScenePaletteTransform(void)
{
    return gGraphicsCurrentScreenFadeValues.paletteBuffersInitialized == 1;
}

s32 Graphics_GetScreenBlendBrightness(s32 screenId)
{
    switch (screenId) {
    case 1:
        return gGraphicsCurrentScreenFadeValues.mainBlendBrightness;
    case 2:
        return gGraphicsCurrentScreenFadeValues.subBlendBrightness;
    default:
        return 0;
    }
}

typedef struct {
    s32 a;
    u8 alpha;
    s32 c;
} SolidQuadMaterial;

extern void MTX_Identity44_(void *m);
extern s32 Graphics_AdvancePolygonId(void);
extern s32 Graphics_GetProjectionMatrixStorage(void);
extern void Graphics_QueueSolidFourVertexPrimitive(SolidQuadMaterial *material, void *transformMatrixAddress, s16 *vertexCoordinateHalfwords, s32 vertexColorBgr555, s32 polygonId, s32 depthSortOffset, s32 projectionMatrixAddress, s32 viewMatrixAddress, s32 primitiveMode);

void Graphics_DrawFadeOverlay(s32 viewMatrixAddress)
{
    SolidQuadMaterial material;
    s32 modelMatrix[16];
    s16 vertices[12];
    s32 color;
    u32 alpha;
    s32 fadeMagnitude;

    if (gGraphicsCurrentScreenFadeValues.mainFadeOverlayEnabled != 1) {
        return;
    }
    fadeMagnitude = (gGraphicsCurrentScreenFadeValues.currentFadeValuesFx12[0] << 1) >> 12;
    if (fadeMagnitude < 0) {
        fadeMagnitude = -fadeMagnitude;
    }
    alpha = fadeMagnitude + 1;
    material.a = 0;
    material.alpha = alpha;
    if ((alpha & 0xff) > 0x1f) {
        material.alpha = 0x1f;
    }
    material.c = 0;
    MTX_Identity44_(modelMatrix);
    color = 0;
    vertices[0] = 0;
    vertices[1] = 0;
    vertices[2] = -0x4650;
    vertices[3] = 0;
    vertices[4] = 0xc0;
    vertices[5] = -0x4650;
    vertices[6] = 0x100;
    vertices[7] = 0xc0;
    vertices[8] = -0x4650;
    vertices[9] = 0x100;
    vertices[10] = 0;
    vertices[11] = -0x4650;
    if (gGraphicsCurrentScreenFadeValues.currentFadeValuesFx12[0] >= 0) {
        color = 0x7fff;
    }
    Graphics_QueueSolidFourVertexPrimitive(&material, modelMatrix, vertices, color, Graphics_AdvancePolygonId(), 0, Graphics_GetProjectionMatrixStorage(), viewMatrixAddress, 1);
}

s32 Graphics_ConfigureMainScreenFade(u32 mode, u8 targetPercent, u16 frameCount)
{
    ScreenFadeDescriptor descriptor;
    MI_CpuFill8(&descriptor, 0, 0x10);
    descriptor.screenMask = 1;
    descriptor.mode = mode;
    descriptor.targetPercent = targetPercent;
    descriptor.frameCount = frameCount;
    descriptor.showMainOverlay = 1;
    return Graphics_ConfigureScreenFadeFromDescriptor(&descriptor);
}

void Graphics_DisableMainScreenFadeOverlay(void)
{
    gGraphicsCurrentScreenFadeValues.mainFadeOverlayEnabled = 0;
}

void Graphics_ConfigureScreenBrightnessFade(u32 mask, s32 unused, s32 targetFadeValueFx12, s32 frameCount)
{
    if (mask & 1) {
        if (gGraphicsCurrentScreenFadeValues.suppressNextMainFade) {
            gGraphicsCurrentScreenFadeValues.suppressNextMainFade = 0;
        } else {
            gGraphicsCurrentScreenFadeValues.targetFadeValuesFx12[0] = targetFadeValueFx12;
            gGraphicsCurrentScreenFadeValues.fadeStepsFx12[0] = Graphics_CalculateFadeStep(1, frameCount);
            gGraphicsCurrentScreenFadeValues.mainFadeOverlayEnabled = 0;
        }
    }
    if (mask & 2) {
        if (gGraphicsCurrentScreenFadeValues.suppressNextSubFade) {
            gGraphicsCurrentScreenFadeValues.suppressNextSubFade = 0;
            return;
        }
        gGraphicsCurrentScreenFadeValues.targetFadeValuesFx12[1] = targetFadeValueFx12;
        gGraphicsCurrentScreenFadeValues.fadeStepsFx12[1] = Graphics_CalculateFadeStep(2, frameCount);
    }
}

void Graphics_RequestBlackModeFadeIn(u32 screenMask, s32 frameCount)
{
    Graphics_ConfigureScreenBrightnessFade(screenMask, -0x10000, 0, frameCount);
}

void Graphics_FadeToBlack(u32 screenMask, s32 frameCount)
{
    Graphics_ConfigureScreenBrightnessFade(screenMask, 0, -0x10000, frameCount);
}

void Graphics_RequestWhiteModeFadeIn(u32 screenMask, s32 frameCount)
{
    Graphics_ConfigureScreenBrightnessFade(screenMask, 0x10000, 0, frameCount);
}

void Graphics_FadeToWhite(u32 screenMask, s32 frameCount)
{
    Graphics_ConfigureScreenBrightnessFade(screenMask, 0, 0x10000, frameCount);
}

void Graphics_SetNextScreenFadeSuppressed(u32 mask, u32 suppress)
{
    if (mask & 1) {
        gGraphicsCurrentScreenFadeValues.suppressNextMainFade = suppress;
    }
    if (mask & 2) {
        gGraphicsCurrentScreenFadeValues.suppressNextSubFade = suppress;
    }
}

typedef struct {
    u8 precedingStateBytes[0x44];
    s32 overlayMode;
    u32 overlayDepthOffset;
} GraphicsFullscreenOverlayStateView;

/* MenuGraphics_AcquireCharacterStagingBuffer and MenuGraphics_ReleaseCharacterStagingBuffer
 * use offset 0 of the same object, so it is not owned here. */
extern GraphicsFullscreenOverlayStateView gMenuGraphicsCharacterStagingBufferReserved;

void Graphics_ConfigureFullscreenOverlay(s32 overlayMode, s32 depthOffset)
{
    gMenuGraphicsCharacterStagingBufferReserved.overlayMode = overlayMode;
    gMenuGraphicsCharacterStagingBufferReserved.overlayDepthOffset = depthOffset;
}

typedef struct {
    u32 f0;
    u32 depthOffset;
    u32 f8;
    u32 drawWidthFx12;
    u32 drawHeightFx12;
    u16 vertexColors[4];
    u8 polygonAlpha;
    u8 pad[3];
    u32 textureFormat;
    u8 rest[0x54 - 0x24];
} GraphicsFullscreenOverlayQuadView;

extern void Graphics_DrawQuadWithVertexColors(GraphicsFullscreenOverlayQuadView *quad);

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void Graphics_DrawFullscreenOverlay(void)
{
    GraphicsFullscreenOverlayQuadView quad;
    s32 vertexIndex;
    u32 whiteColorRgb15;
    u16 copiedWhiteColor;
    u32 blackColorRgb15;
    u32 redColorRgb15;
    u32 depthOffset;

    if (gMenuGraphicsCharacterStagingBufferReserved.overlayMode == 0) {
        return;
    }
    MI_CpuFill8(&quad, 0, 0x54);
    whiteColorRgb15 = 0x7fff;
    quad.vertexColors[3] = whiteColorRgb15;
    copiedWhiteColor = ((volatile GraphicsFullscreenOverlayQuadView *)&quad)->vertexColors[3];
    depthOffset = *(volatile u32 *)&gMenuGraphicsCharacterStagingBufferReserved.overlayDepthOffset;
    vertexIndex = 0;
    quad.vertexColors[2] = copiedWhiteColor;
    quad.vertexColors[1] = copiedWhiteColor;
    quad.vertexColors[0] = copiedWhiteColor;
    quad.textureFormat = 0;
    quad.depthOffset = depthOffset;
    quad.drawWidthFx12 = 0x100000;
    quad.drawHeightFx12 = 0xc0000;
    switch (gMenuGraphicsCharacterStagingBufferReserved.overlayMode) {
    default:
        redColorRgb15 = 0x1f;
        goto c4;
    b4:
        quad.vertexColors[vertexIndex] = redColorRgb15;
        vertexIndex++;
    c4:
        if (vertexIndex < 4) goto b4;
        quad.polygonAlpha = 10;
        break;
    case 1:
        goto c1;
    b1:
        quad.vertexColors[vertexIndex] = whiteColorRgb15;
        vertexIndex++;
    c1:
        if (vertexIndex < 4) goto b1;
        quad.polygonAlpha = 0x1f;
        break;
    case 2:
        blackColorRgb15 = vertexIndex;
        goto c2;
    b2:
        quad.vertexColors[vertexIndex] = blackColorRgb15;
        vertexIndex++;
    c2:
        if (vertexIndex < 4) goto b2;
        quad.polygonAlpha = 0x1f;
        break;
    case 3:
        blackColorRgb15 = vertexIndex;
        goto c3;
    b3:
        quad.vertexColors[vertexIndex] = blackColorRgb15;
        vertexIndex++;
    c3:
        if (vertexIndex < 4) goto b3;
        quad.polygonAlpha = 0x10;
        break;
    }
    quad.textureFormat = 0;
    Graphics_DrawQuadWithVertexColors(&quad);
}
#pragma opt_strength_reduction reset
#pragma opt_loop_invariants reset



#pragma opt_strength_reduction off
void Bg_EnableAllSubScroll(void)
{
    s32 i = 0;
    goto cond;
body:
    gSubBgScrollEnabled.enabled[i] = 1;
    i++;
cond:
    if (i < 4) goto body;
}

#pragma opt_strength_reduction off
void Bg_ApplySubScrollRegisters(void)
{
    s32 i;

    Graphics_FlushPendingScreenBrightness();
    i = 0;
    goto cond;
body:
    if (gSubBgScrollEnabled.enabled[i] != 0) {
        switch (i) {
        case 0:
            *(vu32 *)0x04001010 = (gSubBgScrollX[i] & 0x1ff) | ((gSubBgScrollY[i] << 16) & (0x1ff << 16));
            break;
        case 1:
            *(vu32 *)0x04001014 = (gSubBgScrollX[i] & 0x1ff) | ((gSubBgScrollY[i] << 16) & (0x1ff << 16));
            break;
        case 2:
            *(vu32 *)0x04001018 = (gSubBgScrollX[i] & 0x1ff) | ((gSubBgScrollY[i] << 16) & (0x1ff << 16));
            break;
        case 3:
            *(vu32 *)0x0400101c = (gSubBgScrollX[i] & 0x1ff) | ((gSubBgScrollY[i] << 16) & (0x1ff << 16));
            break;
        }
    }
    i++;
cond:
    if (i < 4) goto body;
}


#pragma opt_strength_reduction reset

void Bg_SetSubScrollEnabled(s32 bgIndex, u8 subScrollEnabled)
{
    gSubBgScrollEnabled.enabled[bgIndex] = subScrollEnabled;
}


void Bg_SetSubScroll(s32 bgIndex, s32 scrollX, s32 scrollY)
{
    gSubBgScrollX[bgIndex] = scrollX;
    gSubBgScrollY[bgIndex] = scrollY;
}
