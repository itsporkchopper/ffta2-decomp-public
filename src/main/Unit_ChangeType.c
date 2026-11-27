#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u8 templateId, unitType, b2, b3;
    u16 h4, h6, nameMessageId, ha, hc, flags;
    u8 pad[12];
} UnitReinitConfigView;

extern s32 Unit_GetProperty(s32 o, s32 n);
extern void MI_CpuCopy8(s32 src, void *dst, s32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Unit_ClearEquipmentSlots(s32 a);
extern void Unit_InitRecord(s32 a, UnitReinitConfigView *s);
extern void Unit_LearnPrimaryAbilities(s32 a, s32 b);
extern s32 Unit_HasFixedLoadoutAbilityGroup(s32 a);
extern s32 Unit_HasLearnedAbility(s32 a, s32 b);
extern s32 Unit_CheckEquipment(s32 a, void *buf, u32 mask, s8 idx);
extern void Unit_SetEquipmentSlot(s32 a, u8 i, u32 v, s32 one);

void Unit_ChangeType(s32 unit, u8 newUnitType)
{
    UnitReinitConfigView config;
    u16 originalEquipment[5];
    u16 validEquipment[5];
    u16 x28, x29;
    u8 c;
    u16 originalNameMessageAndFlag;
    s32 i;

    if (unit == 0) {
        return;
    }
    MI_CpuFill8(&config, 0, 0x1c);
    x28 = Unit_GetProperty(unit, 0x28);
    x29 = Unit_GetProperty(unit, 0x29);
    c = Unit_GetProperty(unit, 0xb);
    MI_CpuCopy8(Unit_GetProperty(unit, 0x25), originalEquipment, 10);
    Unit_ClearEquipmentSlots(unit);
    config.templateId = Unit_GetProperty(unit, 4);
    config.b2 = 0;
    config.b3 = 0;
    config.h4 = 0;
    config.h6 = 0;
    config.unitType = newUnitType;
    originalNameMessageAndFlag = *(u16 *)(unit + 0xc);
    config.nameMessageId = Unit_GetProperty(unit, 9);
    config.ha = 0;
    config.hc = 0;
    config.flags = Unit_GetProperty(unit, 8) | 0x8000;
    Unit_InitRecord(unit, &config);
    Unit_LearnPrimaryAbilities(unit, 0);
    if ((originalNameMessageAndFlag & 0x8000) == 0) {
        *(u16 *)(unit + 0xc) &= ~0x8000;
    }
    if (c != (u8)Unit_GetProperty(unit, 0xa)) {
        if (Unit_HasFixedLoadoutAbilityGroup(unit) != 0) {
            if (c != 0x56) {
                *(u8 *)(unit + 0xf) = c;
            }
        } else {
            *(u8 *)(unit + 0xf) = c;
        }
    }
    if (x28 != 0) {
        if (Unit_HasLearnedAbility(unit, x28) != 0) {
            *(u16 *)(unit + 0x4e) = x28;
        }
    }
    if (x29 != 0) {
        if (Unit_HasLearnedAbility(unit, x29) != 0) {
            *(u16 *)(unit + 0x50) = x29;
        }
    }
    if (Unit_CheckEquipment(unit, originalEquipment, 0, -1) != 0) {
        MI_CpuFill8(validEquipment, 0, 10);
        i = 0;
        goto c1;
b1:
        if (originalEquipment[i] >= 1 && originalEquipment[i] <= 0x19b) {
            validEquipment[i] = originalEquipment[i];
            if (Unit_CheckEquipment(unit, validEquipment, 0, i) != 0) {
                validEquipment[i] = 0;
            }
        }
        i++;
c1:
        if (i < 5) goto b1;
        MI_CpuCopy8((s32)validEquipment, originalEquipment, 10);
    }
    i = 0;
    goto c2;
b2:
    if (originalEquipment[i] >= 1 && originalEquipment[i] <= 0x19b) {
        Unit_SetEquipmentSlot(unit, i, originalEquipment[i], 1);
    }
    i++;
c2:
    if (i < 5) goto b2;
}
