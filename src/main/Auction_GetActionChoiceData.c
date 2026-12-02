#include "auction_data.h"

AuctionActionChoiceData *Auction_GetActionChoiceData(s32 idx)
{
    AuctionActionChoiceData *actionChoiceRecords = SystemData_GetTable(SYSTEM_DATA_AUCTION_ACTION_CHOICE);
    if (actionChoiceRecords == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 5) {
        idx = 5;
    }
    return &actionChoiceRecords[idx];
}
