#include "types.h"

extern u8 *gClanPubWindow;

u32 ClanPub_HasEntrySelectionResult(void)
{
    if (gClanPubWindow == 0) {
        return 0;
    }
    return gClanPubWindow[0x7c] == 3;
}
