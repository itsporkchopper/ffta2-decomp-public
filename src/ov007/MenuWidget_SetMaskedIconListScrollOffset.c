#include "menu_widget_grid.h"

void MenuWidget_SetMaskedIconListScrollOffset(MenuWidgetMaskedIconList *maskedIconList, s32 offsetX, s32 offsetY)
{
    if (maskedIconList == 0) {
        return;
    }
    maskedIconList->widget.object.x = offsetX;
    maskedIconList->widget.object.y = offsetY;
    maskedIconList->visibleLeft = -offsetX;
    maskedIconList->visibleRight = maskedIconList->visibleLeft + 0x100;
    maskedIconList->visibleTop = -offsetY;
    maskedIconList->visibleBottom = maskedIconList->visibleTop + 0xc0;
}
