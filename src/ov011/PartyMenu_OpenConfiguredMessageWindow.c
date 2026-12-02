#include "party_menu.h"

extern s32 HelpWindow_IsReady(void);
extern void HelpWindow_RequestClose(void);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_SetMode(s32);
extern s32 PartyMenu_CreateMessageWindow(s32, s32, s32, u8, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);

void PartyMenu_OpenConfiguredMessageWindow(PartyMenuListWindow *self) {
    if (HelpWindow_IsReady() != 0) {
        HelpWindow_RequestClose();
        self->hitTestHoldState = 6;
    }
    MapCursor_SetSuspended(1);
    MapCursor_SetMode(4);
    self->flags.plainMessagePending = 1;
    self->flags.messageWindowFlags = 4;
    self->messageWindowId = PartyMenu_CreateMessageWindow(self->messageId, 0, 0, self->flags.messageWindowFlags, 0);
    UiObj_SetHitTestEnabled(self->listChild, 0);
}
