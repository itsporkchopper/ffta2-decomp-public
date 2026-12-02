#include "clan_pub.h"

extern ClanPubEntry *ClanPub_GetSelectedEntry(ClanPubWindow *window);
extern void MenuWidget_ClearEntryUnitAssignmentsThunk(u32 entryId);
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern u32 ClanPub_BeginEntryResourceLoads(u32 entryId);
extern void MapCursor_SetSuspended(u32 suspended);

void ClanPub_PrepareSelectedEntryResourceLoads(ClanPubWindow *clanPubWindow)
{
    ClanPubEntry *selectedEntry = ClanPub_GetSelectedEntry(clanPubWindow);
    MenuWidget_ClearEntryUnitAssignmentsThunk(selectedEntry->prefix.entryId);
    if (clanPubWindow->flags.entryDataPairLoadsStarted != 0) {
        ResourceLoad_ReleaseEntryDataPair();
        clanPubWindow->flags.entryDataPairLoadsStarted = 0;
    }
    clanPubWindow->flags.entryDataPairLoadsStarted = ClanPub_BeginEntryResourceLoads(selectedEntry->prefix.entryId);
    MapCursor_SetSuspended(0);
}
