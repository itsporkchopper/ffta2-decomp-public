#include "resource_load_descriptor.h"
#include "ui_transition_preset.h"

typedef struct {
    u8 noVariant;
    u8 values[5];
    u8 reserved[2];
} MenuWidgetDisplayVariantValues;

typedef struct {
    u8 entryValueZeroPlaceholderElementIds[3];
    u8 entryValueZeroPlaceholderReserved;
    MenuWidgetDisplayVariantValues panelTextureRectIndices;
    MenuWidgetDisplayVariantValues panelPaletteIndices;
    u8 panelValueElementIds[3];
    u8 panelValueReserved;
    u8 contentPanelVisibilityRouteValues[2];
    u8 contentPanelVisibilityReserved[2];
    u8 compositeChoiceKindTwoResultCodes[4];
    u8 compositeChoiceKindThreeResultCodes[4];
    u8 compositeChoiceKindFourResultCodes[4];
    u8 compositeChoiceKindFiveResultCodes[4];
    u8 compositeChoiceKindSevenResultCodes[4];
    u8 packedChoiceKeyByType[5];
    u8 packedChoiceKeyReserved[3];
    u8 choiceAvailabilityTypeOrder[5];
    u8 choiceAvailabilityTypeReserved[3];
    u8 cellOverlayPhasePeriods[3];
    u8 cellOverlayPhaseReserved;
    u16 layout6HiddenElementIds[4];
    UiTransitionPreset textPanelHostTransitions;
    ResourceLoadDescriptor itemIconTextListLoad;
    UiTransitionPreset itemIconTextListTransitions;
} MenuWidgetPanelAndChoiceRecords;

typedef char MenuWidgetPanelAndChoiceRecordsSizeCheck[(sizeof(MenuWidgetPanelAndChoiceRecords) == 116) ? 1 : -1];

// linker-alias: gMenuWidgetEntryValueZeroPlaceholderElementIdsUnreferencedStorage gMenuWidgetEntryValueZeroPlaceholderElementIds 0x3 .rodata
// linker-alias: gMenuWidgetPanelDisplayVariantTextureRectIndexBase gMenuWidgetEntryValueZeroPlaceholderElementIds 0x4 .rodata
// linker-alias: gMenuWidgetPanelDisplayVariantTextureRectIndices gMenuWidgetEntryValueZeroPlaceholderElementIds 0x5 .rodata
// linker-alias: gMenuWidgetPanelDisplayVariantTextureRectIndicesUnreferencedStorage gMenuWidgetEntryValueZeroPlaceholderElementIds 0xa .rodata
// linker-alias: gMenuWidgetPanelDisplayVariantPaletteIndexBase gMenuWidgetEntryValueZeroPlaceholderElementIds 0xc .rodata
// linker-alias: gMenuWidgetPanelDisplayVariantPaletteIndices gMenuWidgetEntryValueZeroPlaceholderElementIds 0xd .rodata
// linker-alias: gMenuWidgetPanelDisplayVariantPaletteIndicesUnreferencedStorage gMenuWidgetEntryValueZeroPlaceholderElementIds 0x12 .rodata
// linker-alias: gMenuWidgetPanelValueElementIds gMenuWidgetEntryValueZeroPlaceholderElementIds 0x14 .rodata
// linker-alias: gMenuWidgetPanelValueElementIdsUnreferencedStorage gMenuWidgetEntryValueZeroPlaceholderElementIds 0x17 .rodata
// linker-alias: gMenuWidgetContentPanelVisibilityRouteValues gMenuWidgetEntryValueZeroPlaceholderElementIds 0x18 .rodata
// linker-alias: gMenuWidgetContentPanelVisibilityRouteValuesUnreferencedStorage gMenuWidgetEntryValueZeroPlaceholderElementIds 0x1a .rodata
// linker-alias: gMenuWidgetCompositeChoiceKindTwoResultCodes gMenuWidgetEntryValueZeroPlaceholderElementIds 0x1c .rodata
// linker-alias: gMenuWidgetCompositeChoiceKindThreeResultCodes gMenuWidgetEntryValueZeroPlaceholderElementIds 0x20 .rodata
// linker-alias: gMenuWidgetCompositeChoiceKindFourResultCodes gMenuWidgetEntryValueZeroPlaceholderElementIds 0x24 .rodata
// linker-alias: gMenuWidgetCompositeChoiceKindFiveResultCodes gMenuWidgetEntryValueZeroPlaceholderElementIds 0x28 .rodata
// linker-alias: gMenuWidgetCompositeChoiceKindSevenResultCodes gMenuWidgetEntryValueZeroPlaceholderElementIds 0x2c .rodata
// linker-alias: gMenuWidgetPackedChoiceKeyByTypePrefix gMenuWidgetEntryValueZeroPlaceholderElementIds 0x30 .rodata
// linker-alias: gMenuWidgetPackedChoiceKeyByTypePrefixUnreferencedStorage gMenuWidgetEntryValueZeroPlaceholderElementIds 0x35 .rodata
// linker-alias: gMenuWidgetChoiceAvailabilityTypeOrder gMenuWidgetEntryValueZeroPlaceholderElementIds 0x38 .rodata
// linker-alias: gMenuWidgetChoiceAvailabilityTypeOrderUnreferencedStorage gMenuWidgetEntryValueZeroPlaceholderElementIds 0x3d .rodata
// linker-alias: gMenuWidgetCellOverlayPhasePeriods gMenuWidgetEntryValueZeroPlaceholderElementIds 0x40 .rodata
// linker-alias: gMenuWidgetCellOverlayPhasePeriodsUnreferencedStorage gMenuWidgetEntryValueZeroPlaceholderElementIds 0x43 .rodata
// linker-alias: gMenuWidgetLayout6HiddenElementIds gMenuWidgetEntryValueZeroPlaceholderElementIds 0x44 .rodata
// linker-alias: gMenuWidgetTextPanelHostTransitionStorage gMenuWidgetEntryValueZeroPlaceholderElementIds 0x4c .rodata
// linker-alias: gMenuWidgetItemIconTextListResourceLoadDescriptor gMenuWidgetEntryValueZeroPlaceholderElementIds 0x5c .rodata
// linker-alias: gMenuWidgetItemIconTextListTransitions gMenuWidgetEntryValueZeroPlaceholderElementIds 0x64 .rodata

const MenuWidgetPanelAndChoiceRecords gMenuWidgetEntryValueZeroPlaceholderElementIds = {
    { 11, 12, 13 },
    0,
    { 255, { 3, 4, 5, 2, 6 }, { 0, 0 } },
    { 255, { 2, 3, 4, 1, 5 }, { 0, 0 } },
    { 57, 58, 59 },
    0,
    { 0, 1 },
    { 0, 0 },
    { 3, 5, 0, 0 },
    { 3, 0, 0, 0 },
    { 4, 5, 0, 0 },
    { 4, 0, 0, 0 },
    { 5, 0, 0, 0 },
    { 0, 1, 2, 3, 4 },
    { 0, 0, 0 },
    { 4, 1, 2, 3, 0 },
    { 0, 0, 0 },
    { 8, 16, 4 },
    0,
    { 0x0, 0x1, 0x2, 0x3 },
    {{ { 6, 0, 0, 0, 0 }, { 6, 0, 0, 0, 0 } }},
    { 11, 255, { 0, 0 }, 6 },
    {{ { 8, 0, 88, 0, 0 }, { 8, 0, 88, 0, 0 } }},
};
