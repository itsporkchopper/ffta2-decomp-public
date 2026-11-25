#include "types.h"
typedef struct { u32 id : 8; u32 p1 : 11; u32 kind : 3; u32 b22 : 1; u32 p2 : 4; u32 b27 : 1; } UiElementKindAccessBits;
typedef struct { u32 pad[2]; UiElementKindAccessBits fl; } UiPolygonElementAccess;
typedef struct { u8 pad[4]; u8 elementIndex; } UiElementIndexDescriptorAccess;
typedef struct { u32 pad; UiPolygonElementAccess **elements; } UiElementArrayAccess;
typedef struct { UiElementIndexDescriptorAccess *descriptor; UiElementArrayAccess *owner; UiElementKindAccessBits fl; u8 pad[0x12]; u16 recordSpan; } UiPolygonSpanAccess;
extern void UiImage_UpdatePolygonId(UiPolygonElementAccess *);
void UiElement_UpdateImagePolygonIds(UiPolygonSpanAccess *element)
{
    UiElementArrayAccess *storage = element->owner;
    s32 i;
    s32 base;
    base = element->descriptor->elementIndex + 1;
    i = base;
    goto c;
b:
    {
        UiPolygonElementAccess *image = storage->elements[i];
        if (image->fl.kind == 2) {
            UiImage_UpdatePolygonId(image);
        }
    }
    i++;
c:
    if (i < base + element->recordSpan) goto b;
}
