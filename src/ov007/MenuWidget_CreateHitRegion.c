#include "menu_widget_kinds.h"

extern MenuWidgetHitRegion *UiObj_Create(int, int, void *, int);
extern void MenuWidget_HandleHitRegionMessage(void);

MenuWidgetHitRegion *MenuWidget_CreateHitRegion(void)
{
    return UiObj_Create(0, sizeof(MenuWidgetHitRegion), MenuWidget_HandleHitRegionMessage, 0);
}
