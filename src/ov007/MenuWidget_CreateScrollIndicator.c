#include "menu_widget_kinds.h"

extern void *UiObj_Create(u32 objectStorage, u32 byteCount, void *messageHandler, void *initMessage);
extern s32 MenuWidget_HandleScrollIndicatorMessage(MenuWidgetScrollIndicator *indicator, u32 *message);

MenuWidgetScrollIndicator *MenuWidget_CreateScrollIndicator(u32 layoutResource)
{
    struct { u32 layoutResource; u32 b; u32 *initArguments; u32 d; } createStorage;
    createStorage.layoutResource = layoutResource;
    createStorage.initArguments = &createStorage.layoutResource;
    return UiObj_Create(0, sizeof(MenuWidgetScrollIndicator), MenuWidget_HandleScrollIndicatorMessage, &createStorage.b);
}
