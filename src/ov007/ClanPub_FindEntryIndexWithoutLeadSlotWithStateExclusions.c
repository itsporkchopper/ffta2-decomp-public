#include "clan_pub.h"

extern BOOL MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 entryId);

#pragma opt_strength_reduction off
u8 ClanPub_FindEntryIndexWithoutLeadSlotWithStateExclusions(ClanPubWindow *clanPubWindow)
{
    s32 i = 0;
    goto cond;
body:
    if (MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(clanPubWindow->entryGroup.entryIds[i]) == 0) {
        if (clanPubWindow->entries[i].prefix.nonzeroSlotCount == 0) {
            return i;
        }
        if (clanPubWindow->entries[i].prefix.slotUnits[0] == 0) {
            return i;
        }
    }
    i++;
cond:
    if (i < clanPubWindow->entryCount) goto body;
    return 0xff;
}
#pragma opt_strength_reduction reset
