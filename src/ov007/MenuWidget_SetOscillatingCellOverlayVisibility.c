#include "ui_object.h"

extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);

void MenuWidget_SetOscillatingCellOverlayVisibility(u8 *cellOverlay, u32 visible)
{
    UiElement *overlayElement;
    if (cellOverlay == 0) {
        return;
    }
    overlayElement = UiElement_FindById(&((UiObj *)cellOverlay)->elementStorage, 0);
    overlayElement->visible = visible;
}
