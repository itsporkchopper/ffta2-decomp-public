#include "party_menu.h"

typedef struct {
    u8 pad0[0x6e];
    u8 b6e;
    u8 b6f;
} Item;

struct PartyMenuUnitEntry *PartyMenu_FindEntryAtTile(PartyMenuContext *self, u32 a, u32 b) {
    s32 i = 0;
    goto cond;
body:
    {
        Item *it = (Item *)self->entries[i];
        if (it->b6e == a && it->b6f == b) {
            return (struct PartyMenuUnitEntry *)it;
        }
    }
    i++;
cond:
    if (i < ((volatile PartyMenuContext *)self)->entryCount) goto body;
    return 0;
}
