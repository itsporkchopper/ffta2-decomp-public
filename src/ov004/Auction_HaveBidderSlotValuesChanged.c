#include "types.h"
extern u8 gAuctionFirstBidderSlotValue0[][8];
extern u8 gAuctionFirstBidderSlotValue1[][8];
extern u8 gAuctionFirstBidderSlotValue2[][8];
extern u8 gAuctionFirstBidderSlotValue3[][8];
extern u8 gAuctionFirstBidderSlotValue0Snapshot[][8];
extern u8 gAuctionFirstBidderSlotValue1Snapshot[][8];
extern u8 gAuctionFirstBidderSlotValue2Snapshot[][8];
extern u8 gAuctionFirstBidderSlotValue3Snapshot[][8];
extern s32 Auction_GetBidderListCount(void);
s32 Auction_HaveBidderSlotValuesChanged(void)
{
    s32 i = 0;
    goto cond;
body:
    if (gAuctionFirstBidderSlotValue0Snapshot[i][0] != gAuctionFirstBidderSlotValue0[i][0]) return 1;
    if (gAuctionFirstBidderSlotValue1Snapshot[i][0] != gAuctionFirstBidderSlotValue1[i][0]) return 1;
    if (gAuctionFirstBidderSlotValue2Snapshot[i][0] != gAuctionFirstBidderSlotValue2[i][0]) return 1;
    if (gAuctionFirstBidderSlotValue3Snapshot[i][0] != gAuctionFirstBidderSlotValue3[i][0]) return 1;
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
    return 0;
}
