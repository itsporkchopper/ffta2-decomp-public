#include "ui_element.h"

extern void UiElement_SetDrawCallback(void *, u32, u32, u32);

void UiElement_InitCallbackData(UiCallbackElement *element)
{
    element->associatedMatchCount = ((UiCallbackElementDescriptor *)element->header.descriptor)->associatedMatchCount;
    UiElement_SetDrawCallback(element, 0, 0, 0);
}
