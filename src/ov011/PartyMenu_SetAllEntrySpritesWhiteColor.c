#include "party_menu.h"

extern void PartyMenu_SetEntrySpriteWhiteColor(void *);

void PartyMenu_SetAllEntrySpritesWhiteColor(PartyMenuContext *self) {
    s32 i = 0;
    goto c;
b:
    PartyMenu_SetEntrySpriteWhiteColor(self->entries[i]);
    i++;
c:
    if (i < self->entryCount) goto b;
}
