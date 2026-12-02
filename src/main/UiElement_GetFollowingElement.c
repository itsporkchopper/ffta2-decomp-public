#include "ui_element.h"

UiElement *UiElement_GetFollowingElement(UiElement *element, u32 followingIndex)
{
    return element->storage->elements[element->descriptor->elementIndex + 1 + followingIndex];
}
