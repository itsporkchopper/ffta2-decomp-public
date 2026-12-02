#include "ui_object.h"

extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);

void MenuWidget_SetElementListVisibility(u8 *window, const u16 *elementIds, s32 elementCount, u32 visibilityBit)
{
    s32 elementIndex = 0;
    goto cond;
body:
    {
        UiElement *element = UiElement_FindById(&((UiObj *)window)->elementStorage, elementIds[elementIndex]);
        if (elementIds[elementIndex] == 0x3c) {
            element->visible = 0;
        } else {
            element->visible = visibilityBit;
        }
        elementIndex++;
    }
cond:
    if (elementIndex < elementCount) goto body;
}
