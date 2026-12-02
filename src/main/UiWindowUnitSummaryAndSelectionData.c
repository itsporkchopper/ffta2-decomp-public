#include "ui_transition_preset.h"

typedef struct {
    UiTransitionPreset unitSummaryTransitions;
    u8 messageIndexSelectionRestrictedIndices[3];
    u8 messageIndexSelectionReserved;
    u8 unitFaceTextPaletteCycle[8];
    u8 unitSummaryItemVisibilityMasks[4];
    u8 unitSummaryRowEventTemplatePropertyIds[6];
    u8 rowPropertiesUnreferencedStorage[2];
} UiWindowUnitSummaryAndSelectionData;

typedef char UiWindowUnitSummaryAndSelectionDataSizeCheck[
    sizeof(UiWindowUnitSummaryAndSelectionData) == 0x28 ? 1 : -1];

// linker-alias: gUiWindowMessageIndexSelectionRestrictedIndicesStorage gUiWindowUnitSummaryTransitionPreset 0x10 .rodata
// linker-alias: gUiWindowUnitFaceTextPaletteCycle gUiWindowUnitSummaryTransitionPreset 0x14 .rodata
// linker-alias: gUiWindowUnitSummaryItemVisibilityMasks gUiWindowUnitSummaryTransitionPreset 0x1c .rodata
// linker-alias: gUiWindowUnitSummaryRowEventTemplatePropertyIds gUiWindowUnitSummaryTransitionPreset 0x20 .rodata
// linker-alias: gUiWindowUnitSummaryRowEventTemplatePropertyIdsUnreferencedStorage gUiWindowUnitSummaryTransitionPreset 0x26 .rodata

const UiWindowUnitSummaryAndSelectionData gUiWindowUnitSummaryTransitionPreset = {
    {{ { 4, 0, 0, 1, 0 }, { 6, 0, 0, 1, 0 } }},
    { 54, 55, 56 },
    0,
    { 6, 7, 8, 9, 10, 11, 12, 13 },
    { 0x3f, 0x11, 0x0, 0x0 },
    { 3, 4, 5, 6, 7, 8 },
    { 0, 0 },
};
