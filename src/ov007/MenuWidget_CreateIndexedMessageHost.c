#include "menu_widget_kinds.h"

extern void *UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, void *initMessage);
extern void MenuWidget_HandleIndexedMessageHostMessage(void);

MenuWidgetIndexedMessageHost *MenuWidget_CreateIndexedMessageHost(u8 mode)
{
    struct {
        u8 mode;
        u8 pad[3];
        u32 f4;
        u8 *initArgs;
        u32 fc;
    } createStorage;
    createStorage.mode = mode;
    createStorage.initArgs = &createStorage.mode;
    return UiObj_Create(0, sizeof(MenuWidgetIndexedMessageHost), MenuWidget_HandleIndexedMessageHostMessage, &createStorage.f4);
}
