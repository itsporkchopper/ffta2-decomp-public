#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#include "save_data.h"
extern SaveInventoryEntry *Inventory_GetEntryArrayForItem(u32, s32 *);
extern void Inventory_CompactEmptyQuantityEntries(u32);
s32 Inventory_AdjustQuantity(u32 itemId, s32 quantityDelta)
{
    s32 entryCount;
    SaveInventoryEntry *groupEntries;
    SaveInventoryEntry *entry;
    s32 i;
    s32 r;
    s32 updatedQuantity;
    r = 0;
    if (quantityDelta == 0) return r;
    if (itemId > 0x27a) itemId = 0x27a;
    if (itemId == 0) return 0;
    groupEntries = Inventory_GetEntryArrayForItem(itemId, &entryCount);
    if (groupEntries == 0) return 0;
    entry = groupEntries;
    i = 0;
    goto c1;
b1: if (entry->itemId != 0) {
        if (entry->itemId == itemId) { r = 1; goto e1; }
    }
    i++;
    entry++;
c1: if (i < entryCount) goto b1;
e1: if (r == 0) {
        if (quantityDelta > 0) {
            entry = groupEntries;
            i = 0;
            goto c2;
b2:         if (entry->itemId == 0) { r = 1; goto e2; }
            i++;
            entry++;
c2:         if (i < entryCount) goto b2;
        }
    }
e2: if (r == 0) return 0;
    entry->itemId = itemId;
    updatedQuantity = entry->ownedCount + quantityDelta;
    if (quantityDelta > 0) {
        if (updatedQuantity > 99) { r = updatedQuantity - 99; updatedQuantity = 99; } else r = 0;
    } else {
        if (updatedQuantity < 0) { r = updatedQuantity; updatedQuantity = 0; } else r = 0;
    }
    entry->ownedCount = updatedQuantity;
    if (entry->ownedCount <= 0) Inventory_CompactEmptyQuantityEntries(entry->itemId);
    return r;
}
