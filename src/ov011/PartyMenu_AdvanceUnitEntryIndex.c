#include "party_menu.h"

typedef struct {
    u32 unit;
} PartyMenuUnitEntryAccess;

extern u32 Unit_GetProperty(u32, s32);

static inline BOOL chk(u32 unit, s32 propertyId, u32 propertyMask) {
    return (Unit_GetProperty(unit, propertyId) & propertyMask) != 0;
}

BOOL PartyMenu_AdvanceUnitEntryIndex(PartyMenuContext *self, s32 flag) {
    s32 i = self->selectedEntryIndex;
    for (;;) {
        i = (i + 1) % self->entryCount;
        if (i == self->selectedEntryIndex) break;
        if (((PartyMenuUnitEntryAccess *)self->entries[i])->unit == 0) continue;
        if (flag == 0) break;
        if (chk(((PartyMenuUnitEntryAccess *)self->entries[i])->unit, 8, 0x200)) continue;
        break;
    }
    if (i != self->selectedEntryIndex) {
        self->selectedEntryIndex = i;
        return 1;
    }
    return 0;
}
