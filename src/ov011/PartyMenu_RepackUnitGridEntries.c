#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#include "party_menu.h"

typedef struct {
    u32 unit;
    u8 pad4[0x6e - 4];
    u8 tileX;
    u8 tileY;
    u8 pad70[0x70 - 0x70];
} PartyMenuGroupedUnitEntryView;

extern void MI_CpuFill8(void *, s32, s32);
extern void MenuUnitSprite_UpdateWorldPositionFromTile(PartyMenuGroupedUnitEntryView *);
extern void MapCursor_SetMode(s32);
extern void MapCursor_SetTilePosition(s32, s32);

void PartyMenu_RepackUnitGridEntries(PartyMenuContext *self) {
    u32 unitBuffer[24];
    PartyMenuGroupedUnitEntryView *entry;
    s32 j;
    s32 slotIndex;
    s32 packedEntryCount;
    s32 unitCount;
    u8 slotTileX;
    u8 slotTileY;
    u32 unit;
    unitCount = 0;
    MI_CpuFill8(unitBuffer, 0, 0x60);
    slotIndex = 0;
    goto c1;
b1:
    {
        slotTileX = slotIndex % 6;
        slotTileY = (slotIndex / 6) * 2 + 2;
        j = 0;
        goto c2;
    b2:
        entry = &((PartyMenuGroupedUnitEntryView *)self->entryStorage)[j];
        unit = entry->unit;
        if (unit != 0) {
            if (entry->tileX == slotTileX && entry->tileY == slotTileY) {
                unitBuffer[unitCount] = unit;
                unitCount++;
                goto d2;
            }
        }
        j++;
    c2:
        if (j < ((volatile PartyMenuContext *)self)->entryRecordCount) goto b2;
    d2:;
    }
    slotIndex++;
c1:
    if (slotIndex < 24) goto b1;
    MI_CpuFill8(&self->entries[0], 0, 0x64);
    packedEntryCount = 0;
    slotIndex = packedEntryCount;
    goto c3;
b3:
    j = 0;
    entry = (PartyMenuGroupedUnitEntryView *)self->entryStorage;
    goto c4;
b4:
    unit = entry->unit;
    j++;
    if (unit == unitBuffer[slotIndex]) {
        self->entries[packedEntryCount] = (struct PartyMenuUnitEntry *)entry;
        packedEntryCount++;
    }
    entry++;
c4:
    if (j < self->entryRecordCount) goto b4;
    slotIndex++;
c3:
    if (slotIndex < unitCount) goto b3;
    slotIndex = 0;
    goto c5;
b5:
    entry = (PartyMenuGroupedUnitEntryView *)self->entries[slotIndex];
    entry->tileX = slotIndex % 6;
    entry->tileY = (slotIndex / 6) * 2 + 2;
    MenuUnitSprite_UpdateWorldPositionFromTile(entry);
    if ((PartyMenuGroupedUnitEntryView *)self->selectedEntry == entry) {
        self->selectedEntryIndex = slotIndex;
    }
    slotIndex++;
c5:
    if (slotIndex < packedEntryCount) goto b5;
    MapCursor_SetMode(4);
    MapCursor_SetTilePosition(((PartyMenuGroupedUnitEntryView *)self->selectedEntry)->tileX, ((PartyMenuGroupedUnitEntryView *)self->selectedEntry)->tileY);
}
