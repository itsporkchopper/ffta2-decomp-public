#include "ui_element.h"

extern void UiImage_SetWidthPercent(UiImageElement *image, u32 percentage);

void UiElement_SetAssociatedImageWidthPercent(UiElement *element, u32 widthPercent)
{
    UiElement **followingElements = element->storage->elements + (element->descriptor->elementIndex + 1);
    UiImage_SetWidthPercent((UiImageElement *)followingElements[3], widthPercent);
}
