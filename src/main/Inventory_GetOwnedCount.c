#include "types.h"
extern s8 *Inventory_FindEntry();
s32 Inventory_GetOwnedCount(void)
{
    s8 *entryBytes = Inventory_FindEntry();
    if (entryBytes) return entryBytes[3];
    return 0;
}
