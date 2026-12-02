#include "ui_entry_result_presets.h"

// linker-alias: gUiWindowUnitGrowthResultTransitionPreset gUiObjPulsingImageElementIds 6 .rodata
// linker-alias: gUiWindowItemRewardIndicatorTransitions gUiObjPulsingImageElementIds 22 .rodata
// linker-alias: gUiWindowItemRewardRowElementIds gUiObjPulsingImageElementIds 38 .rodata
// linker-alias: gUiWindowItemRewardRowTransitions gUiObjPulsingImageElementIds 0x2c .rodata
// linker-alias: gUiWindowItemRewardSelectionThresholds gUiObjPulsingImageElementIds 0x3c .rodata
// linker-alias: gUiWindowItemRewardCounterVariableIds gUiObjPulsingImageElementIds 0x44 .rodata
// linker-alias: gUiWindowEntryResultInitialTextExcludedEntryIds gUiObjPulsingImageElementIds 0x4a .rodata
const UiPulsingImageAndRewardPresets gUiObjPulsingImageElementIds = {
    {0x3d, 0x3f, 0x40},
    {{{4, 0, 0, 1, 0}, {4, 0, 0, 1, 0}}},
    {{{8, 0, 0, 1, 0}, {8, 0, 0, 1, 0}}},
    {8, 12, 16},
    {{{8, -200, 0, 0, 0}, {8, 200, 0, 0, 0}}},
    {200, 400, 680, 1030},
    {11, 12, 13},
    {1},
};

const UiTransitionPreset gUiWindowEntryUnitGrowthLayoutTransitions = {{
    {4, 0, 0, 1, 0},
    {4, 0, 0, 1, 0},
}};
