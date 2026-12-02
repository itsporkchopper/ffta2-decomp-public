#include "types.h"
#include "ui_list.h"


typedef struct {
    u8 pad0[0x5ec];
    u16 viewCode;
} PartyMenuAbilityContextAccess;

typedef struct {
    u32 w0;
    u16 abilityId;
    u16 h6;
    s32 pad8 : 17;
    s32 f17 : 1;
} PartyMenuAbilityEntryAccess;

typedef struct {
    u8 pad0[0x7c];
    UiList *listChild;
    u8 pad80[4];
    PartyMenuAbilityContextAccess *context;
    u8 pad88[0x208 - 0x88];
    s32 abilityListMode;
    u8 pad20c[6];
    u16 messageId;
    u8 pad214[0x218 - 0x214];
    u8 *rowStorage;
} PartyMenuAbilityWindowAccess;

typedef struct {
    u32 w0;
    u32 w4;
    s32 rowIndex;
} PartyMenuAbilitySelectionEvent;

extern void *PartyMenu_GetSelectedEntry(PartyMenuAbilityWindowAccess *);
extern s32 Unit_GetProperty(void *, s32);
extern s32 Unit_PreviewEquipmentAbilityChange(void *, u32);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuAbilityWindowAccess *);
extern void PartyMenu_ApplyAbilitySlotSelection(PartyMenuAbilityWindowAccess *, PartyMenuAbilitySelectionEvent *);

s32 PartyMenu_ProcessAbilitySlotSelection(PartyMenuAbilityWindowAccess *self, PartyMenuAbilitySelectionEvent *selectionEvent) {
    void *unit = PartyMenu_GetSelectedEntry(self);
    PartyMenuAbilityEntryAccess *abilityEntry = (PartyMenuAbilityEntryAccess *)(self->rowStorage + 0x84 + selectionEvent->rowIndex * 12);
    u32 abilityId;
    if (self->listChild != 0) {
        self->listChild->confirmSoundId = -1;
    }
    if (self->listChild != 0) {
        self->listChild->confirmNonzeroResultSoundId = -1;
    }
    if (self->abilityListMode == 0x65) {
        if (self->listChild != 0) {
            self->listChild->confirmNonzeroResultSoundId = 10;
        }
        return 1;
    }
    if (self->context->viewCode != 0x10) {
        if (self->listChild != 0) {
            self->listChild->confirmNonzeroResultSoundId = 10;
        }
        return 1;
    }
    if (abilityEntry->f17) {
        if (self->listChild != 0) {
            self->listChild->confirmNonzeroResultSoundId = 10;
        }
        return 1;
    }
    if (self->abilityListMode == 0x64) {
        abilityId = abilityEntry->abilityId;
        if (abilityId == (u16)Unit_GetProperty(unit, 0x29)) {
            Sound_PlayMenuHenseiEffect(0);
            PartyMenu_BeginLinkedWindowHide(self);
            return 0;
        }
        if (Unit_PreviewEquipmentAbilityChange(unit, abilityId) != 0) {
            if (self->listChild != 0) {
                self->listChild->confirmNonzeroResultSoundId = 11;
            }
            self->messageId = 0xcb26;
            return 2;
        }
    }
    PartyMenu_ApplyAbilitySlotSelection(self, selectionEvent);
    return 0;
}
