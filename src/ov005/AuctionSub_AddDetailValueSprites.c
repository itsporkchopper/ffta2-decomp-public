#include "auction_data.h"
#include "auction_sub_state.h"
#pragma opt_loop_invariants off
#include "save_data.h"
extern AuctionSubState *gAuctionSub;
extern SaveAuctionState *Auction_GetSavedState(void);
extern void AuctionSub_AddScaledValueSprites(s32, s32, AuctionGroupRecord *, s32);

void AuctionSub_AddDetailValueSprites(void)
{
    s8 *lineupAreaIds; SaveAuctionState *savedAuctionState;
    s32 i;
    s32 row = 0;
    s32 assignmentGroupIndex = gAuctionSub->assignmentGroupIndex;
    savedAuctionState = Auction_GetSavedState();
    i = 0;
    goto c1;
b1:
    lineupAreaIds = savedAuctionState->groupLineupAreaIds[assignmentGroupIndex];
    if (lineupAreaIds[i] != 0) {
        AuctionGroupRecord *auctionGroup = Auction_GetGroupRecord(lineupAreaIds[i]);
        AuctionSub_AddScaledValueSprites(auctionGroup->detailValues[0], row, auctionGroup, 0);
        AuctionSub_AddScaledValueSprites(auctionGroup->detailValues[1], row, auctionGroup, 1);
        AuctionSub_AddScaledValueSprites(auctionGroup->detailValues[2], row, auctionGroup, 2);
        AuctionSub_AddScaledValueSprites(auctionGroup->detailValues[3], row, auctionGroup, 3);
        AuctionSub_AddScaledValueSprites(auctionGroup->detailValues[4], row, auctionGroup, 4);
        AuctionSub_AddScaledValueSprites(auctionGroup->detailValues[5], row, auctionGroup, 5);
        AuctionSub_AddScaledValueSprites(auctionGroup->detailValues[6], row, auctionGroup, 6);
        AuctionSub_AddScaledValueSprites(auctionGroup->detailValues[7], row, auctionGroup, 7);
        row++;
    }
    i++;
c1:
    if (i < 5) goto b1;
}
