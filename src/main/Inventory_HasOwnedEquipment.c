#include "types.h"
#include "save_data.h"
extern SaveInventoryEntry *Inventory_GetEntryArray(void);
s32 Inventory_HasOwnedEquipment(void)
{
    SaveInventoryEntry *entry = Inventory_GetEntryArray();
    s32 i = 0;
    goto cond;
body:
    if (entry->itemId != 0) {
        if (entry->ownedCount > 0) {
            if (entry->itemId >= 1 && entry->itemId <= 0x19b) return 1;
        }
    }
    i++;
    entry++;
cond:
    if (i < 0x27b) goto body;
    return 0;
}
