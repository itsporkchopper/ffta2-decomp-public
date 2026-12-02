#include "auction_data.h"

AuctionByteRow *Auction_GetProgressCounterData(s32 idx)
{
    AuctionByteRow *progressCounterRows = SystemData_GetTable(SYSTEM_DATA_AUCTION_PROGRESS_COUNTER);
    if (progressCounterRows == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 9) {
        idx = 9;
    }
    return &progressCounterRows[idx];
}
