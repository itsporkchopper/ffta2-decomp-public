#include "types.h"
#include "save_data.h"
extern SaveInventoryEntry *Inventory_GetEntryArray(void);
s32 Inventory_CountOwnedEntries(void)
{
    SaveInventoryEntry *entry = Inventory_GetEntryArray();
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
    if (i < 0x27b) goto body;
    return ownedEntryCount;
}
