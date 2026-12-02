#include "auction_state.h"

extern AuctionControl gAuction;

typedef struct { u8 pad[0x2e]; u8 chancePercent; u8 pad2[1]; } BidderTableRecord;
extern int Auction_GetBidderListCount(void);
extern u32 Rand_NextU32(int);

#pragma opt_strength_reduction off
void Auction_InitializeBidderCountdowns(void)
{
    int thresholdSpan;
    u32 randomValue;
    u8 chancePercent;
    int maxExtraCountdown;
    int i;
    BidderTableRecord *bidderTable;
    int thresholdIndex;

    bidderTable = ((BidderTableRecord *)gAuction.runtime->bidderData);
    if (gAuction.runtime->progressThresholdIndex >= gAuction.runtime->progressThresholdCount) return;
    (gAuction.runtime->spriteStates)[0].requestedAnimationId = 0;
    thresholdIndex = gAuction.runtime->progressThresholdIndex;
    thresholdSpan = *(s32 *)(((u8 *)gAuction.runtime) + (thresholdIndex + 1) * 4 + 0xf0) - gAuction.runtime->roundTickThresholds[thresholdIndex];
    maxExtraCountdown = thresholdSpan * 3 / 4 - 30;
    if (maxExtraCountdown < 0) maxExtraCountdown = 0;
    i = 1;
    goto cond;
body:
    chancePercent = bidderTable[*(s8 *)(((u8 *)gAuction.runtime) + i * 0x118 + 0x127)].chancePercent;
    gAuction.runtime->bidderChancePercent[i] = chancePercent;
    gAuction.runtime->countdownReload[i] = 0x1e;
    randomValue = Rand_NextU32(0);
    if (randomValue % 100 < chancePercent) {
        ((s32 *)(gAuction.runtime->countdownReload))[i] += maxExtraCountdown * chancePercent / 100;
    }
    gAuction.runtime->bidderState[i] = 4;
    gAuction.runtime->queuedBidderState[i] = -1;
    gAuction.runtime->rankEffectPending[i] = 0;
    (gAuction.runtime->spriteStates)[i].requestedAnimationId = 0;
    gAuction.runtime->countdown[i] = gAuction.runtime->countdownReload[i];
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}
