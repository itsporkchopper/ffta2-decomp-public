#include "types.h"
#include "efx_node.h"

typedef struct {
    u32 splitDisplaySelection;
    u32 splitEnabled;
    EfxHBlankElementResource *waveResource;
    s32 phaseStep;
    s32 scanlineFrequency;
    s32 amplitude;
    u32 splitUpperRows;
    s32 phase;
    u32 irqEnableCount;
} GraphicsHBlankState;

extern GraphicsHBlankState gGraphicsHBlankEffectState;
extern s32 gEfxHBlankIdentityMatrixStorage[4];

void EfxElement_UpdateHBlankParameters(EfxHBlankElement *element);
void Graphics_SetHBlankEffectsEnabled(u32 enabled);

extern s32 DualScreen3D_IsEnabled(void);
void Graphics_ConfigureDualScreenHBlankLayerSplit(u32 splitEnabled, u32 splitDisplaySelection, u32 splitUpperRows)
{
    if (DualScreen3D_IsEnabled() == 0 || splitEnabled == 0) {
        gGraphicsHBlankEffectState.splitEnabled = 0;
        return;
    }
    gGraphicsHBlankEffectState.splitEnabled = 1;
    gGraphicsHBlankEffectState.splitDisplaySelection = splitDisplaySelection;
    gGraphicsHBlankEffectState.splitUpperRows = splitUpperRows;
}

#pragma push
extern const s16 gFxSinCosTable[];
extern u8 gOsIrqHandlerTable[];
extern s32 DualScreen3D_GetSwapParity(void);
extern void G3X_SetHOffset(u32 hOffset);
extern u32 Graphics_GetBg3AffineXOffset(void);
#define FXC(x) ((s32)((x) > 0.0f ? (0.5f + 4096.0f * (x)) : (4096.0f * (x) - 0.5f)))
#define SETD(v) *(vu32 *)0x4000000 = (*(vu32 *)0x4000000 & ~0x1f00) | (v)
#pragma opt_propagation off
#pragma opt_common_subs off
void Graphics_HandleHBlankEffects(void)
{
    u32 scanline;
    EfxHBlankElementResource *waveResource;
    scanline = *(vu16 *)0x4000006;
    gGraphicsHBlankEffectState.phase = gGraphicsHBlankEffectState.phase + gGraphicsHBlankEffectState.phaseStep;
    waveResource = gGraphicsHBlankEffectState.waveResource;
    if (waveResource != 0 && (s32)scanline < 0xc0) {
        s32 scaledScanlineFx12 = FXC(100.0f * (float)(s32)scanline);
        s32 scanlinePhaseOffsetFx12 = (s32)(((s64)gGraphicsHBlankEffectState.scanlineFrequency * scaledScanlineFx12 + 0x800) >> 12);
        s32 sineAngleIndex = (u16)((scanlinePhaseOffsetFx12 >> 12) + (gGraphicsHBlankEffectState.phase >> 12));
        s32 sineFx12 = gFxSinCosTable[(sineAngleIndex >> 4) * 2];
        s32 horizontalOffset = (s32)((float)(gGraphicsHBlankEffectState.amplitude >> 12) * ((float)sineFx12 / 4096.0f));
        if (waveResource->offset3D != 0) G3X_SetHOffset(horizontalOffset);
        if (gGraphicsHBlankEffectState.waveResource->offsetBg1 != 0) *(vu32 *)0x4000014 = horizontalOffset & 0x1ff;
        if (gGraphicsHBlankEffectState.waveResource->offsetBg2 != 0) *(vu32 *)0x4000018 = horizontalOffset & 0x1ff;
        if (gGraphicsHBlankEffectState.waveResource->offsetBg3 != 0) *(vu32 *)0x4000038 = (Graphics_GetBg3AffineXOffset() << 8) + (horizontalOffset << 8);
    }
    if (gGraphicsHBlankEffectState.splitEnabled != 0 && (s32)scanline < 0xc0) {
        if (gGraphicsHBlankEffectState.splitDisplaySelection != 0 && DualScreen3D_GetSwapParity() == 0) {
            if (gGraphicsHBlankEffectState.splitUpperRows != 0) {
                if ((s32)scanline <= 0x40) { SETD(0xf00); } else { SETD(0x1f00); }
            } else {
                if ((s32)scanline >= 0x80) { SETD(0xf00); } else { SETD(0x1f00); }
            }
        } else if (gGraphicsHBlankEffectState.splitDisplaySelection == 0 && DualScreen3D_GetSwapParity() != 0) {
            if (gGraphicsHBlankEffectState.splitUpperRows != 0) {
                if ((s32)scanline <= 0x40) { SETD(0xf00); } else { SETD(0x1f00); }
            } else {
                if ((s32)scanline >= 0x80) { SETD(0xf00); } else { SETD(0x1f00); }
            }
        } else {
            SETD(0x1f00);
        }
    } else {
        SETD(0x1f00);
    }
    ((u32 *)gOsIrqHandlerTable)[0xffe] |= 2;
}
#pragma pop

extern s32 EfxElement_InitializeCommonState(EfxElement *element, EfxNode *node, s32 emissionInputFx12);
extern void MTX_Identity22_(s32 *matrix);
s32 EfxElement_InitializeHBlankEffect(EfxHBlankElement *element, EfxNode *nodeContext, s32 emissionInputFx12)
{
    if (EfxElement_InitializeCommonState(&element->base, nodeContext, emissionInputFx12) == 0) return 0;
    EfxElement_UpdateHBlankParameters(element);
    gGraphicsHBlankEffectState.amplitude = 0;
    gGraphicsHBlankEffectState.scanlineFrequency = 0;
    gGraphicsHBlankEffectState.phaseStep = 0;
    Graphics_SetHBlankEffectsEnabled(1);
    gGraphicsHBlankEffectState.waveResource = (EfxHBlankElementResource *)element->base.elementResource;
    MTX_Identity22_(gEfxHBlankIdentityMatrixStorage);
    return 1;
}

extern s32 EfxElement_UpdateCommonState(EfxElement *element, EfxNode *node, s32 evaluationIncrementFx12);
s32 EfxElement_UpdateHBlankWave(EfxHBlankElement *element, EfxNode *nodeContext, s32 evaluationIncrementFx12)
{
    s32 integrationCount = EfxElement_UpdateCommonState(&element->base, nodeContext, evaluationIncrementFx12);
    if (integrationCount == 0) return integrationCount;
    EfxElement_UpdateHBlankParameters(element);
    return integrationCount;
}

extern u32 Curve_EvaluateChannel(EfxCurve *channel, u32 x);
void EfxElement_UpdateHBlankParameters(EfxHBlankElement *element)
{
    EfxHBlankElementResource *waveResource = (EfxHBlankElementResource *)element->base.elementResource;
    element->waveAmplitude = Curve_EvaluateChannel(&waveResource->waveAmplitude, element->base.evaluationIndex);
    element->scanlineFrequency = Curve_EvaluateChannel(&waveResource->scanlineFrequency, element->base.evaluationIndex);
    element->phaseStep = Curve_EvaluateChannel(&waveResource->phaseStep, element->base.evaluationIndex);
    gGraphicsHBlankEffectState.amplitude = element->waveAmplitude;
    gGraphicsHBlankEffectState.scanlineFrequency = element->scanlineFrequency;
    gGraphicsHBlankEffectState.phaseStep = element->phaseStep;
}

void EfxElement_ReleaseHBlankEffect(void)
{
    gGraphicsHBlankEffectState.amplitude = 0;
    gGraphicsHBlankEffectState.scanlineFrequency = 0;
    gGraphicsHBlankEffectState.phaseStep = 0;
    G3X_SetHOffset(0);
    Graphics_SetHBlankEffectsEnabled(0);
    gGraphicsHBlankEffectState.waveResource = 0;
}

extern void OS_SetIrqFunction(u32 mask, void (*val)(void));
extern void OS_EnableIrqMask(u32 a);
extern void GX_HBlankIntr(u32 a);
extern void OS_DisableIrqMask(u32 a);
void Graphics_SetHBlankEffectsEnabled(u32 enabled)
{
    vu16 *interruptMasterEnableRegister = (vu16 *)0x4000208;
    if (enabled) {
        if (gGraphicsHBlankEffectState.irqEnableCount == 0) {
            *interruptMasterEnableRegister;
            *interruptMasterEnableRegister = 0;
            OS_SetIrqFunction(2, Graphics_HandleHBlankEffects);
            OS_EnableIrqMask(2);
            GX_HBlankIntr(1);
            *interruptMasterEnableRegister;
            *interruptMasterEnableRegister = 1;
        }
        gGraphicsHBlankEffectState.irqEnableCount++;
    } else {
        if (--gGraphicsHBlankEffectState.irqEnableCount != 0) return;
        *interruptMasterEnableRegister;
        *interruptMasterEnableRegister = 0;
        OS_DisableIrqMask(2);
        GX_HBlankIntr(0);
        *interruptMasterEnableRegister;
        *interruptMasterEnableRegister = 1;
    }
}



GraphicsHBlankState gGraphicsHBlankEffectState = {0};
s32 gEfxHBlankIdentityMatrixStorage[4] = {0};
