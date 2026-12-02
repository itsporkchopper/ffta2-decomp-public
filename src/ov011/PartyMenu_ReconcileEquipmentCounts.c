#pragma opt_lifetimes off
#include "party_menu.h"

typedef struct {
    s8 pad0[2];
    s8 equippedCount;
} InventoryEntry;

typedef struct {
    u8 pad0[0x44];
    u16 equippedItemIds[5];
} PartyMenuEntryUnitView;

typedef struct {
    PartyMenuEntryUnitView *unit;
    u8 pad4[0x5c - 4];
    u16 snapshotEquippedItemIds[5];
    u16 changedSlotMask;
} PartyMenuEntryAccess;

extern InventoryEntry *Inventory_FindEntry(u32);
extern void Inventory_AdjustQuantity(u32, s32);

void PartyMenu_ReconcileEquipmentCounts(PartyMenuContext *self) {
    PartyMenuEntryAccess *entry;
    PartyMenuEntryUnitView *unit;
    s32 i;
    s32 j;
    u16 currentItemId;
    u16 snapshotItemId;
    InventoryEntry *inventoryEntry;
    i = 0;
    goto c1;
b1:
    entry = (PartyMenuEntryAccess *)self->entries[i];
    unit = entry->unit;
    if (unit != 0) {
        j = 0;
        goto c2;
    b2:
        if (entry->changedSlotMask & (u16)(1 << j)) {
            snapshotItemId = entry->snapshotEquippedItemIds[j];
            if (snapshotItemId >= 1 && snapshotItemId <= 0x19b) {
                inventoryEntry = Inventory_FindEntry(snapshotItemId);
                if (inventoryEntry->equippedCount > 0) {
                    inventoryEntry->equippedCount = inventoryEntry->equippedCount - 1;
                }
            }
            currentItemId = unit->equippedItemIds[j];
            if (currentItemId >= 1 && currentItemId <= 0x19b) {
                Inventory_AdjustQuantity(currentItemId, 1);
                inventoryEntry = Inventory_FindEntry(currentItemId);
                if (inventoryEntry->equippedCount < 0x63) {
                    inventoryEntry->equippedCount = inventoryEntry->equippedCount + 1;
                }
            }
        }
        j++;
    c2:
        if (j < 5) goto b2;
        entry->changedSlotMask = 0;
    }
    i++;
c1:
    if (i < self->entryCount) goto b1;
}
