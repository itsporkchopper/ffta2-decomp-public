#include "types.h"
extern s8 *Inventory_FindEntry(u32 itemId);
s32 Inventory_GetOwnedCount(u32 itemId)
{
    s8 *entryBytes = Inventory_FindEntry(itemId);
    if (entryBytes) return entryBytes[3];
    return 0;
}
