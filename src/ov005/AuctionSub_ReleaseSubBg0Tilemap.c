#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *, u32, u32);

void AuctionSub_ReleaseSubBg0Tilemap(u32 clearVram)
{
    MenuGraphics_ReleaseSubBgTilemap(&gAuctionSub->bg0TilemapAlt, 0, clearVram);
}
