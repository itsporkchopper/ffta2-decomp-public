#pragma opt_lifetimes off
#include "party_menu_unit_sort.h"
#include "party_menu.h"

typedef struct {
    u32 unit;
    u8 pad4[0x6e - 4];
    u8 tileX;
    u8 tileY;
} PartyMenuGroupedUnitEntryView;

extern void MI_CpuFill8(void *, s32, s32);
extern void Array_SortRecordsWithWorkspace(s32 *, u8 *, s32, s32, PartyMenuUnitComparator);
extern void MenuUnitSprite_UpdateWorldPositionFromTile(PartyMenuGroupedUnitEntryView *);
extern void MapCursor_SetTilePosition(s32, s32);
extern void PartyMenu_MoveMapViewForLayout(PartyMenuContext *, s32);

void PartyMenu_SortUnitGridEntries(PartyMenuContext *self, s32 comparatorIndex) {
    u32 unitBuffer[24];
    u8 sortWorkspace[0x64];
    s32 unitCount;
    PartyMenuGroupedUnitEntryView * entry;
    s32 sortIndex;
    s32 sortedEntryCount;
    s32 storageIndex;
    unitCount = 0;
    entry = (PartyMenuGroupedUnitEntryView *)self->entryStorage;
    MI_CpuFill8(unitBuffer, 0, 0x60);
    sortIndex = 0;
    goto c1;
b1:
    sortIndex++;
    if (entry->unit != 0) {
        unitBuffer[unitCount] = entry->unit;
        unitCount++;
    }
    entry++;
c1:
    if (sortIndex < self->entryRecordCount) goto b1;
    Array_SortRecordsWithWorkspace((s32 *)sortWorkspace, (u8 *)unitBuffer, 4, unitCount, UnitSort_GetComparator(comparatorIndex));
    MI_CpuFill8(&self->entries[0], 0, 0x64);
    sortedEntryCount = 0;
    sortIndex = sortedEntryCount;
    goto c2;
b2:
    {
        storageIndex = 0;
        entry = (PartyMenuGroupedUnitEntryView *)self->entryStorage;
        goto c3;
    b3:
        storageIndex++;
        if (entry->unit == unitBuffer[sortIndex]) {
            self->entries[sortedEntryCount] = (struct PartyMenuUnitEntry *)entry;
            sortedEntryCount++;
        }
        entry++;
    c3:
        if (storageIndex < self->entryRecordCount) goto b3;
    }
    sortIndex++;
c2:
    if (sortIndex < unitCount) goto b2;
    sortIndex = 0;
    goto c4;
b4:
    entry = (PartyMenuGroupedUnitEntryView *)self->entries[sortIndex];
    entry->tileX = sortIndex % 6;
    entry->tileY = (sortIndex / 6) * 2 + 2;
    MenuUnitSprite_UpdateWorldPositionFromTile(entry);
    if ((PartyMenuGroupedUnitEntryView *)self->selectedEntry == entry) {
        self->selectedEntryIndex = sortIndex;
    }
    sortIndex++;
c4:
    if (sortIndex < sortedEntryCount) goto b4;
    MapCursor_SetTilePosition(((PartyMenuGroupedUnitEntryView *)self->selectedEntry)->tileX, ((PartyMenuGroupedUnitEntryView *)self->selectedEntry)->tileY);
    PartyMenu_MoveMapViewForLayout(self, 3);
}
