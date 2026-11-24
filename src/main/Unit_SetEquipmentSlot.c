#include "types.h"
typedef struct { u8 pad[2]; s8 equippedCount; } InventoryEquippedCountView;
extern InventoryEquippedCountView *Inventory_FindEntry(u32 id);
s32 Unit_SetEquipmentSlot(u8 *unit, u32 slotIndex, u32 id, s32 updateEquippedCount)
{
    InventoryEquippedCountView *entry;
    if (id < 1 || id > 0x19b) return 0;
    *(u16 *)(unit + slotIndex * 2 + 0x44) = id;
    if (updateEquippedCount != 0) {
        entry = Inventory_FindEntry(id);
        if (entry->equippedCount < 99) entry->equippedCount++;
    }
    return 1;
}
