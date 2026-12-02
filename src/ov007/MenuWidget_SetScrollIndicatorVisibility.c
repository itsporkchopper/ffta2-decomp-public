#include "ui_object.h"

extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);

void MenuWidget_SetScrollIndicatorVisibility(u8 *scrollIndicator, u32 indicatorIndex, u32 visible)
{
    u32 elementId;
    if (scrollIndicator == 0) {
        return;
    }
    switch (indicatorIndex) {
    case 0: elementId = 0; break;
    case 1: elementId = 1; break;
    case 2: elementId = 2; break;
    case 3: elementId = 3; break;
    default: return;
    }
    UiElement_FindById(&((UiObj *)scrollIndicator)->elementStorage, elementId)->visible = visible;
}
