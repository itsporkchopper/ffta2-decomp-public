#include "menu_widget_kinds.h"

extern void MenuWidget_CloseTree(MenuWidgetObject *widget);
void MenuWidget_CloseTree(MenuWidgetObject *widget)
{
    if (widget == 0) return;
    if (widget->lifecycleFlags.closing != 0) return;
    if (widget->lifecycleFlags.closed != 0) return;
    switch (widget->kind) {
    case MENU_WIDGET_KIND_LIST_SELECTION_HOST:
        ((MenuWidgetListSelectionHost *)widget)->resultCode = 0;
        if (((MenuWidgetListSelectionHost *)widget)->textChoice != 0) MenuWidget_CloseTree(&((MenuWidgetListSelectionHost *)widget)->textChoice->widget);
        if (((MenuWidgetListSelectionHost *)widget)->indexedTextPanel != 0) MenuWidget_CloseTree(&((MenuWidgetListSelectionHost *)widget)->indexedTextPanel->widget);
        if (((MenuWidgetListSelectionHost *)widget)->contentList != 0) MenuWidget_CloseTree(&((MenuWidgetListSelectionHost *)widget)->contentList->widget);
        break;
    case MENU_WIDGET_KIND_COMPOSITE_MENU:
        ((MenuWidgetCompositeMenu *)widget)->resultCode = 0;
        if (((MenuWidgetCompositeMenu *)widget)->contentPanel != 0) MenuWidget_CloseTree(&((MenuWidgetCompositeMenu *)widget)->contentPanel->widget);
        if (((MenuWidgetCompositeMenu *)widget)->contentLists != 0) MenuWidget_CloseTree(&((MenuWidgetCompositeMenu *)widget)->contentLists->widget);
        if (((MenuWidgetCompositeMenu *)widget)->numberRow != 0) MenuWidget_CloseTree(&((MenuWidgetCompositeMenu *)widget)->numberRow->widget);
        break;
    case MENU_WIDGET_KIND_TEXT_CHOICE:
    case MENU_WIDGET_KIND_LIST:
    case MENU_WIDGET_KIND_INDEXED_TEXT_PANEL:
    case MENU_WIDGET_KIND_CONTENT_PANEL:
    case MENU_WIDGET_KIND_CONTENT_LISTS:
        break;
    }
    widget->lifecycleFlags.ready = 0;
    widget->lifecycleFlags.closeRequested = 1;
    widget->lifecycleFlags.closing = 1;
}
