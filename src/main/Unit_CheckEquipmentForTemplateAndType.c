#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_lifetimes off
#include "types.h"
typedef struct {
    u16 itemClassId;
    u8 p2[4];
    u8 equipmentCategory;
    u8 p7[0x1d];
    u8 b24_0 : 1;
    u8 b24_1 : 1;
    u8 b24_2 : 1;
    u8 b24_3 : 1;
    u8 b24_4 : 4;
    u8 b25_0 : 5;
    u8 usesClassPermissionOverride : 1;
    u8 b25_6 : 2;
} EquipmentCompatibilityItemPrefixView;
extern void MI_CpuFill8(void *, u32, u32);
extern void Unit_BuildEquipmentClassPermissionBits(u32, u32, void *);
extern EquipmentCompatibilityItemPrefixView *ItemData_GetRecord(u32);
extern u32 BitArray_Test(void *, u32);
u32 Unit_CheckEquipmentForTemplateAndType(u32 templateId, u32 unitType, u32 classPermissionOverride, u32 equippedPAbilityId, u16 *equipmentItems, u32 checkMask, s8 checkSlotIndex)
{
    u32 v;
    u32 checkFlags = 1;
    s32 equipmentIndex;
    u16 orderedEquipmentItems[5];
    u32 classPermissionBits[2];
    u8 equipmentCategoryState[7];
    MI_CpuFill8(equipmentCategoryState, 0, 7);
    equipmentIndex = 0;
    if (checkSlotIndex >= 0) {
        goto c1;
b1:
        orderedEquipmentItems[equipmentIndex] = equipmentItems[equipmentIndex];
        if (checkMask & (1 << equipmentIndex)) orderedEquipmentItems[equipmentIndex] |= 0x8000;
        equipmentIndex++;
c1:
        if (equipmentIndex < 5) goto b1;
        checkMask = 0;
        equipmentIndex = checkMask;
        {
            s32 sourceEquipmentIndex = checkMask;
top:
            if (sourceEquipmentIndex == 5) goto out1;
            if (sourceEquipmentIndex == checkSlotIndex) {
                v = orderedEquipmentItems[sourceEquipmentIndex];
                sourceEquipmentIndex++;
                goto top;
            }
            orderedEquipmentItems[equipmentIndex] = orderedEquipmentItems[sourceEquipmentIndex];
            equipmentIndex++;
            sourceEquipmentIndex++;
            goto top;
        }
out1:
        orderedEquipmentItems[4] = v;
        equipmentIndex = 0;
        goto c3;
b3:
        if (orderedEquipmentItems[equipmentIndex] & 0x8000) {
            checkMask |= 1 << equipmentIndex;
            orderedEquipmentItems[equipmentIndex] &= ~0x8000;
        }
        equipmentIndex++;
c3:
        if (equipmentIndex < 5) goto b3;
    } else {
        goto c2;
b2:
        orderedEquipmentItems[equipmentIndex] = equipmentItems[equipmentIndex];
        equipmentIndex++;
c2:
        if (equipmentIndex < 5) goto b2;
    }
    Unit_BuildEquipmentClassPermissionBits(templateId, unitType, classPermissionBits);
    equipmentIndex = 0;
    goto c4;
b4:
    v = orderedEquipmentItems[equipmentIndex];
    if (v == 0) goto n4;
    if (checkMask & (1 << equipmentIndex)) checkFlags |= 2; else checkFlags &= ~2;
    if (v < 1 || v > 0x19b) goto n4;
    {
        EquipmentCompatibilityItemPrefixView *itemRecord;
        u32 classPermissionAllowed;
        v = (u32)ItemData_GetRecord(v);
        itemRecord = (EquipmentCompatibilityItemPrefixView *)v;
        classPermissionAllowed = BitArray_Test(classPermissionBits, itemRecord->itemClassId);
        if (itemRecord->usesClassPermissionOverride) classPermissionAllowed = classPermissionOverride;
        if (classPermissionAllowed == 0) {
            switch (itemRecord->itemClassId) {
            case 0x1a:
                if (equippedPAbilityId == 0x363) classPermissionAllowed = 1;
                break;
            case 0x1c:
                if (equippedPAbilityId == 0x373) classPermissionAllowed = 1;
                break;
            case 0x1b:
            case 0x1e:
                if (equippedPAbilityId == 0x374) classPermissionAllowed = 1;
                break;
            }
        }
        if (classPermissionAllowed == 0) return checkFlags | 4;
        switch (itemRecord->equipmentCategory) {
        case 1: {
            s32 capacityCost;
            s32 categoryOneState = equipmentCategoryState[1];
            u32 s;
            s32 capacityUsed = categoryOneState & 0x1f;
            if (capacityUsed > 2) return checkFlags | 0x100;
            s = itemRecord->b24_0;
            capacityCost = 1;
            if (s) capacityCost = 2;
            if (equippedPAbilityId != 0x35c && itemRecord->itemClassId != 0x1a) {
                if (categoryOneState & 0x40) return checkFlags | 0x1000;
            }
            if (equippedPAbilityId == 0x35a) {
                if (!itemRecord->b24_3) {
                    if (s) return checkFlags | 0x2000;
                }
                capacityCost = 1;
            }
            if (equippedPAbilityId == 0x35b) {
                if (!itemRecord->b24_2 && s == 0) return checkFlags | 0x4000;
                capacityCost = 2;
            }
            if (equippedPAbilityId == 0x35c) {
                if (capacityUsed >= 1 && itemRecord->itemClassId != 0x1a && (categoryOneState & 0x40)) {
                    if (!(categoryOneState & 0x20) || !itemRecord->b24_1) return checkFlags | 0x8000;
                }
                if (itemRecord->b24_1) equipmentCategoryState[1] |= 0x20;
            }
            if (itemRecord->itemClassId == 0x1a) equipmentCategoryState[1] |= 0x80;
            else equipmentCategoryState[1] |= 0x40;
            equipmentCategoryState[1] += capacityCost;
            capacityUsed = equipmentCategoryState[1] & 0x1f;
            if (capacityUsed > 2) {
                if (capacityUsed - capacityCost <= 1) checkFlags |= 0x200;
                return checkFlags | 0x100;
            }
            break;
        }
        case 2:
        case 3:
        case 4:
        case 5:
            if (equipmentCategoryState[itemRecord->equipmentCategory] != 0) return checkFlags | 0x100;
            equipmentCategoryState[itemRecord->equipmentCategory]++;
            break;
        case 6:
            equipmentCategoryState[6]++;
            break;
        default:
            break;
        }
    }
n4:
    equipmentIndex++;
c4:
    if (equipmentIndex < 5) goto b4;
    return 0;
}
