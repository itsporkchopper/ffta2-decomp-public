#include "party_menu.h"

typedef struct {
    void *unit;
    u8 pad4[0x70 - 4];
} PartyMenuEntryAccess;

extern void MenuUnitSprite_ReleaseEntryAnimation(PartyMenuEntryAccess *);
extern void PartyMenu_SelectUnitEntry(PartyMenuContext *, struct PartyMenuUnitEntry *);
extern void Unit_ClearEquipmentSlots(void *);
extern void Unit_ClearRecord(void *);

void PartyMenu_RemoveSelectedUnitEntryAndClearRecord(PartyMenuContext *self) {
    PartyMenuEntryAccess removedEntryCopy;
    PartyMenuEntryAccess *selectedEntry = (PartyMenuEntryAccess *)self->selectedEntry;
    s32 entryIndex;
    s32 i;
    entryIndex = 0;
    removedEntryCopy = *selectedEntry;
    i = 0;
    goto c1;
b1:
    if (selectedEntry->unit == ((PartyMenuEntryAccess *)self->entries[i])->unit) {
        entryIndex = i;
        MenuUnitSprite_ReleaseEntryAnimation(selectedEntry);
        ((PartyMenuEntryAccess *)self->selectedEntry)->unit = 0;
        self->entries[i] = 0;
        goto d1;
    }
    i++;
c1:
    if (i < ((volatile PartyMenuContext *)self)->entryCount) goto b1;
d1:
    i = 0;
    goto c2;
b2:
    if (self->entries[i] == 0) {
        self->entries[i] = self->entries[i + 1];
        self->entries[i + 1] = 0;
    }
    i++;
c2:
    if (i < self->entryCount - 1) goto b2;
    goto c3;
b3:
    if (--entryIndex == 0) goto d3;
c3:
    if (self->entries[entryIndex] == 0) goto b3;
d3:
    self->entryCount = ((volatile PartyMenuContext *)self)->entryCount - 1;
    PartyMenu_SelectUnitEntry(self, self->entries[entryIndex]);
    Unit_ClearEquipmentSlots(removedEntryCopy.unit);
    Unit_ClearRecord(removedEntryCopy.unit);
}
