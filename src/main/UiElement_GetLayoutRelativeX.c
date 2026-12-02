#include "ui_element.h"

s16 UiElement_GetLayoutRelativeX(UiElement *element)
{
    return element->descriptor->x - element->storage->layout->originX;
}
