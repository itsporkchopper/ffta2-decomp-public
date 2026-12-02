#include "auction_data.h"

AuctionRewardTable *Auction_GetRewardData(s32 idx)
{
    AuctionRewardTable *rewardTables = SystemData_GetTable(SYSTEM_DATA_AUCTION_REWARD);
    if (rewardTables == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 7) {
        idx = 7;
    }
    return &rewardTables[idx];
}
