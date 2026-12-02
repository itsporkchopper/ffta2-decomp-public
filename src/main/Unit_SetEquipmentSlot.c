#include "unit.h"
typedef struct { u8 pad[2]; s8 equippedCount; } InventoryEquippedCountView;
extern InventoryEquippedCountView *Inventory_FindEntry(u32 itemId);
s32 Unit_SetEquipmentSlot(Unit *unit, u32 slotIndex, u32 itemId, s32 updateEquippedCount)
{
    InventoryEquippedCountView *entry;
    if (itemId < 1 || itemId > 0x19b) return 0;
    unit->equippedItemIds[slotIndex] = itemId;
    if (updateEquippedCount != 0) {
        entry = Inventory_FindEntry(itemId);
        if (entry->equippedCount < 99) entry->equippedCount++;
    }
    return 1;
}
