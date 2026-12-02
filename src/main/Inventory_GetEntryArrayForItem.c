#include "save_data.h"
extern SaveInventoryEntry *Inventory_GetEntryArray();
SaveInventoryEntry *Inventory_GetEntryArrayForItem(u32 itemId, u32 *outEntryCount)
{
    SaveInventoryEntry *inventoryEntries = Inventory_GetEntryArray();
    if (outEntryCount == 0) return 0;
    if (itemId < 0x19c) { *outEntryCount = 0x19c; return; }
    if (itemId < 0x1af) { *outEntryCount = 0x13; return inventoryEntries + 0x19c; }
    if (itemId >= 0x1af + 0xcc) return 0;
    *outEntryCount = 0xcc;
    return inventoryEntries + 0x1af;
}
