#include "types.h"
#pragma opt_strength_reduction off
#include "save_data.h"
extern SaveInventoryEntry *Inventory_FindEntry(u32);
extern void Inventory_AdjustQuantity(u32, s32);
void Inventory_RegisterUnitEquipment(u8 *unit, s32 registerEquipment)
{
    s32 i;
    if (unit == 0) return;
    i = 0;
    goto c;
b:  {
        u32 itemId = *(u16 *)(unit + i * 2 + 0x44);
        if (itemId >= 1 && itemId <= 0x19b && registerEquipment != 0) {
            SaveInventoryEntry *entry;
            Inventory_AdjustQuantity(itemId, 1);
            entry = Inventory_FindEntry(itemId);
            if (entry->equippedCount < 99) entry->equippedCount = entry->equippedCount + 1;
        }
    }
    i++;
c:  if (i < 5) goto b;
}
