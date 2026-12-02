#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern void memcpy(u8 *, u8 *, s32);
extern void MenuGraphics_QueueSubBgPaletteUpdate(MenuGraphicsPaletteResource *);

void AuctionSub_CopyIndexedTransferBlock(s32 blockIndex)
{
    AuctionSubState *auctionSub = gAuctionSub;
    memcpy(auctionSub->bgPalette.paletteData + 0x160, auctionSub->bgPaletteAlt.paletteData + blockIndex * 32, 0x20);
    MenuGraphics_QueueSubBgPaletteUpdate(&gAuctionSub->bgPalette);
}
