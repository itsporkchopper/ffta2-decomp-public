#include "types.h"
#pragma opt_lifetimes off
typedef struct { u32 a; u32 b; u8 *stateBuffer; } AuctionBidderSlotStatePointerView;
extern AuctionBidderSlotStatePointerView gAuction;
extern u8 gAuctionFirstBidderSlotValue0[][8];
extern u8 gAuctionFirstBidderId[];
extern s32 Auction_GetBidderListCount(void);
#define EB(i, o) (*((u8 *)(gAuction.stateBuffer) + (i) * 0x118 + (o)))
#define EP(i, o) (*(u8 **)((u8 *)(gAuction.stateBuffer) + (i) * 0x118 + (o)))
#pragma opt_strength_reduction off
void Auction_InitializeBidderSlots(void)
{
    s32 slotValueIndex; s32 bidderIndex; s32 z1; s32 z2;
    bidderIndex = 0; z1 = 0; z2 = 0;
    goto c1;
b1:
    EB(bidderIndex, 0x124) = z1;
    slotValueIndex = z1;
    goto c3;
b3:
    { u8 *indexedStateBase = (u8 *)gAuction.stateBuffer; indexedStateBase += bidderIndex * 0x118; indexedStateBase[slotValueIndex + 0x128] = z2; }
    slotValueIndex++;
c3:
    if (slotValueIndex <= 3) goto b3;
    bidderIndex++;
c1:
    if (bidderIndex < 6) goto b1;
    bidderIndex = 0;
    goto c2;
b2:
    EB(bidderIndex, 0x124) = 1;
    EB(bidderIndex, 0x125) = 4;
    EB(bidderIndex, 0x127) = gAuctionFirstBidderId[bidderIndex];
    EB(bidderIndex, 0x126) = z1;
    EP(bidderIndex, 0x114) = &gAuctionFirstBidderSlotValue0[bidderIndex][0];
    EP(bidderIndex, 0x118) = &gAuctionFirstBidderSlotValue0[bidderIndex][1];
    EP(bidderIndex, 0x11c) = &gAuctionFirstBidderSlotValue0[bidderIndex][2];
    EP(bidderIndex, 0x120) = &gAuctionFirstBidderSlotValue0[bidderIndex][3];
    bidderIndex++;
c2:
    if (bidderIndex < Auction_GetBidderListCount()) goto b2;
}
#pragma opt_strength_reduction reset
