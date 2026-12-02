#include "types.h"
#include "ui_list.h"

typedef struct {
    u8 pad0[0x6c];
    u32 **selectedEntry;
    u8 pad70[0x5ec - 0x70];
    u16 viewCode;
    u8 pad5ee[0x5f4 - 0x5ee];
    s32 viewArgument0;
    s32 viewArgument1;
    s32 viewArgument2;
    u16 nextViewCode;
} PartyMenuEquipmentContextAccess;

typedef struct {
    u8 pad0[0x8c];
    u16 itemId;
    u8 pad8e[0x90 - 0x8e];
    s32 dimmed : 1;
    u8 pad94[0x94 - 0x94];
} PartyMenuEquipmentSlotRowView;


typedef struct {
    u8 pad0[0x7c];
    UiList *listChild;
    u8 pad80[0x84 - 0x80];
    PartyMenuEquipmentContextAccess *context;
    u8 pad88[0x212 - 0x88];
    u16 messageId;
    u8 pad214[0x218 - 0x214];
    PartyMenuEquipmentSlotRowView *rows;
    u32 windowFlags;
} PartyMenuEquipmentSlotWindowAccess;

extern s32 PartyMenu_CanOpenEquipmentSelection(PartyMenuEquipmentSlotWindowAccess *);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuEquipmentSlotWindowAccess *);
extern void HelpWindow_RequestClose(void);
extern void UiWindow_HideSharedMessageWindow(s32);
extern void *Unit_GetProperty(u32 *, s32);
extern void Text_SetPrimaryArgument(void *);
extern void *PartyMenu_GetSelectedEntry(PartyMenuEquipmentSlotWindowAccess *);
extern u32 ItemMenu_CountEquipmentCandidates(void *, s32);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void UiWindow_RequestComparisonNumberClose(void);

s32 PartyMenu_ProcessEquipmentSlotSelection(PartyMenuEquipmentSlotWindowAccess *self, u32 *selectionEvent) {
    s32 slotIndex = selectionEvent[2];
    PartyMenuEquipmentSlotRowView *row = &self->rows[slotIndex];
    self->context->viewArgument0 = slotIndex;
    switch (self->context->viewCode) {
    case 3:
        if (selectionEvent[2] == 5) {
            if (self->listChild != 0) {
                self->listChild->confirmNonzeroResultSoundId = 0xb;
            }
            self->messageId = 0xcba0;
            return -1;
        }
        if (PartyMenu_CanOpenEquipmentSelection(self) == 0) {
            return 1;
        }
        if (self->listChild != 0) {
            self->listChild->confirmSoundId = 1;
        }
        self->context->viewArgument1 = 0;
        self->context->nextViewCode = 0xe;
        self->windowFlags &= ~0x200;
        HelpWindow_RequestClose();
        PartyMenu_BeginLinkedWindowHide(self);
        UiWindow_HideSharedMessageWindow(0);
        return 0;
    case 2:
        if (row->itemId == 0) {
            break;
        }
        self->context->viewArgument1 = row->itemId;
        self->context->viewArgument2 = -1;
        self->context->nextViewCode = 0xd;
        self->windowFlags &= ~0x400;
        PartyMenu_BeginLinkedWindowHide(self);
        UiWindow_HideSharedMessageWindow(0);
        return 0;
    case 0x14:
        if (self->listChild != 0) {
            self->listChild->confirmSoundId = 1;
        }
        if (self->listChild != 0) {
            self->listChild->confirmNonzeroResultSoundId = 0xa;
        }
        slotIndex = selectionEvent[2];
        if (slotIndex == 5) {
            if (!row->dimmed) {
                Text_SetPrimaryArgument(Unit_GetProperty(*self->context->selectedEntry, 9));
                if (self->listChild != 0) {
                    self->listChild->confirmNonzeroResultSoundId = 0xb;
                }
                self->messageId = 0xcb74;
                return -1;
            }
            return 1;
        }
        if (ItemMenu_CountEquipmentCandidates(PartyMenu_GetSelectedEntry(self), (u8)slotIndex) < 1) {
            return 1;
        }
        self->context->viewArgument1 = 0;
        self->context->nextViewCode = 0x15;
        self->windowFlags &= ~0x200;
        HelpWindow_RequestClose();
        UiWindow_RequestDefaultNumericWindowClose();
        UiWindow_RequestComparisonNumberClose();
        PartyMenu_BeginLinkedWindowHide(self);
        UiWindow_HideSharedMessageWindow(0);
        return 0;
    }
    return 1;
}
