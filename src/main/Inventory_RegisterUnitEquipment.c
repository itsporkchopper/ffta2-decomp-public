#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u16 id; s8 equippedCount; s8 ownedCount; } InventoryEntry;
extern InventoryEntry *Inventory_FindEntry(u32);
extern void Inventory_AdjustQuantity(u32, s32);
void Inventory_RegisterUnitEquipment(u8 *unit, s32 registerEquipment)
{
    s32 i;
    if (unit == 0) return;
    i = 0;
    goto c;
b:  {
        u32 id = *(u16 *)(unit + i * 2 + 0x44);
        if (id >= 1 && id <= 0x19b && registerEquipment != 0) {
            InventoryEntry *entry;
            Inventory_AdjustQuantity(id, 1);
            entry = Inventory_FindEntry(id);
            if (entry->equippedCount < 99) entry->equippedCount = entry->equippedCount + 1;
        }
    }
    i++;
c:  if (i < 5) goto b;
}
