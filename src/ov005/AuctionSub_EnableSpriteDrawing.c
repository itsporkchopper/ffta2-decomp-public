#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;

void AuctionSub_EnableSpriteDrawing(void)
{
    gAuctionSub->spriteDrawingEnabled = 1;
}
