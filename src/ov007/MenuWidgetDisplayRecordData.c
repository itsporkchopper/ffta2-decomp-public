#include "ui_transition_preset.h"

typedef struct {
    u16 iconElementId;
    u16 textElementId;
    u16 numberElementId;
    u16 paletteTargetElementId;
    u16 relatedVisibilityElementId;
} MenuWidgetEntryGroupDisplayRow;

typedef struct {
    u16 headerElementId;
    u16 headerMessageId;
    u16 rowMessageIdBase;
    u8 rowCount;
    u8 reserved;
    MenuWidgetEntryGroupDisplayRow rows[4];
} MenuWidgetEntryGroupDisplayLayout;

typedef struct {
    u16 elementIds[2];
    u8 visibilityRoutes[2];
} MenuWidgetContentListsVisibilityPreset;

typedef struct {
    u8 thresholdFailureResultCodes[6];
    u16 textChoiceMessageIds[10];
    UiTransitionPreset textChoiceTransitions;
    u16 optionalTextSuffixMessageIds[7];
    u8 listViewportHeightElementIds[3];
    u8 listViewportPositionElementIds[3];
    UiTransitionPreset listTransitions;
    u16 contentPanelVisibilityElementIds[2];
    UiTransitionPreset contentPanelTransitions;
    UiTransitionPreset textRowTransitions;
    MenuWidgetEntryGroupDisplayLayout entryGroupDisplayLayouts[3];
    u16 contentViewElementIds[4];
    u16 unitPreviewIndicatorElementIds[6];
    MenuWidgetContentListsVisibilityPreset contentListsVisibility;
} MenuWidgetDisplayRecords;

typedef char MenuWidgetEntryGroupDisplayRowSizeCheck[(sizeof(MenuWidgetEntryGroupDisplayRow) == 10) ? 1 : -1];
typedef char MenuWidgetEntryGroupDisplayLayoutSizeCheck[(sizeof(MenuWidgetEntryGroupDisplayLayout) == 48) ? 1 : -1];
typedef char MenuWidgetDisplayRecordsSizeCheck[(sizeof(MenuWidgetDisplayRecords) == 284) ? 1 : -1];

// linker-alias: gMenuWidgetTextChoiceMessageIdPrefixStorage gMenuWidgetThresholdFailureResultCodes 0x6 .rodata
// linker-alias: gMenuWidgetTextChoiceTransitionStorage gMenuWidgetThresholdFailureResultCodes 0x1a .rodata
// linker-alias: gMenuWidgetOptionalTextSuffixMessageIds gMenuWidgetThresholdFailureResultCodes 0x2a .rodata
// linker-alias: gMenuWidgetListViewportElementIds gMenuWidgetThresholdFailureResultCodes 0x38 .rodata
// linker-alias: gMenuWidgetListTransitionPrefixStorage gMenuWidgetThresholdFailureResultCodes 0x3e .rodata
// linker-alias: gMenuWidgetContentListsVisibilityElementIdLookupBase gMenuWidgetThresholdFailureResultCodes 0x4c .rodata
// linker-alias: gMenuWidgetContentPanelVisibilityElementIds gMenuWidgetThresholdFailureResultCodes 0x4e .rodata
// linker-alias: gMenuWidgetContentPanelTransitions gMenuWidgetThresholdFailureResultCodes 0x52 .rodata
// linker-alias: gMenuWidgetTextRowTransitionStorage gMenuWidgetThresholdFailureResultCodes 0x62 .rodata
// linker-alias: gMenuWidgetEntryGroup0DisplayHeader gMenuWidgetThresholdFailureResultCodes 0x72 .rodata
// linker-alias: gMenuWidgetEntryGroup0DisplayRowsStorage gMenuWidgetThresholdFailureResultCodes 0x7a .rodata
// linker-alias: gMenuWidgetEntryGroup0DisplayRowsStorageUnreferencedStorage gMenuWidgetThresholdFailureResultCodes 0x8e .rodata
// linker-alias: gMenuWidgetEntryGroup1DisplayPreset gMenuWidgetThresholdFailureResultCodes 0xa2 .rodata
// linker-alias: gMenuWidgetEntryGroup2DisplayHeaderAndRowsStorage gMenuWidgetThresholdFailureResultCodes 0xd2 .rodata
// linker-alias: gMenuWidgetEntryGroup2DisplayHeaderAndRowsStorageUnreferencedStorage gMenuWidgetThresholdFailureResultCodes 0xee .rodata
// linker-alias: gMenuWidgetContentViewElementIds gMenuWidgetThresholdFailureResultCodes 0x102 .rodata
// linker-alias: gMenuWidgetUnitPreviewIndicatorElementIds gMenuWidgetThresholdFailureResultCodes 0x10a .rodata
// linker-alias: gMenuWidgetContentListsVisibilityPreset gMenuWidgetThresholdFailureResultCodes 0x116 .rodata

const MenuWidgetDisplayRecords gMenuWidgetThresholdFailureResultCodes = {
    { 2, 3, 4, 5, 6, 7 },
    { 0x429f, 0x426e, 0x426f, 0x4270, 0x4271, 0x4272, 0x426c, 0x42a0, 0x426e, 0x426e },
    {{ { 8, 0, -32, 0, 0 }, { 8, 0, -32, 0, 0 } }},
    { 0xffff, 0x4275, 0x4279, 0x4278, 0x4277, 0x4276, 0x427a },
    { 7, 8, 9 },
    { 3, 4, 6 },
    {{ { 8, 0, 160, 0, 0 }, { 8, 0, 160, 0, 0 } }},
    { 0x0, 0x20 },
    {{ { 8, 0, -40, 0, 0 }, { 8, 0, -40, 0, 0 } }},
    {{ { 8, 0, 144, 0, 0 }, { 8, 0, 144, 0, 0 } }},
    {
        { 0x18, 0x427d, 0x2af8, 2, 0, {
            { 0x1b, 0x1a, 0x1c, 0xffff, 0xffff },
            { 0x21, 0x20, 0x22, 0xffff, 0xffff },
            { 0x0, 0x0, 0x0, 0x0, 0x0 },
            { 0x0, 0x0, 0x0, 0x0, 0x0 },
        } },
        { 0x25, 0x427e, 0x429b, 4, 0, {
            { 0x28, 0x27, 0x29, 0x80, 0x81 },
            { 0x2e, 0x2d, 0x2f, 0x83, 0x87 },
            { 0x71, 0x70, 0x72, 0x84, 0x8a },
            { 0x77, 0x76, 0x78, 0x85, 0x8d },
        } },
        { 0x32, 0x427f, 0x3e8, 2, 0, {
            { 0x35, 0x34, 0x36, 0xffff, 0xffff },
            { 0x3b, 0x3a, 0x3c, 0xffff, 0xffff },
            { 0x0, 0x0, 0x0, 0x0, 0x0 },
            { 0x0, 0x0, 0x0, 0x0, 0x0 },
        } },
    },
    { 0x14, 0x17, 0x41, 0x6d },
    { 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f },
    { { 0, 10 }, { 0, 1 } },
};
