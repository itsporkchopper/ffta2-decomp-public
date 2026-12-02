#include "ui_element.h"

extern void UiImage_ClearPolygonId(UiElement *);

void UiElement_ClearImagePolygonIds(UiCallbackElement *element)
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
            UiImage_ClearPolygonId(image);
        }
    }
    associatedElementIndex++;
c:
    if (associatedElementIndex < firstAssociatedElementIndex + element->associatedRecordSpan) goto b;
}
