#include "types.h"
typedef struct { u32 opacityWeight : 8; u32 p1 : 11; u32 kind : 3; u32 b22 : 1; u32 p2 : 4; u32 b27 : 1; } Fl;
typedef struct { u32 pad[2]; Fl fl; } UiOpacityElementControlPrefixView;
typedef struct { u8 pad[4]; u8 elementIndex; } UiOpacityDescriptorIndexPrefixView;
typedef struct { u32 pad; UiOpacityElementControlPrefixView **elements; } UiOpacityElementStoragePrefixView;
typedef struct { UiOpacityDescriptorIndexPrefixView *descriptor; UiOpacityElementStoragePrefixView *elementStorage; Fl fl; u8 pad[0x12]; u16 associatedRecordSpan; } UiOpacityElementSpanPrefixView;
void UiElement_SetOpacityWeightWithChildren(UiOpacityElementSpanPrefixView *element, u32 opacityWeight)
{
    u8 maskedOpacityWeight = opacityWeight & 0x1f;
    UiOpacityElementStoragePrefixView *elementStorage;
    s32 associatedElementIndex;
    s32 firstAssociatedElementIndex;
    element->fl.opacityWeight = maskedOpacityWeight;
    elementStorage = element->elementStorage;
    firstAssociatedElementIndex = element->descriptor->elementIndex + 1;
    associatedElementIndex = firstAssociatedElementIndex;
    goto c;
b:
    elementStorage->elements[associatedElementIndex]->fl.opacityWeight = maskedOpacityWeight;
    associatedElementIndex++;
c:
    if (associatedElementIndex < firstAssociatedElementIndex + element->associatedRecordSpan) goto b;
}
