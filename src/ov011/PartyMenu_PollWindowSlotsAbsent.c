#include "party_menu.h"

extern s32 UiObj_TestRegistryAbsence(void *);

s32 PartyMenu_PollWindowSlotsAbsent(PartyMenuContext *self) {
    s32 i = 0;
    s32 z = i;
    goto cond;
body:
    if (self->slotWindows[i] != 0) {
        if (UiObj_TestRegistryAbsence(self->slotWindows[i]) == 0) {
            return 0;
        }
        self->slotWindows[i] = (void *)z;
    }
    i++;
cond:
    if (i < 16) goto body;
    return 1;
}
