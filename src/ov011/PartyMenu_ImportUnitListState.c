#include "party_menu.h"

typedef struct {
    u8 b[0x70];
} Item;

extern struct PartyMenuUnitEntry *MenuUnitList_GetEntries(void);
extern s32 MenuUnitList_GetCount(void);
extern s32 MenuUnitList_GetSelectedIndex(void);
extern struct PartyMenuUnitEntry *MenuUnitList_GetExtraEntry(void);
extern s32 PartyMenu_GetEntryMode(void);
extern void MapCursor_SetMode(s32);
extern void MapCursor_SetSuspended(s32);
extern void MapCursor_SetTilePosition(u32, u32);

#pragma opt_strength_reduction off
void PartyMenu_ImportUnitListState(PartyMenuContext *self) {
    s32 i;
    self->entryStorage = MenuUnitList_GetEntries();
    self->entryRecordCount = MenuUnitList_GetCount();
    self->selectedEntryIndex = MenuUnitList_GetSelectedIndex();
    self->extraEntry = MenuUnitList_GetExtraEntry();
    self->entryCount = self->entryRecordCount;
    self->selectedEntry = self->initialSelectedEntry = (struct PartyMenuUnitEntry *)&((Item *)self->entryStorage)[self->selectedEntryIndex];
    i = 0;
    goto cond;
body:
    self->entries[i] = (struct PartyMenuUnitEntry *)&((Item *)self->entryStorage)[i];
    i++;
cond:
    if (i < ((volatile PartyMenuContext *)self)->entryRecordCount) goto body;
    self->flags.unitSelectCancelEnabled = 1;
    self->flags.unitCommandsCloseEnabled = 1;
    self->flags.unitCycleEnabled = 1;
    if (PartyMenu_GetEntryMode() == 1) {
        self->flags.unitSelectCancelEnabled = 0;
        self->flags.unitCommandsCloseEnabled = 0;
        self->flags.unitCycleEnabled = 0;
    }
    MapCursor_SetMode(4);
    MapCursor_SetSuspended(0);
    MapCursor_SetTilePosition(((Item *)self->selectedEntry)->b[0x6e], ((Item *)self->selectedEntry)->b[0x6f]);
}
