#include "types.h"
#pragma opt_loop_invariants off
#include "save_data.h"
extern SaveInventoryEntry *Inventory_GetEntryArrayForItem(u32 itemId, s32 *n);
s32 Inventory_CountOwnedConsumableEntries(void)
{
    s32 entryCount;
    SaveInventoryEntry *entry = Inventory_GetEntryArrayForItem(0x19c, &entryCount);
    s32 i;
    s32 ownedEntryCount;
    i = ownedEntryCount = 0;
    goto cond;
body:
    if (entry->itemId != 0) {
        if (entry->ownedCount > 0) ownedEntryCount++;
    }
    i++;
    entry++;
cond:
    if (i < entryCount) goto body;
    return ownedEntryCount;
}
