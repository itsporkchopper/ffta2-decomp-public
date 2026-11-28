#include "types.h"

typedef struct { u32 mainGraphicsRequestsAddress; u32 auxGraphicsRequestsAddress; u8 *auctionRuntime; } AuctionBidderStepGlobalPrefixView;
extern AuctionBidderStepGlobalPrefixView gAuction;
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

    *(u32 *)(gAuction.auctionRuntime + 0x60) = 0;
    Auction_ApplyPendingBidderCountTransfers();
    *(u8 *)(gAuction.auctionRuntime + 0x96c) = 0;
    *(s8 *)(gAuction.auctionRuntime + 0x96d) = (s8)b;
    *(s8 *)(gAuction.auctionRuntime + 0x96e) = (s8)b;
    *(u8 *)(gAuction.auctionRuntime + 0x96f) = 1;
    b = *(s32 *)(gAuction.auctionRuntime + 0xcc) - *(s8 *)(gAuction.auctionRuntime + 0x96d);
    if (b == 0) b = 1;
    stepYieldDelay = _s32_div_f(0xf0, b);
    task->yieldCallback(4);
    do {
        Auction_SnapshotBidderSlotValues();
        task->yieldCallback(stepYieldDelay);
        bidderIndex = 1;
        goto cond;
body:
        Auction_ApplyBidderSlotCountTransfer(bidderIndex, (s8) * (u32 *)(gAuction.auctionRuntime + bidderIndex * 4 + 0x68));
        bidderIndex++;
cond:
        if (bidderIndex < Auction_GetBidderListCount()) goto body;
        Auction_UpdateRankMatchedBidderRequests(*(s8 *)(gAuction.auctionRuntime + 0x96d), 0);
        Auction_WriteBidderSlotTilemap();
        Auction_WriteFixedOrCopiedSixByTwoTileBlock(1);
        Auction_QueueMainTilemaps();
        task->yieldCallback(4);
        if (Auction_HaveBidderSlotValuesChanged()) Auction_PlaySound(0x8008);
        Auction_ResetBidderSlotSelections();
        *(s8 *)(gAuction.auctionRuntime + 0x96d) = *(s8 *)(gAuction.auctionRuntime + 0x96d) + 1;
        *(s8 *)(gAuction.auctionRuntime + 0x96e) = *(s8 *)(gAuction.auctionRuntime + 0x96e) + 1;
    } while (*(s8 *)(gAuction.auctionRuntime + 0x96d) < *(s32 *)(gAuction.auctionRuntime + 0xcc));
    *(u8 *)(gAuction.auctionRuntime + 0x96f) = 0;
    task->yieldCallback(2);
}
