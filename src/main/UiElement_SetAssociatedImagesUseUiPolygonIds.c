#include "types.h"
typedef struct { u32 id : 8; u32 p1 : 11; u32 kind : 3; u32 b22 : 1; u32 p2 : 4; u32 b27 : 1; } UiAssociatedImageKindBits;
typedef struct { u32 pad[2]; UiAssociatedImageKindBits fl; u8 pad2[0x15]; u8 f21; } UiAssociatedPolygonImagePrefixView;
typedef struct { u8 pad[4]; u8 elementIndex; } UiAssociatedImageDescriptorPrefixView;
typedef struct { u32 pad; UiAssociatedPolygonImagePrefixView **elements; } UiAssociatedImageStoragePrefixView;
typedef struct { UiAssociatedImageDescriptorPrefixView *descriptor; UiAssociatedImageStoragePrefixView *ownerStorage; UiAssociatedImageKindBits fl; u8 pad[0x12]; u16 associatedRecordSpan; } UiAssociatedImageSpanPrefixView;
void UiElement_SetAssociatedImagesUseUiPolygonIds(UiAssociatedImageSpanPrefixView *element, u32 useUiPolygonIds)
{
    UiAssociatedImageStoragePrefixView *ownerStorage = element->ownerStorage;
    s32 scanIndex;
    s32 firstFollowingIndex;
    firstFollowingIndex = element->descriptor->elementIndex + 1;
    scanIndex = firstFollowingIndex;
    goto c;
b:
    {
        UiAssociatedPolygonImagePrefixView *imageElement = ownerStorage->elements[scanIndex];
        if (imageElement->fl.kind == 2) {
            if (useUiPolygonIds != 0) {
                imageElement->f21 |= 0x10;
            } else {
                imageElement->f21 &= ~0x10;
            }
        }
    }
    scanIndex++;
c:
    if (scanIndex < firstFollowingIndex + element->associatedRecordSpan) goto b;
}
