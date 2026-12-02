#include "auction_state.h"

extern AuctionControl gAuction;
extern void MenuGraphics_QueueSubBgTilemapUpdate(void *, int);

void Auction_QueueMainTilemaps(void)
{
    MenuGraphics_QueueSubBgTilemapUpdate(&gAuction.mainGraphics->bg0Tilemap, 0);
    MenuGraphics_QueueSubBgTilemapUpdate(&gAuction.mainGraphics->bg2Tilemap, 2);
}
