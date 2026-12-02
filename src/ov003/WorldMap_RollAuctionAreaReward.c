#include "auction_data.h"
#include "save_data.h"
extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 SaveData_GetFlag(u16 a);
extern u32 Rand_NextU32(u32 a);
extern u64 _u32_div_f(u32 a, u32 b);

#define ADD(o)                                   \
    if (rewardEntries[o].requiredSaveFlagId == 0) {          \
        candidateItemIds[n++] = rewardEntries[o].itemId;                  \
    } else if (SaveData_GetFlag(rewardEntries[o].requiredSaveFlagId) != 0) { \
        candidateItemIds[n++] = rewardEntries[o].itemId;                  \
    }

void WorldMap_RollAuctionAreaReward(u32 areaId)
{
    u16 *base = Auction_GetSavedState()->areaLotItemIds;
    AuctionRewardEntry *rewardEntries;
    u16 candidateItemIds[8];
    s32 n;
    base[areaId] = 0;
    if (areaId == 0) {
        return;
    }
    rewardEntries = Auction_GetAreaRewardData(areaId)->entries;
    n = 0;
    ADD(0)
    ADD(1)
    ADD(2)
    ADD(3)
    ADD(4)
    ADD(5)
    ADD(6)
    ADD(7)
    base[areaId] = candidateItemIds[(u32)(_u32_div_f(Rand_NextU32(0), n) >> 32)];
}
