#include "menu_widget_grid.h"

extern s32 MenuWidget_GetGridObjectCloseFlag(MenuWidgetObject *gridObject);
extern void MenuWidget_DestroyGridObjectIfPresent(MenuWidgetObject *gridObject);

MenuWidgetObject *MenuWidget_DestroyGridObjectWhenClosed(MenuWidgetObject *gridObject)
{
    if (gridObject == 0) return 0;
    if (MenuWidget_GetGridObjectCloseFlag(gridObject) == 0) return gridObject;
    MenuWidget_DestroyGridObjectIfPresent(gridObject);
    return 0;
}
