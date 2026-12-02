#include "resource_load_descriptor.h"
#include "ui_transition_preset.h"

typedef struct {
    u16 restrictedSceneResourceEntryId;
    u16 restrictionReserved;
    ResourceLoadDescriptor fiveChoiceLoads[2];
    ResourceLoadDescriptor savedCounterLoad;
    ResourceLoadDescriptor timedBattleStartSequenceLoad;
    UiTransitionPreset numberPairTransitions;
    UiTransitionPreset unitFaceTextTransitions[2];
    UiTransitionPreset percentAndValueTransitions;
    UiTransitionPreset fixedPointValueTransitions;
    u16 positioningWidthSampleMessageIds[6];
    UiTransitionPreset textPanelNonzeroSelectorTransitions;
    UiTransitionPreset textPanelZeroSelectorTransitions;
    u16 unitSummaryImageElementIds[5];
    u16 unitSummaryImagesReserved;
} UiWindowResourceAndTransitionPresets;

typedef char UiWindowResourceAndTransitionPresetsSizeCheck[
    sizeof(UiWindowResourceAndTransitionPresets) == 0xac ? 1 : -1];

// linker-alias: gUiWindowFiveChoiceResourceLoadDescriptors gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x4 .rodata
// linker-alias: gUiWindowSavedCounterLoadDescriptor gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x14 .rodata
// linker-alias: gUiWindowTimedBattleStartSequenceLoadDescriptor gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x1c .rodata
// linker-alias: gUiWindowNumberPairTransitionPreset gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x24 .rodata
// linker-alias: gUiWindowUnitFaceTextVariantZeroTransitionPreset gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x34 .rodata
// linker-alias: gUiWindowUnitFaceTextVariantOneTransitionPrefix gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x44 .rodata
// linker-alias: gUiWindowUnitFaceTextVariantOneTransitionTail gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x48 .rodata
// linker-alias: gUiWindowPercentAndValueTransitions gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x54 .rodata
// linker-alias: gUiWindowFixedPointValueTransitionPreset gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x64 .rodata
// linker-alias: gUiTextPanelPositioningWidthSampleMessageIds gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x74 .rodata
// linker-alias: gUiTextPanelNonzeroSelectorTransitionPreset gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x80 .rodata
// linker-alias: gUiTextPanelZeroSelectorTransitionPreset gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0x90 .rodata
// linker-alias: gUiWindowUnitSummaryImageElementIdsStorage gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage 0xa0 .rodata

const UiWindowResourceAndTransitionPresets gUiWindowMessageIndexSelectionRestrictedSceneResourceEntryIdsStorage = {
    24,
    0,
    { { 3, 5, { 0, 0 }, 17 }, { 3, 5, { 0, 0 }, 45 } },
    { 4, 5, { 0, 0 }, 12 },
    { 9, 255, { 0, 0 }, 4 },
    {{ { 8, -40, 0, 1, 0 }, { 8, -40, 0, 1, 0 } }},
    { {{ { 6, -128, 0, 0, 0 }, { 6, -128, 0, 0, 0 } }}, {{ { 6, 128, 0, 0, 0 }, { 6, 128, 0, 0, 0 } }} },
    {{ { 6, 0, 88, 0, 0 }, { 6, 0, 88, 0, 0 } }},
    {{ { 6, -51, 0, 0, 0 }, { 6, -51, 0, 0, 0 } }},
    { 0x4275, 0x4279, 0x4278, 0x4277, 0x4276, 0x427a },
    {{ { 6, -128, 0, 0, 0 }, { 6, -128, 0, 0, 0 } }},
    {{ { 6, 128, 0, 0, 0 }, { 6, 128, 0, 0, 0 } }},
    { 0, 1, 8, 15, 26 },
    0,
};
