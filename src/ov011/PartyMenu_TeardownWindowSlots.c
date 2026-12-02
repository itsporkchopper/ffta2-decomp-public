#include "party_menu.h"

extern void UiObj_RequestDestroy(void *);
extern void UiObj_Destroy(void *);

void PartyMenu_TeardownWindowSlots(PartyMenuContext *self) {
    s32 i = 0;
    goto cond;
body:
    if (self->slotWindows[i] != 0) {
        if (i == 15) {
            UiObj_RequestDestroy(self->slotWindows[i]);
        } else {
            UiObj_Destroy(self->slotWindows[i]);
        }
    }
    i++;
cond:
    if (i < 16) goto body;
}
