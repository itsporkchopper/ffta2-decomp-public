#include "types.h"

extern u8 *gAuctionSub;
extern u8 gAuctionFirstBidderId[];
extern s32 gAuctionBidderListCount;
extern u8 *Auction_GetBidderData(s32);
extern s32 SaveData_GetFlag(s32);
extern s32 Auction_GetBidderListCount(void);

#pragma opt_strength_reduction off
void AuctionSub_TryAddBidder(u8 v)
{
    s32 i;
    u8 *p = Auction_GetBidderData(v);
    u32 h = *(u16 *)(p + 0x2a);
    if (h != 0) {
        if (SaveData_GetFlag(h) != 0) return;
    }
    i = 0;
    goto c1;
b1:
    if (gAuctionFirstBidderId[i] == v) goto out;
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
out:
    if (i != Auction_GetBidderListCount()) return;
    if (i >= *(s32 *)(gAuctionSub + 0xc)) return;
    gAuctionFirstBidderId[gAuctionBidderListCount] = v;
    gAuctionBidderListCount = gAuctionBidderListCount + 1;
}
#pragma opt_strength_reduction reset
