#include "auction_data.h"
#include "auction_sub_state.h"
#pragma opt_lifetimes off

extern AuctionSubState *gAuctionSub;
extern void AuctionSub_TryAddBidder(s32);
extern void AuctionSub_TryAddAssignedBidder(s32);
extern void AuctionSub_TryAddAssignedBidderByChance(s32, s32);

void AuctionSub_AddConfiguredBidders(s32 auctionAreaId)
{
    s32 i;
    AuctionAssignmentGroupData *relatedGroup;
    AuctionAssignmentGroupData *assignmentGroup;
    assignmentGroup = Auction_GetAssignmentGroupData(gAuctionSub->assignmentGroupIndex);
    gAuctionSub->bidderCountTarget = assignmentGroup->bidderCountTarget;
    gAuctionSub->bidderCountLimit = assignmentGroup->bidderCountLimit;
    AuctionSub_TryAddBidder(0x20);
    AuctionSub_TryAddAssignedBidder(assignmentGroup->linkedAreaIds[0]);
    AuctionSub_TryAddAssignedBidder(assignmentGroup->linkedAreaIds[1]);
    AuctionSub_TryAddAssignedBidder(assignmentGroup->linkedAreaIds[2]);
    AuctionSub_TryAddAssignedBidder(assignmentGroup->linkedAreaIds[3]);
    i = 0;
    goto c1;
b1:
    relatedGroup = Auction_GetAssignmentGroupData(i);
    if (assignmentGroup->areaId == relatedGroup->firstRelatedAreaId) {
        AuctionSub_TryAddAssignedBidderByChance(relatedGroup->linkedAreaIds[0], auctionAreaId);
        AuctionSub_TryAddAssignedBidderByChance(relatedGroup->linkedAreaIds[1], auctionAreaId);
        AuctionSub_TryAddAssignedBidderByChance(relatedGroup->linkedAreaIds[2], auctionAreaId);
        AuctionSub_TryAddAssignedBidderByChance(relatedGroup->linkedAreaIds[3], auctionAreaId);
        goto o1;
    }
    i++;
c1:
    if (i < 8) goto b1;
o1:
    i = 0;
    goto c2;
b2:
    relatedGroup = Auction_GetAssignmentGroupData(i);
    if (assignmentGroup->areaId == relatedGroup->secondRelatedAreaId) {
        AuctionSub_TryAddAssignedBidderByChance(relatedGroup->linkedAreaIds[0], auctionAreaId);
        AuctionSub_TryAddAssignedBidderByChance(relatedGroup->linkedAreaIds[1], auctionAreaId);
        AuctionSub_TryAddAssignedBidderByChance(relatedGroup->linkedAreaIds[2], auctionAreaId);
        AuctionSub_TryAddAssignedBidderByChance(relatedGroup->linkedAreaIds[3], auctionAreaId);
        return;
    }
    i++;
c2:
    if (i < 8) goto b2;
}
