#include "auction_sub_state.h"
#include "save_data.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

extern AuctionSubState *gAuctionSub;
extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern u32 Auction_TestMappedAssignmentGroupFlag(u32 groupOrAssignmentSelector);
extern s32 Auction_GetAssignedBidder(s32);
extern void AuctionSub_SetDetailRowPalette(void *, s32, s32);

void AuctionSub_UpdateDetailRowPalettes(s32 forceBidderCheck)
{
    s32 i;
    AuctionSubState *auctionSub;
    void *tilemapData;
    s32 row;
    s32 palette;
    s32 mappedGroupFlag;
    s32 flagMaskOne;
    SaveAuctionState *savedState;
    s32 lineupEntry;
    SaveAuctionState *lineupBase;
    auctionSub = gAuctionSub;
    savedState = Auction_GetSavedState();
    row = 0;
    tilemapData = auctionSub->bg0Tilemap.tilemapData;
    flagMaskOne = AuctionSub_GetCurrentAssignmentGroupFlagMaskOne();
    i = row;
    goto cond;
body:
    lineupBase = (SaveAuctionState *)((u8 *)savedState + gAuctionSub->assignmentGroupIndex * 5);
    lineupEntry = lineupBase->groupLineupAreaIds[0][i];
    if (lineupEntry != 0) {
        palette = 8;
        mappedGroupFlag = Auction_TestMappedAssignmentGroupFlag(lineupEntry);
        if (flagMaskOne == 0 || mappedGroupFlag != 0 || forceBidderCheck != 0) {
            if (Auction_GetAssignedBidder(lineupEntry) == 0x20) palette = 9;
        }
        AuctionSub_SetDetailRowPalette(tilemapData, row, palette);
        row++;
    }
    i++;
cond:
    if (i < 5) goto body;
}

#pragma opt_lifetimes reset
#pragma opt_propagation reset
