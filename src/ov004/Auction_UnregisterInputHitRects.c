#include "auction_state.h"

extern AuctionControl gAuction;
extern void HitRects_Unregister(void *);

void Auction_UnregisterInputHitRects(void)
{
    HitRects_Unregister(gAuction.runtime->hitRects);
}
