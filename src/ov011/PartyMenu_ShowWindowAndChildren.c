#include "party_menu.h"

extern void UiObj_ShowTree(void *);

void PartyMenu_ShowWindowAndChildren(PartyMenuListWindow *self) {
    s32 i;
    self->flagsWord |= 0x600;
    UiObj_ShowTree(self);
    i = 0;
    goto cond;
body:
    if (self->linkedWindows[i] != 0) {
        UiObj_ShowTree(self->linkedWindows[i]);
    }
    i++;
cond:
    if (i < 2) goto body;
}
