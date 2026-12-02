#include "menu_widget_grid.h"

extern void UiTextPanel_HideById(u32 panelId);

void MenuWidget_RequestGridObjectTreeClose(MenuWidgetObject *object)
{
    MenuWidgetEntryGrid *grid = (MenuWidgetEntryGrid *)object;
    s32 i;
    if (object == 0) return;
    if (object->lifecycleFlags.closing) return;
    if (object->lifecycleFlags.closed) return;
    switch (object->kind) {
    case MENU_WIDGET_KIND_ENTRY_GRID:
        grid->resultCode = 0;
        grid->flowFlags.closingDetails = 0;
        grid->flowFlags.detailsHidden = 0;
        grid->flowFlags.openingDetails = 0;
        UiTextPanel_HideById(0x71);
        i = 0;
        goto cond;
body:
        if (grid->children[i] != 0) MenuWidget_RequestGridObjectTreeClose(grid->children[i]);
        i++;
cond:
        if (i < MENU_WIDGET_ENTRY_GRID_CHILD_COUNT) goto body;
        break;
    case MENU_WIDGET_KIND_SCROLL_INDICATOR:
    case MENU_WIDGET_KIND_ITEM_ICON_TEXT_LIST:
    case MENU_WIDGET_KIND_MASKED_ICON_LIST:
    case MENU_WIDGET_KIND_LIST_HOST:
        break;
    }
    object->lifecycleFlags.ready = 0;
    object->lifecycleFlags.closeRequested = 1;
    object->lifecycleFlags.closing = 1;
}
