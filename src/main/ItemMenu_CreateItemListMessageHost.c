#include "types.h"
extern void *UiObj_Create(void *p, s32 size, void *fn, s32 z);
extern void func_02108378(void);
void *ItemMenu_CreateItemListMessageHost(void)
{
    return UiObj_Create(0, 0x88, func_02108378, 0);
}
