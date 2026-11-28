#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u8 templateId, unitType, secondaryAbilityGroupId, growthAdvanceCount;
    u16 equippedRAbilityId, equippedPAbilityId, nameMessageId, labelMessageIdOverride, helpContentKeyOverride, flags;
    u8 pad[12];
} UnitReinitConfigView;

extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void MI_CpuCopy8(s32 source, void *destination, s32 byteCount);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void Unit_ClearEquipmentSlots(s32 unit);
extern void Unit_InitRecord(s32 unit, UnitReinitConfigView *config);
extern void Unit_LearnPrimaryAbilities(s32 unit, s32 b);
extern s32 Unit_HasFixedLoadoutAbilityGroup(s32 unit);
extern s32 Unit_HasLearnedAbility(s32 unit, s32 abilityId);
extern s32 Unit_CheckEquipment(s32 unit, void *equipmentItems, u32 mask, s8 checkSlotIndex);
extern void Unit_SetEquipmentSlot(s32 unit, u8 slotIndex, u32 itemId, s32 updateEquippedCount);

void Unit_ChangeType(s32 unit, u8 newUnitType)
{
    UnitReinitConfigView config;
    u16 originalEquipment[5];
    u16 validEquipment[5];
    u16 originalRAbilityId, originalPAbilityId;
    u8 originalSecondaryAbilityGroupId;
    u16 originalNameMessageAndFlag;
    s32 equipmentSlotIndex;

    if (unit == 0) {
        return;
    }
    MI_CpuFill8(&config, 0, 0x1c);
    originalRAbilityId = Unit_GetProperty(unit, 0x28);
    originalPAbilityId = Unit_GetProperty(unit, 0x29);
    originalSecondaryAbilityGroupId = Unit_GetProperty(unit, 0xb);
    MI_CpuCopy8(Unit_GetProperty(unit, 0x25), originalEquipment, 10);
    Unit_ClearEquipmentSlots(unit);
    config.templateId = Unit_GetProperty(unit, 4);
    config.secondaryAbilityGroupId = 0;
    config.growthAdvanceCount = 0;
    config.equippedRAbilityId = 0;
    config.equippedPAbilityId = 0;
    config.unitType = newUnitType;
    originalNameMessageAndFlag = *(u16 *)(unit + 0xc);
    config.nameMessageId = Unit_GetProperty(unit, 9);
    config.labelMessageIdOverride = 0;
    config.helpContentKeyOverride = 0;
    config.flags = Unit_GetProperty(unit, 8) | 0x8000;
    Unit_InitRecord(unit, &config);
    Unit_LearnPrimaryAbilities(unit, 0);
    if ((originalNameMessageAndFlag & 0x8000) == 0) {
        *(u16 *)(unit + 0xc) &= ~0x8000;
    }
    if (originalSecondaryAbilityGroupId != (u8)Unit_GetProperty(unit, 0xa)) {
        if (Unit_HasFixedLoadoutAbilityGroup(unit) != 0) {
            if (originalSecondaryAbilityGroupId != 0x56) {
                *(u8 *)(unit + 0xf) = originalSecondaryAbilityGroupId;
            }
        } else {
            *(u8 *)(unit + 0xf) = originalSecondaryAbilityGroupId;
        }
    }
    if (originalRAbilityId != 0) {
        if (Unit_HasLearnedAbility(unit, originalRAbilityId) != 0) {
            *(u16 *)(unit + 0x4e) = originalRAbilityId;
        }
    }
    if (originalPAbilityId != 0) {
        if (Unit_HasLearnedAbility(unit, originalPAbilityId) != 0) {
            *(u16 *)(unit + 0x50) = originalPAbilityId;
        }
    }
    if (Unit_CheckEquipment(unit, originalEquipment, 0, -1) != 0) {
        MI_CpuFill8(validEquipment, 0, 10);
        equipmentSlotIndex = 0;
        goto c1;
b1:
        if (originalEquipment[equipmentSlotIndex] >= 1 && originalEquipment[equipmentSlotIndex] <= 0x19b) {
            validEquipment[equipmentSlotIndex] = originalEquipment[equipmentSlotIndex];
            if (Unit_CheckEquipment(unit, validEquipment, 0, equipmentSlotIndex) != 0) {
                validEquipment[equipmentSlotIndex] = 0;
            }
        }
        equipmentSlotIndex++;
c1:
        if (equipmentSlotIndex < 5) goto b1;
        MI_CpuCopy8((s32)validEquipment, originalEquipment, 10);
    }
    equipmentSlotIndex = 0;
    goto c2;
b2:
    if (originalEquipment[equipmentSlotIndex] >= 1 && originalEquipment[equipmentSlotIndex] <= 0x19b) {
        Unit_SetEquipmentSlot(unit, equipmentSlotIndex, originalEquipment[equipmentSlotIndex], 1);
    }
    equipmentSlotIndex++;
c2:
    if (equipmentSlotIndex < 5) goto b2;
}
