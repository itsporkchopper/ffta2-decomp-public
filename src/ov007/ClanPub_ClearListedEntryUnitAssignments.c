#include "clan_pub.h"

extern void MenuWidget_ClearEntryUnitAssignmentsThunk(u32 entryId);

#pragma opt_strength_reduction off
void ClanPub_ClearListedEntryUnitAssignments(ClanPubWindow *clanPubWindow)
{
    ClanPubEntry *entry;
    s32 i = 0;
    goto cond;
body:
    entry = &clanPubWindow->entries[i];
    if (entry->prefix.nonzeroSlotCount != 0) {
        MenuWidget_ClearEntryUnitAssignmentsThunk(entry->prefix.entryId);
    }
    i++;
cond:
    if (i < clanPubWindow->entryCount) goto body;
}
#pragma opt_strength_reduction reset
