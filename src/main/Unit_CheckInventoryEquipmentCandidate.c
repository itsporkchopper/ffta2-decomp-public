#include "unit.h"
#include "save_data.h"
extern u32 Unit_CheckEquipment(Unit *, u16 *, u32, u32);
u32 Unit_CheckInventoryEquipmentCandidate(Unit *unit, SaveInventoryEntry *candidate, u16 *equipmentItems, u32 equipmentSlot)
{
    u32 matchingSlotCount = 0;
    u32 matchingSlotMask = 0;
    u32 resultFlags = 0x400;
    s32 i;
    if (candidate == 0) return 1;
    if (candidate->itemId >= 1 && candidate->itemId <= 0x19b) {
        equipmentItems[equipmentSlot] = candidate->itemId;
        resultFlags = Unit_CheckEquipment(unit, equipmentItems, 0, equipmentSlot);
        if (candidate->equippedCount >= candidate->ownedCount) resultFlags |= 0x20;
        i = 0;
        goto cond;
body:
        if (((volatile SaveInventoryEntry *)candidate)->itemId == unit->equippedItemIds[i]) {
            matchingSlotMask |= 1 << i;
            resultFlags |= 0x10;
            matchingSlotCount++;
        }
        i++;
cond:
        if (i < 5) goto body;
        if (matchingSlotCount == 1) {
            if ((1 << equipmentSlot) != matchingSlotMask) resultFlags |= 0x40;
        }
    }
    return resultFlags;
}
