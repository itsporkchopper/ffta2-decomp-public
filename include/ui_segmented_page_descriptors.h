#ifndef UI_SEGMENTED_PAGE_DESCRIPTORS_H
#define UI_SEGMENTED_PAGE_DESCRIPTORS_H

#include "types.h"
#include "ui_transition_preset.h"

typedef struct {
    u8 textVariantGroup;
    u8 firstSegmentValueSource;
    u16 firstSegmentPrefixMessageId;
    u8 secondSegmentValueSource;
    u8 reserved05;
    u16 secondSegmentPrefixMessageId;
    u8 formatKindSource;
    u8 reserved09;
    u16 finalSegmentPrefixMessageId;
    u16 finalSegmentMessageIdBase;
} UiWindowSegmentedPageDescriptorView;

typedef struct {
    u8 pageCount;
    u8 reserved01;
    UiWindowSegmentedPageDescriptorView pageDescriptors[2];
} UiWindowSegmentedPageVariantRowView;

extern const UiWindowSegmentedPageVariantRowView gUiWindowSegmentedPageVariantZeroRecordPrefix[4];

typedef struct {
    UiWindowSegmentedPageVariantRowView pageVariants[4];
    u8 unreferencedStorage[34];
    u16 variantElementIds[6];
    UiTransitionPreset textTransition;
    u16 transitionTail;
} UiSegmentedTextPresets;
typedef char UiSegmentedPageVariantRowSizeCheck[(sizeof(UiWindowSegmentedPageVariantRowView) == 30) ? 1 : -1];
typedef char UiSegmentedTextPresetsSizeCheck[(sizeof(UiSegmentedTextPresets) == 184) ? 1 : -1];

extern const UiSegmentedTextPresets gUiWindowSegmentedPageVariantOneRecordPrefix;

#endif
