#include "party_menu.h"

extern void PartyMenu_RestoreEntryEquipmentSnapshot(void *, s32);

void PartyMenu_RestoreAllEntryEquipmentSnapshots(PartyMenuContext *self) {
    s32 i = 0;
    goto c;
b:
    PartyMenu_RestoreEntryEquipmentSnapshot(self->entries[i], 0);
    i++;
c:
    if (i < self->entryCount) goto b;
}
