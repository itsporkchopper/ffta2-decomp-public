#include "types.h"
#include "ui_list.h"

typedef struct {
    u8 pad0[0x5ec];
    u16 viewCode;
    u8 pad5ee[0x5f4 - 0x5ee];
    s32 selectedIndex;
    s32 viewArgument1;
    u8 pad5fc[0x600 - 0x5fc];
    u16 returnViewCode;
} PartyMenuContextView;

typedef struct {
    u8 pad0[0x8c];
    u16 abilityOrGroupId;
    u16 abilityCategory;
    u8 pad90[0x94 - 0x90];
} PartyMenuAbilityCategoryEntryView;


typedef struct {
    u8 pad0[0x7c];
    UiList *listState;
    u8 pad80[0x84 - 0x80];
    PartyMenuContextView *context;
    u8 pad88[0x212 - 0x88];
    u16 messageId;
    u8 pad214[0x218 - 0x214];
    PartyMenuAbilityCategoryEntryView *rowStorage;
    u32 fl;
} PartyMenuAbilityCategoryWindowView;

extern void *PartyMenu_GetSelectedEntry(PartyMenuAbilityCategoryWindowView *);
extern u32 Unit_GetProperty(void *, s32);
extern s32 SaveData_GetFlag(s32);
extern void SaveData_SetFlag(s32, s32);
extern void PartyMenu_OpenConfiguredMessageWindow(PartyMenuAbilityCategoryWindowView *);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuAbilityCategoryWindowView *);
extern void UiWindow_HideSharedMessageWindow(s32);

s32 PartyMenu_ProcessAbilityCategorySelection(PartyMenuAbilityCategoryWindowView *self) {
    PartyMenuAbilityCategoryEntryView *row;
    s32 selectedIndex;
    if (self->listState == 0) {
        selectedIndex = 0;
    } else {
        selectedIndex = self->listState->scrollColumn + self->listState->cursorColumn + self->listState->columnCount * (self->listState->scrollRow + self->listState->cursorRow);
    }
    row = &self->rowStorage[selectedIndex];
    if (self->listState == 0) {
        selectedIndex = 0;
    } else {
        selectedIndex = self->listState->scrollColumn + self->listState->cursorColumn + self->listState->columnCount * (self->listState->scrollRow + self->listState->cursorRow);
    }
    self->context->selectedIndex = selectedIndex;
    if (self->context->viewCode == 5) {
        switch (row->abilityCategory) {
        case 0x61:
            self->context->viewArgument1 = Unit_GetProperty(PartyMenu_GetSelectedEntry(self), 0xb);
            self->context->returnViewCode = 0x11;
            self->fl &= ~0x200;
            self->fl &= ~0x400;
            if (SaveData_GetFlag(0x47) == 0) {
                SaveData_SetFlag(0x47, 1);
                self->messageId = 0xcb80;
                PartyMenu_OpenConfiguredMessageWindow(self);
                return 0;
            }
            PartyMenu_BeginLinkedWindowHide(self);
            UiWindow_HideSharedMessageWindow(0);
            return 0;
        case 0x63:
            self->context->viewArgument1 = row->abilityCategory;
            self->context->returnViewCode = 0x10;
            self->fl &= ~0x400;
            if (SaveData_GetFlag(0x48) == 0) {
                SaveData_SetFlag(0x48, 1);
                self->messageId = 0xcb81;
                PartyMenu_OpenConfiguredMessageWindow(self);
                return 0;
            }
            PartyMenu_BeginLinkedWindowHide(self);
            UiWindow_HideSharedMessageWindow(0);
            return 0;
        case 0x64:
            self->context->viewArgument1 = row->abilityCategory;
            self->context->returnViewCode = 0x10;
            self->fl &= ~0x400;
            if (SaveData_GetFlag(0x49) == 0) {
                SaveData_SetFlag(0x49, 1);
                self->messageId = 0xcb82;
                PartyMenu_OpenConfiguredMessageWindow(self);
                return 0;
            }
            PartyMenu_BeginLinkedWindowHide(self);
            UiWindow_HideSharedMessageWindow(0);
            return 0;
        default:
            return 1;
        }
    }
    if (row->abilityOrGroupId == 0) {
        if (row->abilityCategory != 0x63 && row->abilityCategory != 0x64) {
            goto ret1;
        }
    }
    self->context->viewArgument1 = row->abilityCategory;
    self->context->returnViewCode = 0xf;
    self->fl &= ~0x400;
    PartyMenu_BeginLinkedWindowHide(self);
    UiWindow_HideSharedMessageWindow(0);
    return 0;
ret1:
    return 1;
}
