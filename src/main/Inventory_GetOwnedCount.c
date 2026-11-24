#include "types.h"
extern s8 *Inventory_FindEntry();
s32 Inventory_GetOwnedCount(void)
{
    s8 *p = Inventory_FindEntry();
    if (p) return p[3];
    return 0;
}
