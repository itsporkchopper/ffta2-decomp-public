#include "ui_element.h"

extern u32 UiColor_Get(u32 colorIndex);

/* Writes +0x1e, the image tint color. */
void UiElement_SetColor(UiImageElement *element, u32 colorIndex)
{
    element->tintColor = UiColor_Get(colorIndex);
}
