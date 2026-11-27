#include "types.h"

typedef struct S { u8 pad[8]; s32 a; s32 b; } S;
extern S *gAuctionSub;
extern u8 *Auction_GetAssignmentGroupData(u32);
extern u8 *Auction_GetGroupRecord(u32);
extern void AuctionSub_TryAddBidder(u32);

void AuctionSub_AddPresetBidders(s32 a)
{
    u8 *p = Auction_GetAssignmentGroupData(*(u32 *)((u8 *)gAuctionSub + 0x3e8));
    gAuctionSub->a = p[6];
    gAuctionSub->b = p[7];
    AuctionSub_TryAddBidder(0x20);
    switch (a) {
    case 2:
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(2)[6]);
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(1)[6]);
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(3)[6]);
        AuctionSub_TryAddBidder(0xd);
        break;
    case 5:
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(5)[6]);
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(4)[6]);
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(6)[6]);
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(7)[6]);
        break;
    }
}
