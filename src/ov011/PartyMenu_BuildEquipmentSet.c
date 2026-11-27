#include "types.h"

typedef struct {
    u8 pad0[0x6c];
    void **selectedEntryRecord;
} PartyMenuEquipmentContextAccess;

typedef struct {
    u8 pad0[0x50];
    u16 equipmentAbilityId;
} PartyMenuEquipmentAbilityAccess;

extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern s32 Unit_GetProperty(void *, s32);
extern s32 Unit_HasLearnedAbility(void *, s32);
extern u16 PartyMenu_SelectRankedEquipmentCandidate(void *, u16 *, s32, s32, s32);

#pragma opt_lifetimes off
s32 PartyMenu_BuildEquipmentSet(PartyMenuEquipmentContextAccess *self, u16 *outEquipment) {
    PartyMenuEquipmentAbilityAccess *unit;
    s32 equipmentChanged;
    u16 savedEquipmentAbilityId;
    u16 equipmentItems[5];
    s32 i, k;

    equipmentChanged = 0;
    unit = (PartyMenuEquipmentAbilityAccess *)*self->selectedEntryRecord;
    MI_CpuFill8(outEquipment, equipmentChanged, 10);
    MI_CpuFill8(equipmentItems, equipmentChanged, 10);
    savedEquipmentAbilityId = Unit_GetProperty(unit, 0x29);
    if (savedEquipmentAbilityId != 0) {
        if (Unit_HasLearnedAbility(unit, savedEquipmentAbilityId) == 0) unit->equipmentAbilityId = 0;
    }
    equipmentItems[0] = PartyMenu_SelectRankedEquipmentCandidate(unit, equipmentItems, 0, 2, 0);
    if (equipmentItems[0] != 0) equipmentItems[1] = PartyMenu_SelectRankedEquipmentCandidate(unit, equipmentItems, 0, 2, 1);
    if (equipmentItems[1] == 0) equipmentItems[1] = PartyMenu_SelectRankedEquipmentCandidate(unit, equipmentItems, 5, 5, 1);
    equipmentItems[2] = PartyMenu_SelectRankedEquipmentCandidate(unit, equipmentItems, 3, 3, 2);
    equipmentItems[3] = PartyMenu_SelectRankedEquipmentCandidate(unit, equipmentItems, 4, 4, 3);
    k = 0; i = k;
    goto c1;
b1:
    if (equipmentItems[i] != 0) {
        outEquipment[k] = equipmentItems[i];
        k++;
    }
    i++;
c1:
    if (i < 5) goto b1;
    unit->equipmentAbilityId = savedEquipmentAbilityId;
    MI_CpuCopy8((void *)Unit_GetProperty(unit, 0x25), equipmentItems, 10);
    i = 0;
    goto c2;
b2:
    if (equipmentItems[i] != outEquipment[i]) equipmentChanged = 1;
    i++;
c2:
    if (i < 5) goto b2;
    return equipmentChanged;
}
