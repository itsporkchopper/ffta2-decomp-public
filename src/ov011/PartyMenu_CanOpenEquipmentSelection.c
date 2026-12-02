#include "save_data.h"

typedef struct {
    u8 pad0[0x5f4];
    u32 equipmentSlotIndex;
} PartyMenuEquipmentSlotStateView;

typedef struct {
    u8 pad0[0x84];
    PartyMenuEquipmentSlotStateView *q;
} PartyMenuEquipmentSelectionWindowView;

extern s32 Inventory_HasOwnedEquipment(void);
extern SaveMenuOptionFlags *SaveData_GetMenuOptionFlags(void);
extern void *PartyMenu_GetSelectedEntry(PartyMenuEquipmentSelectionWindowView *);
extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Inventory_CountOwnedConsumableEntries(void);
extern s32 Inventory_GetOwnedEntryByOrdinal(s32);
extern void Unit_CheckEquipmentCandidate(void *, s32, u32, s32 *);

s32 PartyMenu_CanOpenEquipmentSelection(PartyMenuEquipmentSelectionWindowView *self) {
    void *selectedUnit;
    s32 i;
    s32 ownedEntryCount;
    s32 compatibilityResult;
    s32 equipmentEntryCount;
    if (Inventory_HasOwnedEquipment() == 0) {
        return 0;
    }
    if (!SaveData_GetMenuOptionFlags()->hideDisallowedEquipmentCandidates) {
        return 1;
    }
    selectedUnit = PartyMenu_GetSelectedEntry(self);
    if (selectedUnit == 0) {
        return 0;
    }
    equipmentEntryCount = Inventory_CountOwnedEquipmentEntries();
    ownedEntryCount = equipmentEntryCount + Inventory_CountOwnedConsumableEntries();
    i = 0;
    goto cond;
body:
    Unit_CheckEquipmentCandidate(selectedUnit, Inventory_GetOwnedEntryByOrdinal(i), (u8)self->q->equipmentSlotIndex, &compatibilityResult);
    if (compatibilityResult != 0) {
        return 1;
    }
    i++;
cond:
    if (i < ownedEntryCount) goto body;
    return 0;
}
