#include "types.h"
#pragma opt_strength_reduction off

extern u8 gAuction[];
extern s8 gAuctionSelectedAreaId;
extern s32 Auction_GetEffectiveAssignmentCode(s32);
extern s32 Auction_GetBidderListCount(void);

static inline u32 getadd(void)
{
    return (*(u8 **)(*(u8 **)(gAuction + 8) + 0x964))[0x14];
}

void Auction_AddConfiguredCountToMatchingBidders(void)
{
    u32 add = getadd();
    s32 v = Auction_GetEffectiveAssignmentCode(gAuctionSelectedAreaId);
    s32 i = 0;
    goto c;
b:
    {
        s32 off = i * 0x118;
        u8 *base = *(u8 **)(gAuction + 8);
        { s32 w = ((s8 *)base)[off + 0x127]; if (w == v) {
            s8 *p = (s8 *)(base + 0x126);
            { s32 q = p[off]; q = q + add; p[off] = q; }
        } }
    }
    i++;
c:
    if (i < Auction_GetBidderListCount()) goto b;
}
