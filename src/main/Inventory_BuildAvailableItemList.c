#include "item_data.h"
#include "save_data.h"
extern void MI_CpuFill8(void *dst, u32 v, u32 n);
extern SaveInventoryEntry *Inventory_GetEntryArrayForItem(u32 itemId, s32 *n);
extern s32 Inventory_MatchesItemSelectionFilter(u32 x, u32 sel);
s32 Inventory_BuildAvailableItemList(s32 capacity, u16 *outItemIds, u32 selectionFilter)
{
    s32 entryCount;
    SaveInventoryEntry *entry;
    s32 itemCount = 0;
    s32 j;
    if (capacity <= 0) return itemCount;
    if (outItemIds != 0) MI_CpuFill8(outItemIds, itemCount, capacity * 2);
    entry = Inventory_GetEntryArrayForItem(0, &entryCount);
    j = 0;
    goto cond;
body:
    if (entry->itemId != 0) {
        if (entry->ownedCount > entry->equippedCount) {
            if (itemCount == capacity) goto end;
            if (Inventory_MatchesItemSelectionFilter(entry->itemId, selectionFilter) != 0) {
                if (ItemData_GetRecord(entry->itemId)->flags.bits.flag04 != 0) {
                    if (outItemIds != 0) outItemIds[itemCount] = entry->itemId;
                    itemCount++;
                }
            }
        }
    }
    j++;
    entry++;
cond:
    if (j < entryCount) goto body;
end:
    return itemCount;
}
