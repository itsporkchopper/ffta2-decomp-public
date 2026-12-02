#include "ui_element.h"

void UiElement_SetDrawCallback(UiCallbackElement *element, u32 drawCallback, u32 callbackData, u8 callbackFlags)
{
    element->callbackData = callbackData;
    element->drawCallback = (void (*)(u32, s32, s32, u32, UiCallbackElement *, void *))drawCallback;
    element->callbackFlags = callbackFlags;
}
