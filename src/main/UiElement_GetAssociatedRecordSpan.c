#include "types.h"
typedef struct { u32 id : 8; u32 p1 : 11; u32 kind : 3; u32 b22 : 1; u32 p2 : 4; u32 b27 : 1; } UiElementKindAccessBits;
typedef struct { u16 elementId; u16 parentId; u8 elementIndex; } UiAssociatedDescriptorAccess;
typedef struct UiAssociatedElementAccess { UiAssociatedDescriptorAccess *descriptor; u32 pad; UiElementKindAccessBits fl; } UiAssociatedElementAccess;
typedef struct { u32 pad; UiAssociatedElementAccess **elements; } UiElementArrayAccess;
typedef struct { UiAssociatedDescriptorAccess *descriptor; UiElementArrayAccess *owner; UiElementKindAccessBits fl; u8 pad[0x11]; u8 associatedMatchCount; } UiAssociatedSpanAccess;
extern s32 UiElement_GetAssociatedRecordSpan(UiAssociatedElementAccess *);

s32 UiElement_GetAssociatedRecordSpan(UiAssociatedElementAccess *element)
{
    UiAssociatedSpanAccess *spanElement = (UiAssociatedSpanAccess *)element;
    UiAssociatedDescriptorAccess *descriptor;
    UiElementArrayAccess *storage;
    s32 cnt;
    s32 matchedRecords;
    s32 base;
    u32 id;
    s32 i;
    descriptor = spanElement->descriptor;
    cnt = spanElement->associatedMatchCount;
    id = descriptor->elementId;
    storage = spanElement->owner;
    base = descriptor->elementIndex + 1;
    i = base;
    matchedRecords = 0;
    goto c;
b:
    {
        UiAssociatedElementAccess *followingElement = storage->elements[i];
        if (id == followingElement->descriptor->parentId) {
            matchedRecords++;
            if (followingElement->fl.kind == 1) {
                i += UiElement_GetAssociatedRecordSpan(followingElement);
            }
        }
    }
    i++;
c:
    if (matchedRecords < cnt) goto b;
    return i - base;
}
