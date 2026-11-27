#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u8 pad0[0x44];
    u16 equipmentSlots[5];
} PartyMenuEquipmentUnitAccess;

typedef struct {
    PartyMenuEquipmentUnitAccess *unit;
    u8 pad4[0x66 - 4];
    u16 changedSlotMask;
} PartyMenuEquipmentEntryAccess;

typedef struct {
    u8 pad[0x6c];
    PartyMenuEquipmentEntryAccess *selectedEntry;
} PartyMenuEquipmentContextAccess;

typedef struct {
    u8 pad[0x7c];
    PartyMenuEquipmentContextAccess *context;
    u8 pad80[0xc];
    u32 replacementItemId : 16;
    u32 hi : 16;
    u32 equipmentSlotIndex;
    u8 b94[5];
    u8 phase;
    u8 delayCounter;
    u8 pad9b;
    s32 f0 : 1;
    s32 f1 : 1;
} PartyMenuEquipmentReplacementAccess;

extern void PartyMenu_ReleaseChangedEquipmentItem(void *, u8, s32);
extern void *Unit_GetProperty(PartyMenuEquipmentUnitAccess *, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern u32 Unit_ClearEquipmentForReplacement(PartyMenuEquipmentUnitAccess *, u8, u16, s32);
extern void Unit_SetEquipmentSlot(PartyMenuEquipmentUnitAccess *, u8, u16, s32);
extern void PartyMenu_RetainReplacementEquipmentItem(void *, u16);
extern void ItemMenu_SetEquipmentListInputEnabled(s32);
extern void ItemInfo_RequestUnitTransition(PartyMenuEquipmentUnitAccess *, s32);

void PartyMenu_ApplyEquipmentReplacement(PartyMenuEquipmentReplacementAccess *self) {
    PartyMenuEquipmentUnitAccess *unit;
    s32 i;
    u32 changedSlotMask;
    u16 equipmentItemId;
    u16 previousEquipmentSlots[5];

    unit = self->context->selectedEntry->unit;
    PartyMenu_ReleaseChangedEquipmentItem(self->context->selectedEntry, (u8)self->equipmentSlotIndex, 1);
    MI_CpuCopy8(Unit_GetProperty(unit, 0x25), previousEquipmentSlots, 10);
    changedSlotMask = Unit_ClearEquipmentForReplacement(unit, (u8)self->equipmentSlotIndex, (u16)self->replacementItemId, 0);
    if (changedSlotMask != 0) {
        i = 0;
        goto cond;
body:
        if (i != self->equipmentSlotIndex && (changedSlotMask & (1 << i))) {
            equipmentItemId = unit->equipmentSlots[i];
            unit->equipmentSlots[i] = previousEquipmentSlots[i];
            PartyMenu_ReleaseChangedEquipmentItem(self->context->selectedEntry, (u8)i, 1);
            unit->equipmentSlots[i] = equipmentItemId;
        }
        i++;
cond:
        if (i < 5) goto body;
    }
    equipmentItemId = self->replacementItemId;
    Unit_SetEquipmentSlot(unit, (u8)self->equipmentSlotIndex, equipmentItemId, 0);
    PartyMenu_RetainReplacementEquipmentItem(self->context->selectedEntry, equipmentItemId);
    self->context->selectedEntry->changedSlotMask |= (u16)changedSlotMask;
    ItemMenu_SetEquipmentListInputEnabled(0);
    self->phase = 5;
    self->delayCounter = 0x20;
    if (self->f1) {
        ItemInfo_RequestUnitTransition(unit, 0);
        self->f1 = 0;
    }
}
