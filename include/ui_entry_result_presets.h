#ifndef FFTA2_UI_ENTRY_RESULT_PRESETS_H
#define FFTA2_UI_ENTRY_RESULT_PRESETS_H

#include "ui_transition_preset.h"

typedef struct {
    u16 pulsingImageElementIds[3];
    UiTransitionPreset unitGrowthResultTransitions;
    UiTransitionPreset itemRewardIndicatorTransitions;
    u16 itemRewardRowElementIds[3];
    UiTransitionPreset itemRewardRowTransitions;
    u16 itemRewardSelectionThresholds[4];
    u16 itemRewardCounterVariableIds[3];
    u16 initialTextExcludedEntryIds[1];
} UiPulsingImageAndRewardPresets;
typedef char UiPulsingImageAndRewardPresetsSizeCheck[(sizeof(UiPulsingImageAndRewardPresets) == 0x4c) ? 1 : -1];

extern const UiPulsingImageAndRewardPresets gUiObjPulsingImageElementIds;

#endif
