#include "unit.h"

extern s32 Unit_GetProperty(Unit *unit, s32 propertyId);
extern void MI_CpuCopy8(s32 src, void *dst, s32 byteCount);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern u32 Unit_CheckEquipment(Unit *unit, void *equipment, u32 checkMask, s8 checkSlotIndex);

u32 Unit_PreviewEquipmentAbilityChange(Unit *unit, s32 proposedAbilityId)
{
    u32 equipmentChangeMask = 0;
    s32 i;
    u16 equipmentItems[5];
    u16 singleSlotItems[5];
    u16 previousAbilityId;
    u32 equipmentResult;
    u32 slotBit;

    if (unit == 0) {
        return 0;
    }
    previousAbilityId = Unit_GetProperty(unit, 0x29);
    if (proposedAbilityId == previousAbilityId) {
        return equipmentChangeMask;
    }
    unit->equippedPAbilityId = proposedAbilityId;
    MI_CpuCopy8(Unit_GetProperty(unit, 0x25), equipmentItems, 10);
    equipmentResult = Unit_CheckEquipment(unit, equipmentItems, equipmentChangeMask, -1);
    if (equipmentResult & 1) {
        equipmentChangeMask |= 0x80000000;
        i = 0;
        goto cond;
body:
        if (equipmentItems[i] >= 1 && equipmentItems[i] <= 0x19b) {
            slotBit = 1 << i;
            equipmentResult = Unit_CheckEquipment(unit, equipmentItems, slotBit, i);
            if (equipmentResult & 1) {
                if (equipmentResult & 2) {
                    equipmentItems[i] = 0;
                    i = 0;
                    equipmentChangeMask |= slotBit;
                } else if (equipmentResult & 4) {
                    MI_CpuFill8(singleSlotItems, 0, 10);
                    singleSlotItems[i] = equipmentItems[i];
                    equipmentResult = Unit_CheckEquipment(unit, singleSlotItems, slotBit, i);
                    if (equipmentResult & 2) {
                        equipmentItems[i] = 0;
                        i = 0;
                        equipmentChangeMask |= slotBit;
                    }
                }
            }
        }
        i++;
cond:
        if (i < 5) goto body;
    }
    unit->equippedPAbilityId = previousAbilityId;
    return equipmentChangeMask;
}
