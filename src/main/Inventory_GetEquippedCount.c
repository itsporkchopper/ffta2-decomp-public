#include "types.h"
extern s8 *Inventory_FindEntry();
s32 Inventory_GetEquippedCount(void)
{
    s8 *p = Inventory_FindEntry();
    if (p) return p[2];
    return 0;
}
