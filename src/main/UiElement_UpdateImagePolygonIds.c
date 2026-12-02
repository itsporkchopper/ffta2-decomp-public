#include "ui_element.h"

extern void UiImage_UpdatePolygonId(UiElement *);

void UiElement_UpdateImagePolygonIds(UiCallbackElement *element)
{
    UiElementStorage *storage = element->header.storage;
    s32 associatedElementIndex;
    s32 firstAssociatedElementIndex;
    firstAssociatedElementIndex = element->header.descriptor->elementIndex + 1;
    associatedElementIndex = firstAssociatedElementIndex;
    goto c;
b:
    {
        UiElement *image = storage->elements[associatedElementIndex];
        if (image->kind == UI_ELEMENT_KIND_IMAGE) {
            UiImage_UpdatePolygonId(image);
        }
    }
    associatedElementIndex++;
c:
    if (associatedElementIndex < firstAssociatedElementIndex + element->associatedRecordSpan) goto b;
}
