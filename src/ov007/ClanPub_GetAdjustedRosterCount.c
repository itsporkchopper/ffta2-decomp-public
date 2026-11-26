#include "types.h"

typedef struct ClanPubEntrySlotCountAccess { u8 pad[0xd0 - 0xcc]; u8 nonzeroSlotCount; u8 rest[0x7c - 5]; } ClanPubEntrySlotCountAccess;
typedef struct ClanPubEntrySelectionAccess {
    u8 pad0[0x82];
    u8 entryCount;
    u8 selectedEntryIndex;
    u8 pad1[0xcc - 0x84];
    ClanPubEntrySlotCountAccess entries[1];
} ClanPubEntrySelectionAccess;

extern u32 UnitList_CollectUnits(u32 a, u32 b, u32 *c, u32 d);

u32 ClanPub_GetAdjustedRosterCount(ClanPubEntrySelectionAccess *window, s32 entryIndex)
{
    u32 collectedUnits[24];
    u32 collectedUnitCount = UnitList_CollectUnits(7, 0, collectedUnits, 0x18);
    if (entryIndex == -1) {
        return collectedUnitCount;
    }
    if (entryIndex < 0) {
        return collectedUnitCount;
    }
    if (entryIndex >= window->entryCount) {
        return collectedUnitCount;
    }
    return collectedUnitCount + window->entries[entryIndex].nonzeroSlotCount;
}
