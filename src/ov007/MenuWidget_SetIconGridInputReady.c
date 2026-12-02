#include "menu_widget_grid.h"

void MenuWidget_SetIconGridInputReady(MenuWidgetMaskedIconList *iconGrid, s32 inputReady)
{
    if (iconGrid == 0 || inputReady == iconGrid->inputFlags.inputReady) {
        return;
    }
    iconGrid->inputFlags.inputReady = inputReady;
}
