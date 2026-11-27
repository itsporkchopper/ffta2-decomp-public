#include "types.h"

extern u8 *gClanPubWindow;
extern u32 ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(u8 *p);

u32 func_ov007_021355f0(void)
{
    if (gClanPubWindow == 0) {
        return 0;
    }
    return ClanPub_AreEntryLeadSlotsPopulatedWithStateExclusions(gClanPubWindow);
}
