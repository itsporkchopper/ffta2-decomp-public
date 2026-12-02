#ifndef GRAPHICS_FADE_STATE_H
#define GRAPHICS_FADE_STATE_H

#include "types.h"

typedef struct {
    u32 paletteByteCount;
    u16 *baseColors;
    s32 *redStepsFx12;
    s32 *greenStepsFx12;
    s32 *blueStepsFx12;
    u16 *outputColors;
    u32 paletteAddressOffset;
    u32 componentStepsInitialized : 1;
} ScenePaletteTransformEntry;

typedef struct {
    u16 *baseColors;
    s32 *redStepsFx12;
    s32 *greenStepsFx12;
    s32 *blueStepsFx12;
    u16 *outputColors;
    u8 colorCount;
    u8 reserved[3];
} BackdropPaletteTransformView;

typedef struct {
    s32 currentFadeValuesFx12[2];
    s32 targetFadeValuesFx12[2];
    s32 fadeStepsFx12[2];
    u32 elapsedTransformSteps;
    ScenePaletteTransformEntry actorTransforms[18];
    ScenePaletteTransformEntry mapAndWeatherTransforms[2];
    BackdropPaletteTransformView backdropTransform;
    u16 transformStepCount;
    u8 actorPaletteCount;
    u8 paletteBuffersInitialized;
    u8 transformPercent;
    u8 transformPercentResetGap[3];
    s32 untrackedPaletteAllocationKey;
    s32 mainBrightnessUpdatePending;
    s8 mainBlendBrightness;
    u8 mainBlendBrightnessResetGap[3];
    s32 subBrightnessUpdatePending;
    s8 subBlendBrightness;
    u8 subBlendBrightnessResetGap[3];
    u32 mainFadeOverlayEnabled : 1;
    u32 suppressNextMainFade : 1;
    u32 suppressNextSubFade : 1;
    u32 fadeControlFlagsResetTailWord;
} GraphicsFadeState;

extern GraphicsFadeState gGraphicsCurrentScreenFadeValues;

#endif
