#include "auction_data.h"

AuctionBidderData *Auction_GetBidderData(s32 idx)
{
    AuctionBidderData *bidderRecords = SystemData_GetTable(SYSTEM_DATA_AUCTION_BIDDER);
    if (bidderRecords == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 31) {
        idx = 31;
    }
    return &bidderRecords[idx];
}
