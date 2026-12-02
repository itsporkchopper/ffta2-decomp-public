#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *, u32, u32);

void AuctionSub_ReleaseBgTilemaps(u32 clearVram)
{
    MenuGraphics_ReleaseSubBgTilemap(&gAuctionSub->bg0Tilemap, 0, clearVram);
    MenuGraphics_ReleaseSubBgTilemap(&gAuctionSub->bg2Tilemap, 2, clearVram);
    MenuGraphics_ReleaseSubBgTilemap(&gAuctionSub->bg2DetailTilemap, 2, clearVram);
    MenuGraphics_ReleaseSubBgTilemap(&gAuctionSub->bg0TilemapAlt, 0, clearVram);
}
