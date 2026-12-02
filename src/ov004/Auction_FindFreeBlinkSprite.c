#include "auction_state.h"

extern AuctionControl gAuction;


AuctionBlinkSprite *Auction_FindFreeBlinkSprite(void)
{
    AuctionAuxGraphics *auxGraphics = gAuction.auxGraphics;
    int i = 0;
    goto cond;
body:
    if (auxGraphics->blinkSprites[i].active == 0) return &auxGraphics->blinkSprites[i];
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
