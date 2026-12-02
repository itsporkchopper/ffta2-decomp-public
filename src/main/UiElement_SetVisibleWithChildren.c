#include "ui_element.h"

void UiElement_SetVisibleWithChildren(UiCallbackElement *element, u32 visible)
{
    UiElementStorage *storage;
    s32 associatedElementIndex;
    s32 firstAssociatedElementIndex;
    element->header.visible = visible;
    storage = element->header.storage;
    firstAssociatedElementIndex = element->header.descriptor->elementIndex + 1;
    associatedElementIndex = firstAssociatedElementIndex;
    goto c;
b:
    storage->elements[associatedElementIndex]->visible = visible;
    associatedElementIndex++;
c:
    if (associatedElementIndex < firstAssociatedElementIndex + element->associatedRecordSpan) goto b;
}
