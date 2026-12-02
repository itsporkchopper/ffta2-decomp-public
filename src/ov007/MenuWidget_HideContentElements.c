#include "menu_widget_kinds.h"

extern void *UiElement_FindById(void *, int);
extern void UiElement_SetVisibleWithChildren(void *, int);

void MenuWidget_HideContentElements(MenuWidgetContentLists *contentLists)
{
    if (contentLists == 0) {
        return;
    }
    contentLists->viewFlagsWord |= MENU_WIDGET_CONTENT_FLAG_ELEMENTS_HIDDEN;
    UiElement_SetVisibleWithChildren(UiElement_FindById(&contentLists->object.elementStorage, 0), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&contentLists->object.elementStorage, 10), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&contentLists->object.elementStorage, 0x14), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&contentLists->object.elementStorage, 0x17), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&contentLists->object.elementStorage, 0x41), 0);
    UiElement_SetVisibleWithChildren(UiElement_FindById(&contentLists->object.elementStorage, 0x6d), 0);
}
