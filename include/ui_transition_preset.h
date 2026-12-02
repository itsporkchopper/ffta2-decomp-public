#ifndef FFTA2_UI_TRANSITION_PRESET_H
#define FFTA2_UI_TRANSITION_PRESET_H

#include "types.h"

typedef struct {
    u16 durationFrames;
    s16 xOffset;
    s16 yOffset;
    u8 opacityScalingEnabled;
    u8 reserved07;
} UiTransitionPresetSlot;

typedef struct {
    UiTransitionPresetSlot slots[2];
} UiTransitionPreset;

typedef char UiTransitionPresetSlotSizeCheck[(sizeof(UiTransitionPresetSlot) == 8) ? 1 : -1];
typedef char UiTransitionPresetSizeCheck[(sizeof(UiTransitionPreset) == 16) ? 1 : -1];

#endif
