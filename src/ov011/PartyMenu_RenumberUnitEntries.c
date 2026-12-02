#include "party_menu.h"

typedef struct {
    u8 pad0[9];
    u8 entryNumber;
} PartyMenuUnitRecordView;

typedef struct {
    PartyMenuUnitRecordView *record;
} PartyMenuUnitEntryView;

extern void ItemInfo_RequestRefresh(PartyMenuContext *);

void PartyMenu_RenumberUnitEntries(PartyMenuContext *self) {
    s32 i = 0;
    goto c;
b:
    {
        PartyMenuUnitEntryView *unitEntry = (PartyMenuUnitEntryView *)self->entries[i];
        i++;
        unitEntry->record->entryNumber = i;
    }
c:
    if (i < self->entryCount) goto b;
    ItemInfo_RequestRefresh(self);
}
