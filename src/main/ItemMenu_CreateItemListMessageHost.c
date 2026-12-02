#include "types.h"
extern void *UiObj_Create(void *objectStorage, s32 size, void *handlerAddress, s32 z);
extern void ItemMenu_HandleItemListMessageHost(void);
void *ItemMenu_CreateItemListMessageHost(void)
{
    return UiObj_Create(0, 0x88, ItemMenu_HandleItemListMessageHost, 0);
}
