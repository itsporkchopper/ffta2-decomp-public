#include "party_menu.h"

typedef struct {
    u32 w0;
} Item;

extern u32 Unit_GetProperty(u32, s32);

static inline BOOL chk(u32 r, s32 n, u32 m) {
    return (Unit_GetProperty(r, n) & m) != 0;
}

BOOL PartyMenu_RetreatUnitEntryIndex(PartyMenuContext *self, s32 flag) {
    s32 i = self->selectedEntryIndex;
    for (;;) {
        i--;
        if (i < 0) i = self->entryCount - 1;
        if (i == self->selectedEntryIndex) break;
        if (((Item *)self->entries[i])->w0 == 0) continue;
        if (flag == 0) break;
        if (chk(((Item *)self->entries[i])->w0, 8, 0x200)) continue;
        break;
    }
    if (i != self->selectedEntryIndex) {
        self->selectedEntryIndex = i;
        return 1;
    }
    return 0;
}
