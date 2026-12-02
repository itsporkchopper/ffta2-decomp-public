#include "types.h"

typedef struct {
    u8 type;
    u8 ignoresSaveFlag;
    u8 elapsedDaysLimit;
} MenuWidgetListingPriorityRule;

typedef struct {
    u32 mask;
    u8 state;
    u8 reserved[3];
} MenuWidgetStateFilterRecord;

typedef struct {
    u8 choiceType;
    u8 resolvedChoiceType;
    u8 contentSelector;
    u8 contentResultCode;
    u16 selectedValue;
    u8 hostListViews[6];
} MenuWidgetHostListInitialState;

typedef struct {
    u8 savedByteChoiceCodes[6];
    u8 savedByteChoicesReserved[2];
    u32 entryStateOrderFilterMasks[4];
    MenuWidgetListingPriorityRule entryListingPriorityRules[6];
    u8 listingPriorityRulesReserved[2];
    MenuWidgetStateFilterRecord stateFilterMappings[3];
    MenuWidgetStateFilterRecord entryStateFilterRecords[5];
    MenuWidgetHostListInitialState hostListInitialState;
} MenuWidgetEntryFilterAndHostData;

typedef char MenuWidgetListingPriorityRuleSizeCheck[sizeof(MenuWidgetListingPriorityRule) == 3 ? 1 : -1];
typedef char MenuWidgetStateFilterRecordSizeCheck[sizeof(MenuWidgetStateFilterRecord) == 8 ? 1 : -1];
typedef char MenuWidgetHostListInitialStateSizeCheck[sizeof(MenuWidgetHostListInitialState) == 0xc ? 1 : -1];
typedef char MenuWidgetEntryFilterAndHostDataSizeCheck[sizeof(MenuWidgetEntryFilterAndHostData) == 0x78 ? 1 : -1];

// linker-alias: gMenuWidgetEntryStateOrderFilterMasks gMenuWidgetSavedByteChoiceCodesStorage 0x8 .rodata
// linker-alias: gMenuWidgetEntryListingPriorityRuleStorage gMenuWidgetSavedByteChoiceCodesStorage 0x18 .rodata
// linker-alias: gMenuWidgetFirstStateFilterMask gMenuWidgetSavedByteChoiceCodesStorage 0x2c .rodata
// linker-alias: gMenuWidgetStateFilterMappingTail gMenuWidgetSavedByteChoiceCodesStorage 0x30 .rodata
// linker-alias: gMenuWidgetFirstEntryStateFilterMask gMenuWidgetSavedByteChoiceCodesStorage 0x44 .rodata
// linker-alias: gMenuWidgetEntryStateFilterRecordTailStorage gMenuWidgetSavedByteChoiceCodesStorage 0x48 .rodata
// linker-alias: gMenuWidgetHostListInitialStateTemplate gMenuWidgetSavedByteChoiceCodesStorage 0x6c .rodata

const MenuWidgetEntryFilterAndHostData gMenuWidgetSavedByteChoiceCodesStorage = {
    { 3, 7, 33, 60, 68, 118 },
    { 0, 0 },
    { 0x1, 0x2100, 0x4000, 0x20000 },
    {
        { 1, 0, 255 },
        { 2, 0, 20 },
        { 2, 0, 30 },
        { 2, 0, 40 },
        { 2, 1, 10 },
        { 2, 1, 20 },
    },
    { 0, 0 },
    {
        { 0x1, 1, { 0, 0, 0 } },
        { 0x2, 2, { 0, 0, 0 } },
        { 0x4, 3, { 0, 0, 0 } },
    },
    {
        { 0x1, 2, { 0, 0, 0 } },
        { 0x2, 1, { 0, 0, 0 } },
        { 0x200, 4, { 0, 0, 0 } },
        { 0x20000, 9, { 0, 0, 0 } },
        { 0x40000, 13, { 0, 0, 0 } },
    },
    { 6, 7, 11, 0, 0, { 2, 1, 1, 0, 2, 0 } },
};
