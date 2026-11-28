#include "types.h"

extern void Auction_InitializeBidderSlots(void);
extern void Auction_AddConfiguredCountToMatchingBidders(void);
extern void Auction_LoadRecordProgressThresholds(int);
extern void Auction_ResetBidderSchedulingState(void);
extern void Auction_CreateBidderSpriteContexts(int);
extern void Auction_RunBidderStepsAndPresentResult(int, int, int);
extern void Auction_WaitAndReleaseBidderSpriteContexts(int);
extern s8 gAuctionSelectedAreaId;

void Auction_RunBidderSequenceWithSpriteContexts(int a, int b, int c)
{
    *(volatile u16 *)0x4000304 |= 0x8000;
    if (b == 0xac21) {
        Auction_InitializeBidderSlots();
        Auction_AddConfiguredCountToMatchingBidders();
        Auction_LoadRecordProgressThresholds(gAuctionSelectedAreaId);
    }
    Auction_ResetBidderSchedulingState();
    Auction_CreateBidderSpriteContexts(a);
    Auction_RunBidderStepsAndPresentResult(a, b, c);
    Auction_WaitAndReleaseBidderSpriteContexts(a);
    *(volatile u16 *)0x4000304 &= ~0x8000;
}
