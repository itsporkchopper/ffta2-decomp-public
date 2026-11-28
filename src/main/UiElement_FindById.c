#include "types.h"

typedef struct UiElementIdLookupPrefixView {
    u16 *descriptor;
} UiElementIdLookupPrefixView;

typedef struct UiElementIdLookupStorageView {
    u32 f0;
    UiElementIdLookupPrefixView **elements;
    u32 elementCount;
} UiElementIdLookupStorageView;

UiElementIdLookupPrefixView *UiElement_FindById(UiElementIdLookupStorageView *elementStorage, u32 elementId)
{
    u32 elementIndex = 0;
    goto cond;
body:
    {
        UiElementIdLookupPrefixView *element = elementStorage->elements[elementIndex];
        if (*element->descriptor == elementId) {
            return element;
        }
    }
    elementIndex++;
cond:
    if (elementIndex < ((volatile UiElementIdLookupStorageView *)elementStorage)->elementCount) goto body;
    return 0;
}
