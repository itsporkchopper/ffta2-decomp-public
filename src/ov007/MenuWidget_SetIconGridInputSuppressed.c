#include "menu_widget_grid.h"

void MenuWidget_SetIconGridInputSuppressed(MenuWidgetMaskedIconList *iconGrid, s32 suppressed)
{
    if (iconGrid == 0 || suppressed == iconGrid->inputFlags.inputSuppressed) {
        return;
    }
    iconGrid->inputFlags.inputSuppressed = suppressed;
}
