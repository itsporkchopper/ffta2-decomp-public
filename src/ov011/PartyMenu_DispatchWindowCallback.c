#include "party_menu.h"

extern void UiObj_SetHitTestEnabled(void *, s32);

s32 PartyMenu_DispatchWindowCallback(PartyMenuListWindow *self, void *message) {
    if (self->selectionOrHelpCallback != 0) {
        self->hitTestHoldState = self->selectionOrHelpCallback(self, message);
    }
    if (self->hitTestHoldState != 0) {
        if (self->hitTestHoldState == 6) {
            self->context->flags.helpWindowShown = 0;
        }
        if (self->hitTestHoldState == 3) {
            self->context->flags.helpWindowShown = 1;
        }
        UiObj_SetHitTestEnabled(self->listChild, 0);
    }
    return self->hitTestHoldState;
}
