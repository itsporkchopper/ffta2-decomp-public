#include "ui_element.h"

void UiElements_RestoreEnabledFlags(UiElementStorage *storage)
{
    s32 i;
    storage->listRowTextYOffset = 0;
    i = storage->elementCount - 1;
    goto cond;
body:
    {
        UiElement *element = storage->elements[i];
        i--;
        element->visible = element->descriptor->flags;
    }
cond:
    if (i >= 0) goto body;
}
