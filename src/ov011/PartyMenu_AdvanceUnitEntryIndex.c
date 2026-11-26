#include "types.h"

typedef struct {
    u32 unit;
} PartyMenuUnitEntryAccess;

typedef struct {
    u8 pad0[8];
    PartyMenuUnitEntryAccess *entryPointers[0x19];
    PartyMenuUnitEntryAccess *w6c;
    u8 pad70[0x608 - 0x70];
    s8 entryCount;
    s8 selectedEntryIndex;
} PartyMenuUnitSelectionAccess;

extern u32 Unit_GetProperty(u32, s32);

static inline BOOL chk(u32 unit, s32 propertyId, u32 propertyMask) {
    return (Unit_GetProperty(unit, propertyId) & propertyMask) != 0;
}

BOOL PartyMenu_AdvanceUnitEntryIndex(PartyMenuUnitSelectionAccess *self, s32 flag) {
    s32 i = self->selectedEntryIndex;
    for (;;) {
        i = (i + 1) % self->entryCount;
        if (i == self->selectedEntryIndex) break;
        if (self->entryPointers[i]->unit == 0) continue;
        if (flag == 0) break;
        if (chk(self->entryPointers[i]->unit, 8, 0x200)) continue;
        break;
    }
    if (i != self->selectedEntryIndex) {
        self->selectedEntryIndex = i;
        return 1;
    }
    return 0;
}
