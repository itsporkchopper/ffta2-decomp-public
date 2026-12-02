#include "types.h"

// linker-alias: gMenuWidgetGridContentFlowInitialStatePrefix gMenuWidgetGridContentChoiceTypeCodesStorage 0x8 .rodata
// linker-alias: gMenuWidgetGridContentFlowInitialStatePrefixUnreferencedStorage gMenuWidgetGridContentChoiceTypeCodesStorage 0x12 .rodata

typedef struct {
    u8 choiceValue;
    u8 contentFlowKind;
    u8 listPreset;
    u8 selectedContentCode;
    u8 selectionResultCode;
    u8 reserved;
    u16 selectedEntryId;
    u8 firstCompositeListView;
    u8 secondCompositeListView;
} MenuWidgetGridContentFlowInitialState;

typedef struct {
    u8 choiceTypeCodes[7];
    u8 choiceTypeReserved;
    MenuWidgetGridContentFlowInitialState initialState;
    u8 initialStateUnreferencedStorage[2];
} MenuWidgetGridContentFlowSetupPresets;

const MenuWidgetGridContentFlowSetupPresets gMenuWidgetGridContentChoiceTypeCodesStorage = {
    { 0, 1, 2, 3, 4, 5, 6 }, 0,
    { 0, 6, 7, 11, 0, 0, 0, 1, 2 },
    { 0, 0 },
};
