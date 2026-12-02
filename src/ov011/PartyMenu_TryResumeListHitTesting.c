#include "party_menu.h"

extern void UiObj_SetHitTestEnabled(void *, s32);

void PartyMenu_TryResumeListHitTesting(PartyMenuListWindow *self) {
    self->hitTestHoldState = self->selectionEventResult;
    if (self->listChild == 0) {
        return;
    }
    if (self->hitTestHoldState != 0) {
        return;
    }
    UiObj_SetHitTestEnabled(self->listChild, 1);
}
