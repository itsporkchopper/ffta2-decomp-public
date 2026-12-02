#include "ui_element.h"

void UiElement_SetDimmedWithChildren(UiCallbackElement *element, u32 dimmed)
{
    UiElementStorage *storage;
    s32 associatedElementIndex;
    s32 firstAssociatedElementIndex;
    element->header.dimmed = dimmed;
    storage = element->header.storage;
    firstAssociatedElementIndex = element->header.descriptor->elementIndex + 1;
    associatedElementIndex = firstAssociatedElementIndex;
    goto c;
b:
    storage->elements[associatedElementIndex]->dimmed = dimmed;
    associatedElementIndex++;
c:
    if (associatedElementIndex < firstAssociatedElementIndex + element->associatedRecordSpan) goto b;
}
