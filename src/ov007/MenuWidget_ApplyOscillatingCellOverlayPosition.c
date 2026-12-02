#include "menu_widget_kinds.h"

void MenuWidget_ApplyOscillatingCellOverlayPosition(MenuWidgetOscillatingCellOverlay *window)
{
    if (window == 0) {
        return;
    }
    window->widget.object.x = window->motion.positionX + window->motion.originX;
    window->widget.object.y = window->motion.positionY + window->motion.originY;
}
