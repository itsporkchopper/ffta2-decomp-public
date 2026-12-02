#include "party_menu.h"

extern void UiObj_SetHitTestEnabled(void *, s32);
extern void UiObj_HideTree(void *);

void PartyMenu_BeginLinkedWindowHide(PartyMenuListWindow *self) {
    s32 i;
    UiObj_SetHitTestEnabled(self->listChild, 0);
    self->hitTestHoldState = 0;
    UiObj_HideTree(self);
    i = 0;
    goto cond;
body:
    if (self->linkedWindows[i] != 0) {
        UiObj_HideTree(self->linkedWindows[i]);
    }
    i++;
cond:
    if (i < 2) goto body;
}
