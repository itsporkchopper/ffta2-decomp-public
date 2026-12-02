#include "ui_element.h"

void UiElement_InvokeDrawCallback(UiCallbackElement *element, void *renderContext)
{
    s32 x = element->header.x;
    s32 y = element->header.y;
    if (element->callbackFlags & 1) {
        x = (s16)(x + element->header.width);
    }
    if (element->callbackFlags & 2) {
        y = (s16)(y + element->header.height);
    }
    element->drawCallback(element->callbackData, x, y, 0, element, renderContext);
}
