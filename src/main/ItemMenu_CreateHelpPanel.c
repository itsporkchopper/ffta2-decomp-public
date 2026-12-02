#include "types.h"
extern void *UiObj_Create(void *objectStorage, s32 size, void *handlerAddress, s32 z);
extern void ItemMenu_HandleHelpPanelEvent(void);
void *ItemMenu_CreateHelpPanel(void)
{
    return UiObj_Create(0, 0xd0, ItemMenu_HandleHelpPanelEvent, 0);
}
