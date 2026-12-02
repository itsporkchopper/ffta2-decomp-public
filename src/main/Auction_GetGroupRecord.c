#include "auction_data.h"

AuctionGroupRecord *Auction_GetGroupRecord(s32 idx)
{
    AuctionGroupRecord *groupRecords = SystemData_GetTable(SYSTEM_DATA_AUCTION_GROUP);
    if (groupRecords == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 31) {
        idx = 31;
    }
    return &groupRecords[idx];
}
