#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u16 id; s8 equippedCount; s8 ownedCount; } InventoryEntry;
extern InventoryEntry *Inventory_GetEntryArrayForItem(u32, s32 *);
InventoryEntry *Inventory_FindEntry(u32 itemId)
{
    s32 entryCount;
    InventoryEntry *entry;
    s32 i;
    if (itemId > 0x27a) itemId = 0x27a;
    if (itemId == 0) return 0;
    entry = Inventory_GetEntryArrayForItem(itemId, &entryCount);
    if (entry == 0) return 0;
    i = 0;
    goto c;
b:  if (entry->id != 0) {
        if (entry->id == itemId) return entry;
    }
    i++;
    entry++;
c:  if (i < entryCount) goto b;
    return 0;
}
