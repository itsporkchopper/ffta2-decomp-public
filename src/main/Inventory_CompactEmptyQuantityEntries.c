#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "types.h"
#include "save_data.h"
extern SaveInventoryEntry *Inventory_GetEntryArrayForItem(u32, s32 *);
extern void MI_CpuCopy8(void *, void *, u32);
extern void MI_CpuFill8(void *, u32, u32);
void Inventory_CompactEmptyQuantityEntries(u32 itemId)
{
    s32 entryCount;
    SaveInventoryEntry *groupEntries;
    s32 i;
    SaveInventoryEntry *scanEntry;
    s32 removedCount;
    s32 ownedEntryCount;
    groupEntries = Inventory_GetEntryArrayForItem(itemId, &entryCount);
    ownedEntryCount = 0;
    scanEntry = groupEntries;
    i = 0;
    goto c1;
b1: if (scanEntry->ownedCount > 0) ownedEntryCount++;
    i++;
    scanEntry++;
c1: if (i < entryCount) goto b1;
    if (ownedEntryCount == 0) return;
    removedCount = 0;
    i = 0;
    goto c2;
b2: {
        SaveInventoryEntry *entry = &groupEntries[i];
        if (entry->ownedCount != 0) {
            i++;
        } else {
            MI_CpuCopy8(&groupEntries[i + 1], entry, (entryCount - (i + 1 + removedCount)) * 4);
            removedCount++;
            MI_CpuFill8(&groupEntries[entryCount - removedCount], 0, 4);
        }
    }
c2: if (i < ownedEntryCount) goto b2;
}
