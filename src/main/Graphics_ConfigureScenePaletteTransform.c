#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct G {
    u8 pad0[0x18];
    u32 elapsedTransformSteps;
    u8 pad1[0x2b6 - 0x1c];
    u8 actorPaletteCount;
    u8 paletteBuffersInitialized;
    u8 transformPercent;
    u8 pad2[0x2bc - 0x2b9];
    s32 f2bc;
} G;

typedef struct ScenePaletteTransformEntry {
    u32 paletteByteCount;
    u16 *baseColors;
    s32 *redStepsFx12;
    s32 *greenStepsFx12;
    s32 *blueStepsFx12;
    u16 *outputColors;
    u32 paletteAddressOffset;
    u32 componentStepsInitialized : 1;
} ScenePaletteTransformEntry;

typedef struct BackdropPaletteTransformView {
    u16 *baseColors;
    s32 *redStepsFx12;
    s32 *greenStepsFx12;
    s32 *blueStepsFx12;
    u16 *outputColors;
    u8 colorCount;
} BackdropPaletteTransformView;

typedef struct UnitActorListLinkView {
    struct UnitActorListLinkView *next;
} UnitActorListLinkView;

typedef struct ScenePaletteTransformParameters {
    u32 mode;
    u8 transformPercent;
    u8 p5;
    u16 stepCountMinusOne;
} ScenePaletteTransformParameters;

extern G gGraphicsCurrentScreenFadeValues;
extern ScenePaletteTransformEntry gGraphicsFirstActorPaletteTransformBufferState[];
extern ScenePaletteTransformEntry gGraphicsMapPaletteTransformState[];
extern BackdropPaletteTransformView gGraphicsBackdropPaletteTransformBuffers;
extern u8 gGraphicsPaletteTransformElapsedSteps[];
extern struct { u8 pad[0xb4]; u16 transformStepCount; } gGraphicsActorFifteenPaletteTransformRecordTail;

extern u8 *Battle_GetContext(void);
extern void Mem_FreeAny(void *p);
extern void *Mem_AllocByCategory(u32 n, u32 z);
extern u32 PaletteHeap_GetMappedAddress(u32 id);
extern s32 Color_CalculateLumaFx32(s32 a, s32 b, s32 c);
extern u16 Color_ConvertLumaChromaToBgr555(s32 y, s32 u, s32 v, u8 *ro, u8 *go, u8 *bo);
extern s32 Scene3D_HasWeatherResource(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *s, void *d, u32 n);
extern u32 UnitActor_GetPaletteData(void *p, void *node, void *o);
extern u32 UnitActor_GetPaletteAddress(void *node);
extern void UnitActor_SetPaletteUpdatesEnabled(void *node, u32 z);
extern void TransferQueue_PushPriority(u32 a, void *b, u32 c, u32 d);
extern void Map_GetPaletteAddressAndSize(void *a, void *b);
extern void Scene3D_GetWeatherResourceName(void *a, void *b);
extern u8 *UiTexture_FindByName(void *a);
extern u32 UiTexture_GetPaletteAddress(void *a, u32 b);
extern u16 *Scene3D_GetBackdropGradientColors(void *a);


#define FREE5(t) { \
    if ((t)->baseColors != 0) Mem_FreeAny((t)->baseColors); \
    if ((t)->outputColors != 0) Mem_FreeAny((t)->outputColors); \
    if ((t)->redStepsFx12 != 0) Mem_FreeAny((t)->redStepsFx12); \
    if ((t)->greenStepsFx12 != 0) Mem_FreeAny((t)->greenStepsFx12); \
    if ((t)->blueStepsFx12 != 0) Mem_FreeAny((t)->blueStepsFx12); \
}
#define ALLOC4(t) { \
    (t)->outputColors = Mem_AllocByCategory((t)->paletteByteCount, 0); \
    (t)->redStepsFx12 = Mem_AllocByCategory(((t)->paletteByteCount >> 1) << 2, 0); \
    (t)->greenStepsFx12 = Mem_AllocByCategory(((t)->paletteByteCount >> 1) << 2, 0); \
    (t)->blueStepsFx12 = Mem_AllocByCategory(((t)->paletteByteCount >> 1) << 2, 0); \
}

/* Locals are deliberately shared across unrelated roles (one counter j0 for every
 * outer loop, one T pointer t, reused channel/clamp temps): under opt_lifetimes off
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
    UnitActorListLinkView *actorRebaseNode;
    u32 clampedBackdropRed;
    s32 basePaletteColor;
    BackdropPaletteTransformView *backdropTransform;
    u8 *battleContext;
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
    UnitActorListLinkView *actorSetupNode;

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
            if (((BackdropPaletteTransformView *)t)->baseColors != 0) Mem_FreeAny(((BackdropPaletteTransformView *)t)->baseColors);
            if (((BackdropPaletteTransformView *)t)->redStepsFx12 != 0) Mem_FreeAny(((BackdropPaletteTransformView *)t)->redStepsFx12);
            if (((BackdropPaletteTransformView *)t)->greenStepsFx12 != 0) Mem_FreeAny(((BackdropPaletteTransformView *)t)->greenStepsFx12);
            if (((BackdropPaletteTransformView *)t)->blueStepsFx12 != 0) Mem_FreeAny(((BackdropPaletteTransformView *)t)->blueStepsFx12);
            MI_CpuFill8(gGraphicsPaletteTransformElapsedSteps, 0, 0x2a8);
            gGraphicsCurrentScreenFadeValues.f2bc = -1;
        }
        battleContext = Battle_GetContext();
        actorSetupNode = *(UnitActorListLinkView **)(battleContext + 0xc358);
        gGraphicsCurrentScreenFadeValues.actorPaletteCount = 0;
        goto wc;
    wb:
        gGraphicsCurrentScreenFadeValues.actorPaletteCount++;
        actorSetupNode = actorSetupNode->next;
    wc:
        if (actorSetupNode != 0) goto wb;
        actorSetupNode = *(UnitActorListLinkView **)(battleContext + 0xc358);
        j0 = 0;
        goto cd3;
    bd3:
        t = &gGraphicsFirstActorPaletteTransformBufferState[j0];
        t->paletteByteCount = UnitActor_GetPaletteData(battleContext + 0x1b8 + 0x9c00, actorSetupNode, &actorPaletteDataAddress);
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
        actorRebaseNode = *(UnitActorListLinkView **)(Battle_GetContext() + 0xc358);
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
