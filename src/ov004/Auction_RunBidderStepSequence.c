#include "auction_state.h"

extern AuctionControl gAuction;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } AuctionBidderStepTaskPrefixView;

extern int Auction_GetBidderListCount(void);
extern void Auction_ApplyPendingBidderCountTransfers(void);
extern int _s32_div_f(int, int);
extern void Auction_SnapshotBidderSlotValues(void);
extern void Auction_ApplyBidderSlotCountTransfer(int, int);
extern void Auction_UpdateRankMatchedBidderRequests(int, void *);
extern void Auction_WriteBidderSlotTilemap(void);
extern void Auction_WriteFixedOrCopiedSixByTwoTileBlock(int);
extern void Auction_QueueMainTilemaps(void);
extern int Auction_HaveBidderSlotValuesChanged(void);
extern void Auction_PlaySound(int);
extern void Auction_ResetBidderSlotSelections(void);

#pragma opt_strength_reduction off
void Auction_RunBidderStepSequence(AuctionBidderStepTaskPrefixView *task, int b)
{
    int stepYieldDelay;
    int bidderIndex;

    gAuction.runtime->progressCounter = 0;
    Auction_ApplyPendingBidderCountTransfers();
    gAuction.runtime->currentBidderId = 0;
    gAuction.runtime->progressThresholdIndex = (s8)b;
    gAuction.runtime->processedThresholdCount = (s8)b;
    gAuction.runtime->bidderProgressActive = 1;
    b = gAuction.runtime->progressThresholdCount - gAuction.runtime->progressThresholdIndex;
    if (b == 0) b = 1;
    stepYieldDelay = _s32_div_f(0xf0, b);
    task->yieldCallback(4);
    do {
        Auction_SnapshotBidderSlotValues();
        task->yieldCallback(stepYieldDelay);
        bidderIndex = 1;
        goto cond;
body:
        Auction_ApplyBidderSlotCountTransfer(bidderIndex, (s8) * (u32 *)(((u8 *)gAuction.runtime) + bidderIndex * 4 + 0x68));
        bidderIndex++;
cond:
        if (bidderIndex < Auction_GetBidderListCount()) goto body;
        Auction_UpdateRankMatchedBidderRequests(gAuction.runtime->progressThresholdIndex, 0);
        Auction_WriteBidderSlotTilemap();
        Auction_WriteFixedOrCopiedSixByTwoTileBlock(1);
        Auction_QueueMainTilemaps();
        task->yieldCallback(4);
        if (Auction_HaveBidderSlotValuesChanged()) Auction_PlaySound(0x8008);
        Auction_ResetBidderSlotSelections();
        gAuction.runtime->progressThresholdIndex = gAuction.runtime->progressThresholdIndex + 1;
        gAuction.runtime->processedThresholdCount = gAuction.runtime->processedThresholdCount + 1;
    } while (gAuction.runtime->progressThresholdIndex < gAuction.runtime->progressThresholdCount);
    gAuction.runtime->bidderProgressActive = 0;
    task->yieldCallback(2);
}
