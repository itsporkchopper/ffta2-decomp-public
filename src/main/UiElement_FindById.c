#include "ui_element.h"

UiElement *UiElement_FindById(UiElementStorage *storage, u32 elementId)
{
    u32 elementIndex = 0;
    goto cond;
body:
    {
        UiElement *element = storage->elements[elementIndex];
        if (element->descriptor->elementId == elementId) {
            return element;
        }
    }
    elementIndex++;
cond:
    if (elementIndex < ((volatile UiElementStorage *)storage)->elementCount) goto body;
    return 0;
}
