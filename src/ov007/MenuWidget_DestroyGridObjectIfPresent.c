#include "menu_widget_grid.h"

extern void UiObj_Destroy(MenuWidgetObject *object);

void MenuWidget_DestroyGridObjectIfPresent(MenuWidgetObject *gridObject)
{
    if (gridObject == 0) return;
    UiObj_Destroy(gridObject);
}
