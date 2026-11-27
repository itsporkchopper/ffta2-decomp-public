#include "types.h"
#pragma opt_lifetimes off

typedef struct { u8 pad[8]; s32 a; s32 b; } G;

extern G *gAuctionSub;
extern u8 *Auction_GetAssignmentGroupData(s32);
extern void AuctionSub_TryAddBidder(s32);
extern void AuctionSub_TryAddAssignedBidder(s32);
extern void AuctionSub_TryAddAssignedBidderByChance(s32, s32);

void AuctionSub_AddConfiguredBidders(s32 k)
{
    s32 i;
    u8 *e;
    u8 *a;
    a = Auction_GetAssignmentGroupData(*(s32 *)((u8 *)gAuctionSub + 0x3e8));
    gAuctionSub->a = a[6];
    gAuctionSub->b = a[7];
    AuctionSub_TryAddBidder(0x20);
    AuctionSub_TryAddAssignedBidder(a[8]);
    AuctionSub_TryAddAssignedBidder(a[9]);
    AuctionSub_TryAddAssignedBidder(a[10]);
    AuctionSub_TryAddAssignedBidder(a[11]);
    i = 0;
    goto c1;
b1:
    e = Auction_GetAssignmentGroupData(i);
    if (a[0] == e[0xd]) {
        AuctionSub_TryAddAssignedBidderByChance(e[8], k);
        AuctionSub_TryAddAssignedBidderByChance(e[9], k);
        AuctionSub_TryAddAssignedBidderByChance(e[10], k);
        AuctionSub_TryAddAssignedBidderByChance(e[11], k);
        goto o1;
    }
    i++;
c1:
    if (i < 8) goto b1;
o1:
    i = 0;
    goto c2;
b2:
    e = Auction_GetAssignmentGroupData(i);
    if (a[0] == e[0xe]) {
        AuctionSub_TryAddAssignedBidderByChance(e[8], k);
        AuctionSub_TryAddAssignedBidderByChance(e[9], k);
        AuctionSub_TryAddAssignedBidderByChance(e[10], k);
        AuctionSub_TryAddAssignedBidderByChance(e[11], k);
        return;
    }
    i++;
c2:
    if (i < 8) goto b2;
}
