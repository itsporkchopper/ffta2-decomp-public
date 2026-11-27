#include "types.h"
extern volatile u8 gAuctionFirstBidderSlotValue0[][8];
extern volatile u8 gAuctionFirstBidderSlotValue1[][8];
extern volatile u8 gAuctionFirstBidderSlotValue2[][8];
extern volatile u8 gAuctionFirstBidderSlotValue3[][8];
extern volatile u8 gAuctionFirstBidderSlotValue0Snapshot[][8];
extern volatile u8 gAuctionFirstBidderSlotValue1Snapshot[][8];
extern volatile u8 gAuctionFirstBidderSlotValue2Snapshot[][8];
extern volatile u8 gAuctionFirstBidderSlotValue3Snapshot[][8];
extern s32 Auction_GetBidderListCount(void);
void Auction_SnapshotBidderSlotValues(void)
{
    s32 i = 0;
    goto cond;
body:
    gAuctionFirstBidderSlotValue0Snapshot[i][0] = gAuctionFirstBidderSlotValue0[i][0];
    gAuctionFirstBidderSlotValue1Snapshot[i][0] = gAuctionFirstBidderSlotValue1[i][0];
    gAuctionFirstBidderSlotValue2Snapshot[i][0] = gAuctionFirstBidderSlotValue2[i][0];
    gAuctionFirstBidderSlotValue3Snapshot[i][0] = gAuctionFirstBidderSlotValue3[i][0];
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}
