#include "ui_segmented_page_descriptors.h"

/* The lookup base falls within the third page variant row. */
// linker-alias: gUiWindowSegmentedTextVariantElementIdLookupBase gUiWindowSegmentedPageVariantOneRecordPrefix 0x58 .rodata
// linker-alias: gUiWindowSegmentedTextVariantElementIds gUiWindowSegmentedPageVariantOneRecordPrefix 0x9a .rodata
// linker-alias: gUiWindowSegmentedTextTransitionPreset gUiWindowSegmentedPageVariantOneRecordPrefix 0xa6 .rodata
// linker-alias: gUiWindowSegmentedTextTransitionPresetUnreferencedStorage gUiWindowSegmentedPageVariantOneRecordPrefix 0xb6 .rodata
const UiSegmentedTextPresets gUiWindowSegmentedPageVariantOneRecordPrefix = {
    {
        {1, 0, {
            {3, 0, 0x4311, 1, 0, 0x4312, 1, 0, 0x4313, 0x4314},
            {0, 4, 0xffff, 3, 0, 0xffff, 3, 0, 0xffff, 0xffff},
        }},
        {1, 0, {
            {3, 0, 0x4311, 1, 0, 0x4312, 0, 0, 0x4313, 0x4314},
            {0, 4, 0xffff, 3, 0, 0xffff, 3, 0, 0xffff, 0xffff},
        }},
        {1, 0, {
            {1, 2, 0xffff, 0, 0, 0x4319, 1, 0, 0x431a, 0x431b},
            {0, 4, 0xffff, 3, 0, 0xffff, 3, 0, 0xffff, 0xffff},
        }},
        {2, 0, {
            {3, 0, 0x4311, 1, 0, 0x4312, 0, 0, 0x4313, 0x4314},
            {1, 2, 0xffff, 0, 0, 0x4319, 1, 0, 0x431a, 0x431b},
        }},
    },
    {
        1, 7, 2, 8, 3, 9, 4, 10, 5, 11, 6, 12, 7, 13, 8, 14, 57, 15, 58, 15,
        1, 0, 2, 1, 3, 2, 4, 3, 5, 4, 6, 5, 7, 6,
    },
    {0x23, 0x26, 0x29, 0x2c, 0x2f, 0x32},
    {{{6, -128, 0, 0, 0}, {6, -128, 0, 0, 0}}},
    0,
};
