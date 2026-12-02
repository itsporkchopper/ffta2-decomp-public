#include "auction_state.h"

extern AuctionControl gAuction;
extern s8 gAuctionSelectedAreaId;

extern int Auction_GetBidderListCount(void);
extern void Auction_BuildBidderOrderWithRandomTies(void);
extern int Auction_FindBidderOrderTieStart(int);

#define P (((u8 *)gAuction.runtime))

#pragma opt_strength_reduction off
void Auction_UpdateRankMatchedBidderRequests(u32 progressThresholdIndex, AuctionProgressCounterPair *progressCounters)
{
/*D*/
    u8 *progressRecord;
    int rank;
    int i;
    int bidderId;
    int requiredRank;
    int rankMatched;
    int bidderIndex;
/*E*/

    progressRecord = *(u8 **)(P + 0x954) + gAuctionSelectedAreaId * 0x1c;
    Auction_BuildBidderOrderWithRandomTies();
    i = 0;
    goto cond;
body:
    bidderId = *(s8 *)(P + i * 8 + 0x924);
    rank = Auction_FindBidderOrderTieStart(bidderId) + 1;
    bidderIndex = 0;
    goto c2;
b2:
    if ((s8)bidderId == *(s8 *)(P + bidderIndex * 0x118 + 0x127)) goto d2;
    bidderIndex++;
c2:
    if (bidderIndex < Auction_GetBidderListCount()) goto b2;
d2:
    *(u8 *)(P + bidderIndex + 0xa08) = 0;
    *(u8 *)(P + bidderIndex * 12 + 0xa14) = rank - 1;
    rankMatched = 0;
    switch (progressThresholdIndex) {
    case 0: if (progressRecord[0xa] != 0 && (requiredRank = progressRecord[0x12]) != 0) { if (requiredRank == rank) rankMatched = 1; } break;
    case 1: if (progressRecord[0xb] != 0 && (requiredRank = progressRecord[0x13]) != 0) { if (requiredRank == rank) rankMatched = 1; } break;
    case 2: if (progressRecord[0xc] != 0 && (requiredRank = progressRecord[0x14]) != 0) { if (requiredRank == rank) rankMatched = 1; } break;
    case 3: if (progressRecord[0xd] != 0 && (requiredRank = progressRecord[0x15]) != 0) { if (requiredRank == rank) rankMatched = 1; } break;
    case 4: if (progressRecord[0xe] != 0 && (requiredRank = progressRecord[0x16]) != 0) { if (requiredRank == rank) rankMatched = 1; } break;
    case 5: if (progressRecord[0xf] != 0 && (requiredRank = progressRecord[0x17]) != 0) { if (requiredRank == rank) rankMatched = 1; } break;
    case 6: if (progressRecord[0x10] != 0 && (requiredRank = progressRecord[0x18]) != 0) { if (requiredRank == rank) rankMatched = 1; } break;
    case 7: if (progressRecord[0x11] != 0 && (requiredRank = progressRecord[0x19]) != 0) { if (requiredRank == rank) rankMatched = 1; } break;
    }
    if (rankMatched == 0) goto next;
    if (bidderIndex == 0 && *(s32 *)(P + 0x9f0) != 0) goto next;
    if (*(s32 *)(P + 0x9f0) != 0) {
        u8 *c = (u8 *)(bidderIndex * 0x118); c = *(u8 **)((s32)P + 0x120 + (s32)c);
        requiredRank = *c + 1;
        if (requiredRank > 0xff) requiredRank = 0xff;
        *c = requiredRank;
    }
    *(u8 *)(P + bidderIndex + 0xa08) = 1;
    if (bidderIndex == 0 && progressCounters != 0) {
        progressCounters->count++;
        if (progressCounters->count > 999) progressCounters->count = 999;
    }
next:
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}
