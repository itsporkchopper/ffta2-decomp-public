#include "menu_widget_kinds.h"

void MenuWidget_SetListHostScrollOffset(MenuWidgetListHost *listHost, s16 x, s16 y)
{
    if (listHost == 0) {
        return;
    }
    listHost->widget.object.x = x;
    listHost->widget.object.y = y;
    listHost->visibleLeft = -x;
    listHost->visibleRight = listHost->visibleLeft + 0x100;
    listHost->visibleTop = -y;
    listHost->visibleBottom = listHost->visibleTop + 0xc0;
}
