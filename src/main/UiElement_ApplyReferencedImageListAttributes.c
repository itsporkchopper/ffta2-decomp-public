#include "types.h"

typedef struct UiReferencedImageDescriptorIndexPrefixView { u8 pad[4]; u8 elementIndex; } UiReferencedImageDescriptorIndexPrefixView;
typedef struct UiReferencedImageElementStoragePrefixView { u8 pad[4]; u32 elementsAddress; } UiReferencedImageElementStoragePrefixView;
typedef struct UiReferencedImageAttributeSpanPrefixView {
    UiReferencedImageDescriptorIndexPrefixView *descriptor;
    UiReferencedImageElementStoragePrefixView *elementStorage;
    u8 pad[0x1e - 8];
    u16 associatedRecordSpan;
} UiReferencedImageAttributeSpanPrefixView;

extern u32 UiElement_ApplyImageListAttributes(u32 *elements, u32 elementCount, u32 attributeMode, u32 attributeValue);

u32 UiElement_ApplyReferencedImageListAttributes(UiReferencedImageAttributeSpanPrefixView *element, u32 attributeMode, u32 attributeValue)
{
    if (element == 0) return -1;
    return UiElement_ApplyImageListAttributes((u32 *)element->elementStorage->elementsAddress + (element->descriptor->elementIndex + 1), element->associatedRecordSpan, attributeMode, attributeValue);
}
