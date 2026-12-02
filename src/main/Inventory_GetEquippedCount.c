#include "types.h"
extern s8 *Inventory_FindEntry(u32 itemId);
s32 Inventory_GetEquippedCount(u32 itemId)
{
    s8 *entryBytes = Inventory_FindEntry(itemId);
    if (entryBytes) return entryBytes[2];
    return 0;
}
