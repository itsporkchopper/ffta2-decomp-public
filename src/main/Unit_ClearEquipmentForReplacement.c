#include "types.h"
extern u32 Unit_GetProperty(void *o, u32 i);
extern u32 Unit_ClearEquipmentSlot(void *o, u32 idx, s32 flag);
extern s32 func_020f002c(u32 id);
extern s32 func_020f180c(u32 id);
typedef struct { u8 pad[0x24]; u8 f : 1; } ItemEquipmentFlagView;
extern ItemEquipmentFlagView *ItemData_GetRecord(u32 x);
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u32 Unit_ClearEquipmentForReplacement(u8 *unit, u32 slotIndex, u32 replacementItemId, s32 updateEquippedCount)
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
            if (func_020f002c(replacementItemId) != 0) {
                i = 0;
                goto c1;
            b1:
                if (i != slotIndex) {
                    if (func_020f002c(*(u16 *)(unit + i * 2 + 0x44)) != 0) {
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
            if (func_020f002c(replacementItemId) != 0) {
                if (ItemData_GetRecord(replacementItemId)->f != 0) {
                    i = 0;
                    goto c2;
                b2:
                    if (i != slotIndex) {
                        if (func_020f180c(*(u16 *)(unit + i * 2 + 0x44)) != 0) {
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
