#include "ui_element.h"

void UiElement_SetIntensityWeight(UiElement *element, u32 intensityWeight)
{
    element->intensityWeight = (u8)(intensityWeight & 0x1f);
}
