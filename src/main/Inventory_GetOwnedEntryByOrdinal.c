#include "types.h"
#include "save_data.h"
extern SaveInventoryEntry *Inventory_GetEntryArray(void);
SaveInventoryEntry *Inventory_GetOwnedEntryByOrdinal(s32 ordinal)
{
    SaveInventoryEntry *entry = Inventory_GetEntryArray();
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
    if (i < 0x27b) goto body;
    return 0;
}
