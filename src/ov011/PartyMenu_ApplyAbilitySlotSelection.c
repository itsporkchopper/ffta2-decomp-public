#include "unit.h"
#include "ui_object.h"

typedef struct {
    u8 pad0[4];
    u16 abilityId;
} PartyMenuAbilityEntryAccess;

typedef struct {
    u8 pad0[0x208];
    s32 abilityListMode;
    u8 pad20c[0x218 - 0x20c];
    u8 *rowStorage;
} PartyMenuAbilityWindowAccess;

typedef struct {
    u32 w0;
    u32 w4;
    s32 rowIndex;
} PartyMenuAbilitySelectionEvent;

extern Unit *PartyMenu_GetSelectedEntry(PartyMenuAbilityWindowAccess *);
extern s32 Unit_GetProperty(void *, s32);
extern s32 Unit_ClearEquipmentAbility(Unit *unit, s32 proposedAbilityId);
extern s32 PartyMenu_GetEntryMode(void);
extern void *UiElement_FindById(void *, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern void UiText_SetString(void *, u32, s32);
extern void ItemInfo_RequestRefresh(void);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuAbilityWindowAccess *);

void PartyMenu_ApplyAbilitySlotSelection(PartyMenuAbilityWindowAccess *self, PartyMenuAbilitySelectionEvent *selectionEvent) {
    Unit *unit = PartyMenu_GetSelectedEntry(self);
    PartyMenuAbilityEntryAccess *abilityEntry = (PartyMenuAbilityEntryAccess *)(self->rowStorage + 0x84 + selectionEvent->rowIndex * 12);
    u16 equippedAbilityId = 0;
    void *labelElement;
    switch (self->abilityListMode) {
    case 0x63:
        unit->equippedRAbilityId = abilityEntry->abilityId;
        equippedAbilityId = Unit_GetProperty(unit, 0x28);
        break;
    case 0x64:
        Unit_ClearEquipmentAbility(unit, abilityEntry->abilityId);
        unit->equippedPAbilityId = abilityEntry->abilityId;
        equippedAbilityId = Unit_GetProperty(unit, 0x29);
        break;
    }
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6 || PartyMenu_GetEntryMode() == 1 || PartyMenu_GetEntryMode() == 2) {
        labelElement = UiElement_FindById(&((UiObj *)self)->elementStorage, 0x15);
    } else {
        labelElement = UiElement_FindById(&((UiObj *)self)->elementStorage, 0x10);
    }
    UiText_SetString(labelElement, Msg_GetString(equippedAbilityId + 0xbb8, 0, 0), 0);
    ItemInfo_RequestRefresh();
    Sound_PlayMenuHenseiEffect(0);
    PartyMenu_BeginLinkedWindowHide(self);
}
