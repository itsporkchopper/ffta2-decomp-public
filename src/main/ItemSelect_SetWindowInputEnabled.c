#include "types.h"

extern void ItemSelect_SetInputEnabled(void *selectorWindow, s32 enabled);

void ItemSelect_SetWindowInputEnabled(u8 *selectorWindow, s32 enabled)
{
    if (selectorWindow == 0) return;
    if (selectorWindow[0x7c] != 0x13) return;
    ItemSelect_SetInputEnabled(selectorWindow, enabled);
}
