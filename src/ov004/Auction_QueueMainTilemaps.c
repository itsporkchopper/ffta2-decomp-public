#include "types.h"

extern u8 *gAuction;
extern void MenuGraphics_QueueSubBgTilemapUpdate(void *, int);

void Auction_QueueMainTilemaps(void)
{
    MenuGraphics_QueueSubBgTilemapUpdate(gAuction + 0x48, 0);
    MenuGraphics_QueueSubBgTilemapUpdate(gAuction + 0x70, 2);
}
