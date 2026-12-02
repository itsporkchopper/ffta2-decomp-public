#include "auction_sub_state.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#include "save_data.h"
extern AuctionSubState *gAuctionSub;
extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern s32 Auction_GetAssignedBidder(s32);
extern void AuctionSub_SetDetailRowPalette(void *, s32, s32);
extern void MenuGraphics_QueueSubBgTilemap(void *, s32);
extern void MenuGraphics_QueueSubBgTilemapUpdate(void *, s32);

void AuctionSub_UpdateDetailRowHighlight(s32 selectedRow, s32 highlightEnabled)
{
    void *tilemapData;
    s32 i;
    s32 row;
    AuctionSubState *auctionSub;
    s32 palette;
    s32 flagMaskOne;
    s32 k;
    SaveAuctionState *savedState;
    s32 lineupEntry;

    auctionSub = gAuctionSub;
    savedState = Auction_GetSavedState();
    row = 0;
    tilemapData = auctionSub->bg0Tilemap.tilemapData;
    flagMaskOne = AuctionSub_GetCurrentAssignmentGroupFlagMaskOne();
    i = 0;
    goto cond;
body:
    lineupEntry = *((s8 *)savedState->groupLineupAreaIds + gAuctionSub->assignmentGroupIndex * 5 + i);
    if (lineupEntry == 0) goto next;
    palette = 8;
    if (flagMaskOne != 0) {
        if (gAuctionSub->detailRowHighlighted[i] != 0) {
            if (Auction_GetAssignedBidder(lineupEntry) == 0x20) palette = 9;
        }
    } else {
        if (Auction_GetAssignedBidder(lineupEntry) == 0x20) palette = 9;
    }
    AuctionSub_SetDetailRowPalette(tilemapData, row, palette);
    if (highlightEnabled != 0) {
        if (selectedRow == i) {
            AuctionSub_SetDetailRowPalette(tilemapData, row, 0xb);
        }
    }
    row++;
next:
    i++;
cond:
    if (i < 5) goto body;
    if (auctionSub->bg0Tilemap.tilemapByteCount == 0) {
        MenuGraphics_QueueSubBgTilemap(&auctionSub->bg0Tilemap, 0);
        return;
    }
    MenuGraphics_QueueSubBgTilemapUpdate(&auctionSub->bg0Tilemap, 0);
}
