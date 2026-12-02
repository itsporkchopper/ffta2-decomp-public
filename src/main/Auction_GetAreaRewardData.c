#include "auction_data.h"

AuctionRewardTable *Auction_GetAreaRewardData(s32 idx)
{
    AuctionRewardTable *areaRewardTables = SystemData_GetTable(SYSTEM_DATA_AUCTION_AREA_REWARD);
    if (areaRewardTables == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 20) {
        idx = 20;
    }
    return &areaRewardTables[idx];
}
