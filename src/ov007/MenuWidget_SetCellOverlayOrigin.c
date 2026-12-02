#include "menu_widget_kinds.h"

extern void MenuWidget_ApplyCellOverlayPosition(MenuWidgetCellOverlay *cellOverlay);

void MenuWidget_SetCellOverlayOrigin(MenuWidgetCellOverlay *cellOverlay, s16 originX, s16 originY)
{
    if (cellOverlay == 0) {
        return;
    }
    cellOverlay->motion.originX = originX;
    cellOverlay->motion.originY = originY;
    MenuWidget_ApplyCellOverlayPosition(cellOverlay);
}
