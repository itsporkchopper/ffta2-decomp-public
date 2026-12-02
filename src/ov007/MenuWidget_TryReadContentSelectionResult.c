#include "menu_widget_kinds.h"
extern u32 MenuWidget_TryGetListSelectionResult(MenuWidgetListSelectionHost *window, u8 *resultOut);
extern u32 MenuWidget_TryGetCompositeMenuResult(MenuWidgetCompositeMenu *window, u8 *resultOut);
extern u32 MenuWidget_GetContentPreviewSelectedIndex(MenuWidgetContentLists *window);
u32 MenuWidget_TryReadContentSelectionResult(MenuWidgetObject *menu, u8 *resultOut)
{
    MenuWidgetContentLists *contentLists = (MenuWidgetContentLists *)menu;
    u8 resultCode;
    if (menu == 0) return 0;
    switch (menu->kind) {
    case MENU_WIDGET_KIND_TEXT_CHOICE:
    case MENU_WIDGET_KIND_LIST:
    case MENU_WIDGET_KIND_INDEXED_TEXT_PANEL:
    case MENU_WIDGET_KIND_CONTENT_PANEL:
        break;
    case MENU_WIDGET_KIND_LIST_SELECTION_HOST:
        return MenuWidget_TryGetListSelectionResult((MenuWidgetListSelectionHost *)menu, resultOut);
    case MENU_WIDGET_KIND_COMPOSITE_MENU:
        return MenuWidget_TryGetCompositeMenuResult((MenuWidgetCompositeMenu *)menu, resultOut);
    case MENU_WIDGET_KIND_CONTENT_LISTS:
        resultCode = contentLists->resultCode;
        if (resultOut != 0) {
            if (contentLists->viewFlags.textRowVisibilityRequest != 0) {
                *(u16 *)(resultOut + 2) = contentLists->previewCount;
            } else {
                *(u16 *)(resultOut + 2) = MenuWidget_GetContentPreviewSelectedIndex(contentLists);
            }
            resultOut[0] = resultCode;
        }
        contentLists->resultCode = 0;
        if (resultCode != 0) return 1;
        break;
    }
    return 0;
}
