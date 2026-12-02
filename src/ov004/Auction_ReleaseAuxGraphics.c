#include "auction_state.h"

extern AuctionControl gAuction;
extern void MenuGraphics_ReleaseSubObjPalette(void *, int);
extern void MenuGraphics_ReleaseSprites(void *, int);
extern void Mem_Free(void *);

void Auction_ReleaseAuxGraphics(void)
{
    if (gAuction.auxGraphics == 0) return;
    MenuGraphics_ReleaseSubObjPalette(&gAuction.auxGraphics->palette, 1);
    MenuGraphics_ReleaseSprites(&gAuction.auxGraphics->sprites, 1);
    Mem_Free(gAuction.auxGraphics);
    gAuction.auxGraphics = 0;
}
