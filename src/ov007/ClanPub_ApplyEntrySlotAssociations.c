#include "clan_pub.h"

extern void ClanPub_AssociateSlotObjectsWithEntry(u32 entryId, u32 *slotObjects, u32 n);
extern void ClanPub_RequestSelectedEntryUnitSelection(ClanPubWindow *clanPubWindow);

#pragma opt_strength_reduction off
void ClanPub_ApplyEntrySlotAssociations(ClanPubWindow *clanPubWindow, s32 requestUnitSelection)
{
    ClanPubEntry *entry;
    s32 i = 0;
    goto cond;
body:
    entry = &clanPubWindow->entries[i];
    if (entry->prefix.nonzeroSlotCount != 0) {
        ClanPub_AssociateSlotObjectsWithEntry(entry->prefix.entryId, entry->prefix.slotUnits, CLAN_PUB_SLOT_COUNT);
    }
    i++;
cond:
    if (i < clanPubWindow->entryCount) goto body;
    if (requestUnitSelection == 0) {
        return;
    }
    ClanPub_RequestSelectedEntryUnitSelection(clanPubWindow);
}
#pragma opt_strength_reduction reset
