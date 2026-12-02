#include "menu_widget_grid.h"

extern void MenuWidget_SetCompositeListElementsVisible(u32 visible);
extern void *UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, void *args);
extern void MenuWidget_HandleEntryGridMessage(void);

MenuWidgetEntryGrid *MenuWidget_CreateEntryGrid(u32 initializationFlags, u32 gridSelectionAndScrollAddress)
{
    u32 args[3];
    args[1] = initializationFlags;
    args[2] = gridSelectionAndScrollAddress;
    MenuWidget_SetCompositeListElementsVisible(1);
    return UiObj_Create(0, sizeof(MenuWidgetEntryGrid), MenuWidget_HandleEntryGridMessage, args);
}
