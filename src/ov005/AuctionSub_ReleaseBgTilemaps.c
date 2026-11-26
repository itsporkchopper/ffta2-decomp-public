#include "types.h"

extern u8 *gAuctionSub;
extern void MenuGraphics_ReleaseSubBgTilemap(u8 *, u32, u32);

void AuctionSub_ReleaseBgTilemaps(u32 a)
{
    MenuGraphics_ReleaseSubBgTilemap(gAuctionSub + 0xb4, 0, a);
    MenuGraphics_ReleaseSubBgTilemap(gAuctionSub + 0xdc, 2, a);
    MenuGraphics_ReleaseSubBgTilemap(gAuctionSub + 0x104, 2, a);
    MenuGraphics_ReleaseSubBgTilemap(gAuctionSub + 0x12c, 0, a);
}
