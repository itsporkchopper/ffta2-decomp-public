#include "clan_pub.h"

extern ClanPubEntry *ClanPub_GetSelectedEntry(ClanPubWindow *window);
extern BOOL MenuGraphics_RequestUnitSelection(u32 requestedUnit);

void ClanPub_RequestSelectedEntryUnitSelection(ClanPubWindow *clanPubWindow)
{
    ClanPubEntry *selectedEntry = ClanPub_GetSelectedEntry(clanPubWindow);
    if (selectedEntry == 0) {
        clanPubWindow->flags.unitSelectionRetryPending = 0;
        return;
    }
    if (selectedEntry->prefix.slotUnits[0] != 0) {
        clanPubWindow->requestedUnit = selectedEntry->prefix.slotUnits[0];
        if (MenuGraphics_RequestUnitSelection(selectedEntry->prefix.slotUnits[0]) == 0) {
            clanPubWindow->flags.unitSelectionRetryPending = 1;
        }
    } else {
        clanPubWindow->flags.unitSelectionRetryPending = 0;
    }
}
