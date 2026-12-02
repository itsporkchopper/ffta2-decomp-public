#include "party_menu.h"

typedef struct {
    u32 unit;
} PartyMenuUnitEntryView;

extern void ItemInfo_SetUnit(u32);

void PartyMenu_SelectUnitEntry(PartyMenuContext *self, struct PartyMenuUnitEntry *entry) {
    s32 i;
    if (entry == 0) {
        self->selectedEntry = 0;
        ItemInfo_SetUnit(0);
        return;
    }
    i = 0;
    goto cond;
body:
    if (entry == self->entries[i]) {
        self->selectedEntryIndex = i;
        self->selectedEntry = self->entries[self->selectedEntryIndex];
        ItemInfo_SetUnit(((PartyMenuUnitEntryView *)self->selectedEntry)->unit);
    }
    i++;
cond:
    if (i < self->entryCount) goto body;
}
