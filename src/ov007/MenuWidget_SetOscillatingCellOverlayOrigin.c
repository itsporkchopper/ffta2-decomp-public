#include "menu_widget_kinds.h"

extern void MenuWidget_ApplyOscillatingCellOverlayPosition(MenuWidgetOscillatingCellOverlay *cellOverlay);

void MenuWidget_SetOscillatingCellOverlayOrigin(MenuWidgetOscillatingCellOverlay *cellOverlay, s16 originX, s16 originY)
{
    if (cellOverlay == 0) {
        return;
    }
    cellOverlay->motion.originX = originX;
    cellOverlay->motion.originY = originY;
    MenuWidget_ApplyOscillatingCellOverlayPosition(cellOverlay);
}
