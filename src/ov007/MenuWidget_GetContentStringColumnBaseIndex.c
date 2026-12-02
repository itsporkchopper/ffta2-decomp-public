#include "menu_widget_kinds.h"

u32 MenuWidget_GetContentStringColumnBaseIndex(MenuWidgetContentLists *window)
{
    s16 *p;
    if (window == 0) {
        return 0;
    }
    p = (s16 *)window->stringList;
    if (p == 0) {
        return 0;
    }
    if (p != 0) {
        p = (s16 *)(((UiList *)p)->columnCount * ((UiList *)p)->scrollRow + (((UiList *)p)->scrollColumn + ((UiList *)p)->cursorColumn));
    }
    return (u8)(u32)p;
}
