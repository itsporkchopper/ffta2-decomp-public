#include "item_data.h"
#include "unit.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

s32 Unit_CheckAbilityEquipmentRequirement(Unit *unit, u32 equipmentRequirement)
{
    s32 i;
    ItemDataRecord *itemRecord;
    u32 categoryMatch;

    if (equipmentRequirement == 0 || equipmentRequirement == 0x80) {
        return 1;
    }
    i = 0;
    goto cond;
body:
    {
        u16 equippedItemId = unit->equippedItemIds[i];
        if (equippedItemId == 0) goto next;
        itemRecord = ItemData_GetRecord(equippedItemId);
        if (equipmentRequirement == 0x87) {
            if (itemRecord->unk_12 >= 0x45 && itemRecord->unk_12 <= 0x51) {
                return 2;
            }
        }
        if (itemRecord->type == equipmentRequirement) {
            return 1;
        }
        if ((equipmentRequirement & 0x80) == 0) goto next;
        categoryMatch = 0;
        switch (equipmentRequirement - 0x81) {
        case 0: categoryMatch = itemRecord->flags.bits.flag07; break;
        case 1: categoryMatch = itemRecord->flags.bits.flag08; break;
        case 2: categoryMatch = itemRecord->flags.bits.flag09; break;
        case 3: categoryMatch = itemRecord->flags.bits.flag10; break;
        case 4: categoryMatch = itemRecord->flags.bits.flag11 + itemRecord->flags.bits.flag07; break;
        case 5: categoryMatch = itemRecord->flags.bits.flag12; break;
        }
        if (categoryMatch != 0) {
            return 1;
        }
    }
next:
    i++;
cond:
    if (i < 5) goto body;
    return 0;
}
