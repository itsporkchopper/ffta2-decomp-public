#include "types.h"
#pragma opt_loop_invariants off
#include "save_data.h"
extern SaveInventoryEntry *Inventory_GetEntryArrayForItem(u32 itemId, s32 *n);
SaveInventoryEntry *Inventory_GetOwnedEquipmentEntryByOrdinal(s32 ordinal)
{
    s32 entryCount;
    SaveInventoryEntry *entry = Inventory_GetEntryArrayForItem(0, &entryCount);
    s32 i;
    s32 ownedEntryIndex;
    i = ownedEntryIndex = 0;
    goto cond;
body:
    if (entry->itemId != 0) {
        if (entry->ownedCount > 0) {
            if (ordinal == ownedEntryIndex) return entry;
            ownedEntryIndex++;
        }
    }
    i++;
    entry++;
cond:
    if (i < entryCount) goto body;
    return 0;
}
