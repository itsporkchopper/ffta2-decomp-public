#include "ui_element.h"

extern u32 UiElement_ApplyImageListAttributes(UiElement **elements, u32 elementCount, u32 attributeMode, u32 attributeValue);

u32 UiElement_ApplyReferencedImageListAttributes(UiCallbackElement *element, u32 attributeMode, u32 attributeValue)
{
    if (element == 0) return -1;
    return UiElement_ApplyImageListAttributes(element->header.storage->elements + (element->header.descriptor->elementIndex + 1), element->associatedRecordSpan, attributeMode, attributeValue);
}
