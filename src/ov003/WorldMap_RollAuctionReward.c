#include "auction_data.h"
#pragma opt_common_subs off
#include "save_data.h"

extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 SaveData_GetFlag(s32);
extern s32 Rand_NextU32(s32);
extern u32 _u32_div_f(u32, u32);

#define ENT(k) \
    if (rewardEntries[k].requiredSaveFlagId == 0) { \
        candidateItemIds[n] = rewardEntries[k].itemId; \
        n++; \
    } else if (SaveData_GetFlag(rewardEntries[k].requiredSaveFlagId) != 0) { \
        candidateItemIds[n] = rewardEntries[k].itemId; \
        n++; \
    }

void WorldMap_RollAuctionReward(s32 assignmentGroupIndex)
{
    u16 candidateItemIds[8];
    SaveAuctionState *savedState;
    AuctionRewardEntry *rewardEntries;
    s32 n;
    s32 i;
    u32 randomValue;

    savedState = Auction_GetSavedState();
    savedState->groupRewardItemIds[assignmentGroupIndex] = 0;
    rewardEntries = Auction_GetRewardData(assignmentGroupIndex)->entries;
    n = 0;
    ENT(0)
    ENT(1)
    ENT(2)
    ENT(3)
    ENT(4)
    ENT(5)
    ENT(6)
    ENT(7)
    randomValue = Rand_NextU32(0);
    savedState->groupRewardItemIds[assignmentGroupIndex] = candidateItemIds[(u32)randomValue % n];
    i = 0;
    goto cond;
body:
    i++;
cond:
    if (i < n) goto body;
    if (i < n) return;
}
