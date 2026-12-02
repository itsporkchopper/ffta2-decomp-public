#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"
#include "save_data.h"
extern SaveInventoryEntry *Inventory_GetEntryArrayForItem(u32 itemId, s32 *n);
void Inventory_MoveEntryToEntryPosition(SaveInventoryEntry *targetEntry, SaveInventoryEntry *movedEntry)
{
    SaveInventoryEntry movedEntryCopy;
    s32 entryCount;
    s32 i;
    SaveInventoryEntry *scanEntry;
    s32 movedIndex;
    s32 targetIndex;
    SaveInventoryEntry *groupEntries;
    if (targetEntry == 0 || movedEntry == 0) return;
    groupEntries = Inventory_GetEntryArrayForItem(targetEntry->itemId, &entryCount);
    movedIndex = -1;
    targetIndex = movedIndex;
    scanEntry = groupEntries;
    i = 0;
    goto c0;
b0:
    {
        u32 id = scanEntry->itemId;
        if (id == movedEntry->itemId) movedIndex = i;
        if (id == targetEntry->itemId) targetIndex = i;
        scanEntry++;
        i++;
    }
c0:
    if (i < entryCount) goto b0;
    if (movedIndex < 0 || targetIndex < 0) return;
    if (movedIndex == targetIndex) return;
    if (movedIndex < targetIndex) {
        i = movedIndex;
        movedEntryCopy = *movedEntry;
        goto c1;
    b1:
        {
            u32 byteOffset = (u32)i * 4;
            SaveInventoryEntry *destinationEntry = (SaveInventoryEntry *)((u8 *)groupEntries + byteOffset);
            *destinationEntry = destinationEntry[1];
        }
        i++;
    c1:
        if (i < targetIndex) goto b1;
        groupEntries[targetIndex] = movedEntryCopy;
    } else {
        i = movedIndex;
        movedEntryCopy = *movedEntry;
        goto c2;
    b2:
        {
            u32 byteOffset = (u32)i * 4;
            SaveInventoryEntry *destinationEntry = (SaveInventoryEntry *)((u8 *)groupEntries + byteOffset);
            *destinationEntry = destinationEntry[-1];
        }
        i--;
    c2:
        if (i > targetIndex) goto b2;
        groupEntries[targetIndex] = movedEntryCopy;
    }
}
