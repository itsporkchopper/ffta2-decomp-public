#include "clan_pub.h"

extern void ClanPub_UpdateEntryEvaluation(ClanPubWindow *window, s32 i);
extern void ClanPub_InitializeEntryPrefix(ClanPubEntryPrefix *out, u32 entryId);

#pragma opt_strength_reduction off
void ClanPub_UpdateEntries(ClanPubWindow *window)
{
    s32 entryIndex = 0;
    window->entryCount = window->entryGroup.entryCount;
    goto cond;
body:
    if (window->flags.entryHeaderStage) {
        ClanPub_UpdateEntryEvaluation(window, entryIndex);
    } else {
        ClanPub_InitializeEntryPrefix(&window->entries[entryIndex].prefix, window->entryGroup.entryIds[entryIndex]);
    }
    entryIndex++;
cond:
    if (entryIndex < window->entryCount) goto body;
}
#pragma opt_strength_reduction reset
