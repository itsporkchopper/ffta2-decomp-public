#include "auction_data.h"
#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern u8 gAuctionFirstBidderId[];
extern s32 gAuctionBidderListCount;
extern s32 SaveData_GetFlag(s32);
extern s32 Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
void AuctionSub_TryAddBidder(u8 bidderId)
{
    s32 i;
    AuctionBidderData *bidderData = Auction_GetBidderData(bidderId);
    u32 exclusionSaveFlagId = bidderData->exclusionSaveFlagId;
    if (exclusionSaveFlagId != 0) {
        if (SaveData_GetFlag(exclusionSaveFlagId) != 0) return;
    }
    i = 0;
    goto c1;
b1:
    if (gAuctionFirstBidderId[i] == bidderId) goto out;
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
out:
    if (i != Auction_GetBidderListCount()) return;
    if (i >= gAuctionSub->bidderCountLimit) return;
    gAuctionFirstBidderId[gAuctionBidderListCount] = bidderId;
    gAuctionBidderListCount = gAuctionBidderListCount + 1;
}
#pragma opt_strength_reduction reset
