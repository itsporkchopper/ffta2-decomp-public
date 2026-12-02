#include "auction_state.h"
#pragma opt_strength_reduction off

extern AuctionControl gAuction;
extern s8 gAuctionSelectedAreaId;
extern s32 Auction_GetEffectiveAssignmentCode(s32);
extern s32 Auction_GetBidderListCount(void);

static inline u32 getadd(void)
{
    return (gAuction.runtime->actionChoiceData)[0x14];
}

void Auction_AddConfiguredCountToMatchingBidders(void)
{
    u32 configuredCount = getadd();
    s32 assignedBidderId = Auction_GetEffectiveAssignmentCode(gAuctionSelectedAreaId);
    s32 i = 0;
    goto c;
b:
    {
        s32 entryOffset = i * 0x118;
        u8 *stateBuffer = ((u8 *)gAuction.runtime);
        { s32 bidderId = ((s8 *)stateBuffer)[entryOffset + 0x127]; if (bidderId == assignedBidderId) {
            s8 *p = (s8 *)(stateBuffer + 0x126);
            { s32 settledCount = p[entryOffset]; settledCount = settledCount + configuredCount; p[entryOffset] = settledCount; }
        } }
    }
    i++;
c:
    if (i < Auction_GetBidderListCount()) goto b;
}
