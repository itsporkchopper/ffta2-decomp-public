#include "types.h"
#pragma opt_loop_invariants off
#include "save_data.h"
extern SaveInventoryEntry *Inventory_GetEntryArrayForItem(u32, s32 *);
SaveInventoryEntry *Inventory_FindEntry(u32 itemId)
{
    s32 entryCount;
    SaveInventoryEntry *entry;
    s32 i;
    if (itemId > 0x27a) itemId = 0x27a;
    if (itemId == 0) return 0;
    entry = Inventory_GetEntryArrayForItem(itemId, &entryCount);
    if (entry == 0) return 0;
    i = 0;
    goto c;
b:  if (entry->itemId != 0) {
        if (entry->itemId == itemId) return entry;
    }
    i++;
    entry++;
c:  if (i < entryCount) goto b;
    return 0;
}
