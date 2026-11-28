#include "types.h"
typedef struct { u32 id : 8; u32 p1 : 11; u32 kind : 3; u32 b22 : 1; u32 p2 : 4; u32 dimmed : 1; } Fl;
typedef struct { u32 pad[2]; Fl fl; } UiDimmingElementControlPrefixView;
typedef struct { u8 pad[4]; u8 elementIndex; } UiDimmingDescriptorIndexPrefixView;
typedef struct { u32 pad; UiDimmingElementControlPrefixView **elements; } UiDimmingElementStoragePrefixView;
typedef struct { UiDimmingDescriptorIndexPrefixView *descriptor; UiDimmingElementStoragePrefixView *elementStorage; Fl fl; u8 pad[0x12]; u16 associatedRecordSpan; } UiDimmingElementSpanPrefixView;
void UiElement_SetDimmedWithChildren(UiDimmingElementSpanPrefixView *element, u32 dimmed)
{
    UiDimmingElementStoragePrefixView *elementStorage;
    s32 associatedElementIndex;
    s32 firstAssociatedElementIndex;
    element->fl.dimmed = dimmed;
    elementStorage = element->elementStorage;
    firstAssociatedElementIndex = element->descriptor->elementIndex + 1;
    associatedElementIndex = firstAssociatedElementIndex;
    goto c;
b:
    elementStorage->elements[associatedElementIndex]->fl.dimmed = dimmed;
    associatedElementIndex++;
c:
    if (associatedElementIndex < firstAssociatedElementIndex + element->associatedRecordSpan) goto b;
}
