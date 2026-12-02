#include "party_menu.h"

void *PartyMenu_GetSlotObject(PartyMenuContext *self, s32 slotIndex) {
    if (slotIndex < 0) {
        slotIndex = 0;
    } else if (slotIndex > 15) {
        slotIndex = 15;
    }
    if (self->slotWindows[slotIndex] == 0) {
        return 0;
    }
    return self->slotWindows[slotIndex];
}
