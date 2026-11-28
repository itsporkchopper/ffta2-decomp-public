#include "types.h"
extern u32 UiImage_SetWidthPercent(u32, u32);
typedef struct { u8 pad[4]; u8 elementIndex; } UiAssociatedImageWidthDescriptorIndexPrefixView;
typedef struct { u8 pad[4]; u32 *elementAddresses; } UiAssociatedImageWidthStoragePrefixView;
typedef struct { UiAssociatedImageWidthDescriptorIndexPrefixView *descriptor; UiAssociatedImageWidthStoragePrefixView *elementStorage; } UiAssociatedImageWidthElementPrefixView;
u32 UiElement_SetAssociatedImageWidthPercent(UiAssociatedImageWidthElementPrefixView *element, u32 widthPercent)
{
    u32 *followingElementAddresses = element->elementStorage->elementAddresses + (element->descriptor->elementIndex + 1);
    return UiImage_SetWidthPercent(followingElementAddresses[3], widthPercent);
}
