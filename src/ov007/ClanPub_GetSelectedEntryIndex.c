#include "types.h"

extern u8 *gClanPubWindow;

u32 ClanPub_GetSelectedEntryIndex(void)
{
    if (gClanPubWindow != 0) {
        return gClanPubWindow[0x83];
    }
    return 0;
}
