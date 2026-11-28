#include "types.h"
typedef struct { u32 id : 8; u32 p1 : 11; u32 kind : 3; u32 visible : 1; u32 p2 : 4; u32 b27 : 1; } Fl;
typedef struct { u32 pad[2]; Fl fl; } UiElementVisibilityControlPrefixView;
typedef struct { u8 pad[4]; u8 elementIndex; } UiElementVisibilityDescriptorIndexPrefixView;
typedef struct { u32 pad; UiElementVisibilityControlPrefixView **elements; } UiElementVisibilityStoragePrefixView;
typedef struct { UiElementVisibilityDescriptorIndexPrefixView *descriptor; UiElementVisibilityStoragePrefixView *elementStorage; Fl fl; u8 pad[0x12]; u16 associatedRecordSpan; } UiElementVisibilitySpanPrefixView;
void UiElement_SetVisibleWithChildren(UiElementVisibilitySpanPrefixView *element, u32 visible)
{
    UiElementVisibilityStoragePrefixView *elementStorage;
    s32 associatedElementIndex;
    s32 firstAssociatedElementIndex;
    element->fl.visible = visible;
    elementStorage = element->elementStorage;
    firstAssociatedElementIndex = element->descriptor->elementIndex + 1;
    associatedElementIndex = firstAssociatedElementIndex;
    goto c;
b:
    elementStorage->elements[associatedElementIndex]->fl.visible = visible;
    associatedElementIndex++;
c:
    if (associatedElementIndex < firstAssociatedElementIndex + element->associatedRecordSpan) goto b;
}
