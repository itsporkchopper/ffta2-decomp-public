#include "types.h"

extern u8 *gAuctionSub;
extern void MenuGraphics_ReleaseSubBgTilemap(u8 *, u32, u32);

void AuctionSub_ReleaseSubBg0Tilemap(u32 a)
{
    MenuGraphics_ReleaseSubBgTilemap(gAuctionSub + 0x12c, 0, a);
}
