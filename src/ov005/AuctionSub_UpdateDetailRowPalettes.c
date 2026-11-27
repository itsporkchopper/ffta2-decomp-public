#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

extern u8 *gAuctionSub;
extern u8 *Auction_GetSavedState(void);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern s32 Auction_TestMappedAssignmentGroupFlag(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern void AuctionSub_SetDetailRowPalette(void *, s32, s32);

void AuctionSub_UpdateDetailRowPalettes(s32 flag)
{
    s32 i;
    u8 *g;
    void *buf;
    s32 n;
    s32 pal;
    s32 x;
    s32 w;
    u8 *q;
    s32 c;
    u8 *r;
    g = gAuctionSub;
    q = Auction_GetSavedState();
    n = 0;
    buf = *(void **)(g + 0xcc);
    w = AuctionSub_GetCurrentAssignmentGroupFlagMaskOne();
    i = n;
    goto cond;
body:
    r = q + *(s32 *)(gAuctionSub + 0x3e8) * 5;
    c = *(s8 *)(r + 0x74 + i);
    if (c != 0) {
        pal = 8;
        x = Auction_TestMappedAssignmentGroupFlag(c);
        if (w == 0 || x != 0 || flag != 0) {
            if (Auction_GetAssignedBidder(c) == 0x20) pal = 9;
        }
        AuctionSub_SetDetailRowPalette(buf, n, pal);
        n++;
    }
    i++;
cond:
    if (i < 5) goto body;
}

#pragma opt_lifetimes reset
#pragma opt_propagation reset
