#include "types.h"

extern u8 *gClanPubWindow;
extern u32 ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(u8 *p);

u32 ClanPub_AreWindowEntryLeadSlotsPopulatedWithStateExclusions(void)
{
    if (gClanPubWindow == 0) {
        return 0;
    }
    return ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(gClanPubWindow);
}
