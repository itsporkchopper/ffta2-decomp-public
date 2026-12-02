#include "menu_widget_grid.h"

extern BOOL MenuWidget_GetGridObjectCloseFlag(MenuWidgetObject *gridObject);
extern void UiObj_Destroy(MenuWidgetObject *object);

MenuWidgetObject *MenuWidget_DestroyGridChildWhenClosed(MenuWidgetObject *childObject)
{
    if (childObject == 0) {
        return 0;
    }
    if (MenuWidget_GetGridObjectCloseFlag(childObject) == 0) {
        return childObject;
    }
    UiObj_Destroy(childObject);
    return 0;
}
