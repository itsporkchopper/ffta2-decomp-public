#include "types.h"

extern s32 Unit_GetProperty(s32 o, s32 n);
extern void MI_CpuCopy8(s32 src, void *dst, s32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 Unit_CheckEquipment(s32 a, void *buf, u32 mask, s8 idx);

u32 Unit_PreviewEquipmentAbilityChange(s32 unit, s32 proposedAbilityId)
{
    u32 mask = 0;
    s32 i;
    u16 equipmentItems[5];
    u16 singleSlotItems[5];
    u16 previousAbilityId;
    u32 equipmentResult;
    u32 bit;

    if (unit == 0) {
        return 0;
    }
    previousAbilityId = Unit_GetProperty(unit, 0x29);
    if (proposedAbilityId == previousAbilityId) {
        return mask;
    }
    *(u16 *)(unit + 0x50) = proposedAbilityId;
    MI_CpuCopy8(Unit_GetProperty(unit, 0x25), equipmentItems, 10);
    equipmentResult = Unit_CheckEquipment(unit, equipmentItems, mask, -1);
    if (equipmentResult & 1) {
        mask |= 0x80000000;
        i = 0;
        goto cond;
body:
        if (equipmentItems[i] >= 1 && equipmentItems[i] <= 0x19b) {
            bit = 1 << i;
            equipmentResult = Unit_CheckEquipment(unit, equipmentItems, bit, i);
            if (equipmentResult & 1) {
                if (equipmentResult & 2) {
                    equipmentItems[i] = 0;
                    i = 0;
                    mask |= bit;
                } else if (equipmentResult & 4) {
                    MI_CpuFill8(singleSlotItems, 0, 10);
                    singleSlotItems[i] = equipmentItems[i];
                    equipmentResult = Unit_CheckEquipment(unit, singleSlotItems, bit, i);
                    if (equipmentResult & 2) {
                        equipmentItems[i] = 0;
                        i = 0;
                        mask |= bit;
                    }
                }
            }
        }
        i++;
cond:
        if (i < 5) goto body;
    }
    *(u16 *)(unit + 0x50) = previousAbilityId;
    return mask;
}
