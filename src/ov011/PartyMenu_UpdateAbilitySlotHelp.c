#include "ui_object.h"

typedef struct {
    u8 pad0[0x620];
    s32 f0 : 1;
} PartyMenuAbilitySlotContextView;

typedef struct {
    u8 pad0[4];
    u16 abilityId;
} PartyMenuAbilitySlotRowView;


typedef struct {
    u8 pad0[0x84];
    PartyMenuAbilitySlotContextView *context;
    u8 pad88[0x1fc - 0x88];
    s8 helpWindowResult;
    u8 pad1fd[0x218 - 0x1fd];
    u8 *rowStorage;
} PartyMenuAbilitySlotWindowView;

typedef struct {
    u32 w0;
    u32 controlEventId;
    s32 rowIndex;
} PartyMenuAbilitySlotControlMessage;

extern s32 HelpWindow_IsClosed(void);
extern u8 PartyMenu_ProcessHelpWindowRequest(PartyMenuAbilitySlotContextView *, s32, u32, s32, s32);
extern s32 PartyMenu_GetEntryMode(void);
extern UiElement *UiElement_FindById(void *, s32);

s32 PartyMenu_UpdateAbilitySlotHelp(PartyMenuAbilitySlotWindowView *self, PartyMenuAbilitySlotControlMessage *arg) {
    PartyMenuAbilitySlotRowView *abilityRow = (PartyMenuAbilitySlotRowView *)(self->rowStorage + 0x84 + arg->rowIndex * 12);
    s32 toggleRequested = 1;
    if (arg->controlEventId != 0x8003) {
        toggleRequested = 0;
    }
    if (self->context->f0) {
        if (HelpWindow_IsClosed() != 0) {
            toggleRequested = 1;
        }
    }
    self->helpWindowResult = PartyMenu_ProcessHelpWindowRequest(self->context, 0xf, abilityRow->abilityId, toggleRequested, 0);
    if (PartyMenu_GetEntryMode() == 3) {
        UiElement *a = UiElement_FindById(&((UiObj *)self)->elementStorage, 0x15);
        UiElement *b = UiElement_FindById(&((UiObj *)self)->elementStorage, 0x14);
        UiElement *c = UiElement_FindById(&((UiObj *)self)->elementStorage, 0x13);
        if (self->helpWindowResult == 3) {
            a->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
            b->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
            c->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        } else {
            a->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
            b->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
            c->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        }
    }
    return self->helpWindowResult;
}
