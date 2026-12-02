#include "types.h"

typedef struct {
    u8 pad0[0x44];
    u16 equippedItemIds[5];
    u16 equippedRAbilityId;
    u16 equippedPAbilityId;
} PartyMenuEntryUnitView;

typedef struct {
    PartyMenuEntryUnitView *unit;
    u8 pad4[0x5c - 4];
    u16 snapshotEquippedItemIds[5];
    u16 changedSlotMask;
    u16 snapshotEquippedRAbilityId;
    u16 snapshotEquippedPAbilityId;
} PartyMenuEntryAccess;

extern void PartyMenu_ReleaseChangedEquipmentItem(PartyMenuEntryAccess *, s32, s32);

void PartyMenu_RestoreEntryEquipmentSnapshot(PartyMenuEntryAccess *entry, s32 flag) {
    PartyMenuEntryUnitView *unit = entry->unit;
    s32 i;
    if (unit == 0) {
        return;
    }
    i = 0;
    goto c;
b:
    PartyMenu_ReleaseChangedEquipmentItem(entry, (u8)i, flag);
    unit->equippedItemIds[i] = entry->snapshotEquippedItemIds[i];
    i++;
c:
    if (i < 5) goto b;
    entry->changedSlotMask = 0;
    unit->equippedRAbilityId = entry->snapshotEquippedRAbilityId;
    unit->equippedPAbilityId = entry->snapshotEquippedPAbilityId;
}
