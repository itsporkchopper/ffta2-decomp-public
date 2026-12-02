#include "menu_widget_grid.h"

extern void UiList_SetScrollAndSelection(void *listWidget, u32 firstVisibleIndex, s32 selectedIndex, u32 sendSelectionEvent);

void MenuWidget_SetIconGridSelectionIndex(MenuWidgetMaskedIconList *iconGrid, s32 selectedIndex)
{
    void *listWidget;
    if (iconGrid == 0) {
        return;
    }
    listWidget = iconGrid->list;
    if (listWidget == 0) {
        return;
    }
    if (selectedIndex < 0 || selectedIndex >= MENU_WIDGET_ENTRY_GRID_CELL_COUNT) {
        return;
    }
    UiList_SetScrollAndSelection(listWidget, 0, selectedIndex, 0);
}
