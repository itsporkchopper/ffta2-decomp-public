#include "clan_pub.h"

ClanPubEntry *ClanPub_GetSelectedEntry(ClanPubWindow *window)
{
    if (window == 0) {
        return 0;
    }
    if (window->selectedEntryIndex >= window->entryCount) {
        return 0;
    }
    return &window->entries[window->selectedEntryIndex];
}
