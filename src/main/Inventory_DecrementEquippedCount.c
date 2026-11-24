#include "types.h"
typedef struct { u16 id; s8 equippedCount; s8 ownedCount; } InventoryEntry;
extern InventoryEntry *Inventory_FindEntry(u32);
u32 Inventory_DecrementEquippedCount(u32 itemId)
{
    InventoryEntry *entry;
    if (itemId < 1 || itemId > 0x19b) return 0;
    entry = Inventory_FindEntry(itemId);
    if (entry != 0) {
        if (entry->equippedCount > 0) entry->equippedCount = entry->equippedCount - 1;
    }
    return 1;
}
