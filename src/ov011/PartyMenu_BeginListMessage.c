#include "party_menu.h"

extern s32 HelpWindow_IsReady(void);
extern void HelpWindow_RequestClose(void);
extern void Sound_PlayMenuEffect(s32);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_SetMode(s32);
extern s32 PartyMenu_CreateMessageWindow(s32, void *, s32, s32, s32);
extern void UiObj_SetHitTestEnabled(void *, s32);

void PartyMenu_BeginListMessage(PartyMenuListWindow *self) {
    if (HelpWindow_IsReady() != 0) {
        HelpWindow_RequestClose();
        self->hitTestHoldState = 6;
    }
    Sound_PlayMenuEffect(0xb);
    MapCursor_SetSuspended(1);
    MapCursor_SetMode(4);
    self->flagsWord |= 0x4000;
    self->messageWindowId = PartyMenu_CreateMessageWindow(self->messageId, &self->messageChoiceMode, 1, 0, 0);
    UiObj_SetHitTestEnabled(self->listChild, 0);
}
