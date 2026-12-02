#include "ui_element.h"

void UiElement_SetOpacityWeightWithChildren(UiCallbackElement *element, u32 opacityWeight)
{
    u8 maskedOpacityWeight = opacityWeight & 0x1f;
    UiElementStorage *storage;
    s32 associatedElementIndex;
    s32 firstAssociatedElementIndex;
    element->header.opacityWeight = maskedOpacityWeight;
    storage = element->header.storage;
    firstAssociatedElementIndex = element->header.descriptor->elementIndex + 1;
    associatedElementIndex = firstAssociatedElementIndex;
    goto c;
b:
    storage->elements[associatedElementIndex]->opacityWeight = maskedOpacityWeight;
    associatedElementIndex++;
c:
    if (associatedElementIndex < firstAssociatedElementIndex + element->associatedRecordSpan) goto b;
}
