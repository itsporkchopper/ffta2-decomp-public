#include "types.h"
#pragma opt_lifetimes off
typedef struct { u32 a; u32 b; u8 *q; } GG;
extern GG gAuction;
extern u8 gAuctionFirstBidderSlotValue0[][8];
extern u8 gAuctionFirstBidderId[];
extern s32 Auction_GetBidderListCount(void);
#define EB(i, o) (*((u8 *)(gAuction.q) + (i) * 0x118 + (o)))
#define EP(i, o) (*(u8 **)((u8 *)(gAuction.q) + (i) * 0x118 + (o)))
#pragma opt_strength_reduction off
void Auction_InitializeBidderSlots(void)
{
    s32 j; s32 i; s32 z1; s32 z2; 
    i = 0; z1 = 0; z2 = 0;
    goto c1;
b1:
    EB(i, 0x124) = z1;
    j = z1;
    goto c3;
b3:
    { u8 *indexedStateBase = (u8 *)gAuction.q; indexedStateBase += i * 0x118; indexedStateBase[j + 0x128] = z2; }
    j++;
c3:
    if (j <= 3) goto b3;
    i++;
c1:
    if (i < 6) goto b1;
    i = 0;
    goto c2;
b2:
    EB(i, 0x124) = 1;
    EB(i, 0x125) = 4;
    EB(i, 0x127) = gAuctionFirstBidderId[i];
    EB(i, 0x126) = z1;
    EP(i, 0x114) = &gAuctionFirstBidderSlotValue0[i][0];
    EP(i, 0x118) = &gAuctionFirstBidderSlotValue0[i][1];
    EP(i, 0x11c) = &gAuctionFirstBidderSlotValue0[i][2];
    EP(i, 0x120) = &gAuctionFirstBidderSlotValue0[i][3];
    i++;
c2:
    if (i < Auction_GetBidderListCount()) goto b2;
}
#pragma opt_strength_reduction reset
