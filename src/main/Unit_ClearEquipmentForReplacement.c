#include "item_data.h"
#include "unit.h"
extern u32 Unit_GetProperty(void *unit, u32 propertyId);
extern u32 Unit_ClearEquipmentSlot(void *unit, u32 slotIndex, s32 updateEquippedCount);
extern s32 ItemData_IsCategoryOneExceptTypeTwentySix(u32 itemId);
extern s32 ItemData_IsCategoryOneTypeTwentySix(u32 itemId);
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u32 Unit_ClearEquipmentForReplacement(Unit *unit, u32 slotIndex, u32 replacementItemId, s32 updateEquippedCount)
{
    u32 affectedSlots = 0;
    s32 i;
    u32 originalAbilityId;
    if (unit == 0) return affectedSlots;
    originalAbilityId = (u16)Unit_GetProperty(unit, 0x29);
    Unit_ClearEquipmentSlot(unit, slotIndex, updateEquippedCount);
    affectedSlots |= 1 << slotIndex;
    if (originalAbilityId == 0x35c) {
        if (originalAbilityId != (u16)Unit_GetProperty(unit, 0x29)) {
            if (ItemData_IsCategoryOneExceptTypeTwentySix(replacementItemId) != 0) {
                i = 0;
                goto c1;
            b1:
                if (i != slotIndex) {
                    if (ItemData_IsCategoryOneExceptTypeTwentySix(unit->equippedItemIds[i]) != 0) {
                        Unit_ClearEquipmentSlot(unit, i & 0xff, updateEquippedCount);
                        affectedSlots |= 1 << i;
                    }
                }
                i++;
            c1:
                if (i < 5) goto b1;
            }
        }
    }
    if (originalAbilityId == 0x35a) {
        if (originalAbilityId != (u16)Unit_GetProperty(unit, 0x29)) {
            if (ItemData_IsCategoryOneExceptTypeTwentySix(replacementItemId) != 0) {
                if (ItemData_GetRecord(replacementItemId)->flags.bits.flag00 != 0) {
                    i = 0;
                    goto c2;
                b2:
                    if (i != slotIndex) {
                        if (ItemData_IsCategoryOneTypeTwentySix(unit->equippedItemIds[i]) != 0) {
                            Unit_ClearEquipmentSlot(unit, i & 0xff, updateEquippedCount);
                            affectedSlots |= 1 << i;
                        }
                    }
                    i++;
                c2:
                    if (i < 5) goto b2;
                }
            }
        }
    }
    return affectedSlots;
}
