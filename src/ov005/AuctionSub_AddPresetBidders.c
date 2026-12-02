#include "auction_data.h"
#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern void AuctionSub_TryAddBidder(u32);

void AuctionSub_AddPresetBidders(s32 auctionAreaId)
{
    AuctionAssignmentGroupData *assignmentGroup = Auction_GetAssignmentGroupData(gAuctionSub->assignmentGroupIndex);
    gAuctionSub->bidderCountTarget = assignmentGroup->bidderCountTarget;
    gAuctionSub->bidderCountLimit = assignmentGroup->bidderCountLimit;
    AuctionSub_TryAddBidder(0x20);
    switch (auctionAreaId) {
    case 2:
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(2)->assignedBidderId);
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(1)->assignedBidderId);
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(3)->assignedBidderId);
        AuctionSub_TryAddBidder(0xd);
        break;
    case 5:
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(5)->assignedBidderId);
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(4)->assignedBidderId);
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(6)->assignedBidderId);
        AuctionSub_TryAddBidder(Auction_GetGroupRecord(7)->assignedBidderId);
        break;
    }
}
