#include "menu_widget_kinds.h"
extern u8 MenuWidget_GetContentStringColumnBaseIndex(MenuWidgetContentLists *contentLists);
void MenuWidget_CopyCompositePageSelection(MenuWidgetCompositeMenu *compositeMenu, u8 *pageSelection)
{
    if (compositeMenu == 0 || pageSelection == 0) return;
    pageSelection[0] = compositeMenu->pageIndex;
    pageSelection[1] = MenuWidget_GetContentStringColumnBaseIndex(compositeMenu->contentLists);
}
