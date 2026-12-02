#include "party_menu.h"

typedef struct {
    u8 pad0[0x6e];
    u8 tileX;
    u8 tileY;
} PartyMenuUnitEntryView;

extern void PartyMenu_SelectUnitEntry(PartyMenuContext *, struct PartyMenuUnitEntry *);
extern void MenuUnitSprite_UpdateWorldPositionFromTile(struct PartyMenuUnitEntry *);
extern void MapCursor_SetTilePosition(s32, s32);

s32 PartyMenu_RestoreUnitGridAfterRecordAction(PartyMenuContext *self) {
    s32 i;
    if (self->requestedViewCode == 0xc) {
        PartyMenu_SelectUnitEntry(self, self->extraEntry);
    } else {
        i = 0;
        goto c;
    b:
        ((PartyMenuUnitEntryView *)self->entries[i])->tileX = i % 6;
        ((PartyMenuUnitEntryView *)self->entries[i])->tileY = (i / 6) * 2 + 2;
        MenuUnitSprite_UpdateWorldPositionFromTile(self->entries[i]);
        i++;
    c:
        if (i < self->entryCount) goto b;
    }
    MapCursor_SetTilePosition(((PartyMenuUnitEntryView *)self->selectedEntry)->tileX, ((PartyMenuUnitEntryView *)self->selectedEntry)->tileY);
    return 1;
}
