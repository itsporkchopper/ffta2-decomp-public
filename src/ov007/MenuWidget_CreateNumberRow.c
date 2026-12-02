#include "menu_widget_kinds.h"

extern void *UiObj_Create(int, int, void *, void *);
extern void MenuWidget_HandleNumberRowMessage(void);

MenuWidgetNumberRow *MenuWidget_CreateNumberRow(u8 value, u8 imageOffset)
{
    struct { u32 x; u8 *initArgs; u32 y; } createMessage;
    u8 initStorage[4];
    initStorage[0] = value;
    initStorage[1] = imageOffset;
    createMessage.initArgs = initStorage;
    return UiObj_Create(0, sizeof(MenuWidgetNumberRow), MenuWidget_HandleNumberRowMessage, &createMessage);
}
