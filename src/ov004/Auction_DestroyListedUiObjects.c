#include "auction_state.h"

extern AuctionControl gAuction;
extern void Obj_DestroyById(u8 *);

#pragma opt_strength_reduction off
void Auction_DestroyListedUiObjects(void)
{
    int i = 0;
    goto cond;
body:
    Obj_DestroyById(&gAuction.runtime->listedTextObjectIds[i]);
    i++;
cond:
    if (i < gAuction.runtime->listedTextObjectCount) goto body;
    gAuction.runtime->listedTextObjectCount = 0;
}
