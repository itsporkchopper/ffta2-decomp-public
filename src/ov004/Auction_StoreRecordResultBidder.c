#include "types.h"
#include "save_data.h"
extern SaveAuctionState *Auction_GetSavedState(void);

void Auction_StoreRecordResultBidder(int areaId, u8 bidderId)
{
    SaveAuctionState *savedState = Auction_GetSavedState();
    savedState->areaResultBidderIds[areaId] = bidderId;
}
