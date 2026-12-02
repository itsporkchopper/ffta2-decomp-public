#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;

#pragma opt_strength_reduction off
void AuctionSub_DeactivateMatchingSprites(s32 spriteGroupId)
{
    int i = 0;
    u8 z = 0;
    goto cond;
body:
    {
        /* the state block shifted by i sprite entries, so spriteEntries[0] is entry i */
        AuctionSubState *e = (AuctionSubState *)((u8 *)(i * 10) + (u32)gAuctionSub);
        i++;
        if (spriteGroupId == e->spriteEntries[0].groupId) {
            e->spriteEntries[0].active = z;
        }
    }
cond:
    if (i < 0x30) goto body;
}
#pragma opt_strength_reduction reset
