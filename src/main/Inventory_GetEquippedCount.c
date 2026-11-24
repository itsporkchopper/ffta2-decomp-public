#include "types.h"
extern s8 *Inventory_FindEntry();
s32 Inventory_GetEquippedCount(void)
{
    s8 *entryBytes = Inventory_FindEntry();
    if (entryBytes) return entryBytes[2];
    return 0;
}
