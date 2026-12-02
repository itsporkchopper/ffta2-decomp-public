#include "clan_pub.h"

extern u32 UnitList_CollectUnits(u32 mode, u32 selectionArgument, u32 *out, u32 max);

u32 ClanPub_GetAdjustedRosterCount(ClanPubWindow *window, s32 entryIndex)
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
    return collectedUnitCount + window->entries[entryIndex].prefix.nonzeroSlotCount;
}
