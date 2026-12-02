#include "party_menu.h"

void *PartyMenu_GetSelectedEntry(PartyMenuListWindow *self) {
    PartyMenuContext *context = self->context;
    if (context->selectedEntry != 0) {
        return *(void **)context->selectedEntry;
    }
    return 0;
}
