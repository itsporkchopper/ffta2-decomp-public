#include "auction_sub_state.h"

extern AuctionSubState *gAuctionSub;
extern void MenuGraphics_ReleaseSubBgPalette(MenuGraphicsPaletteResource *, u32);
extern void MenuGraphics_ReleaseSubBgCharacters(MenuGraphicsCharacterResource *, u32, u32);
extern void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *, u32);

void AuctionSub_ReleasePaletteAndCharacterResources(u32 clearPaletteAndVram)
{
    MenuGraphics_ReleaseSubBgPalette(&gAuctionSub->bgPalette, clearPaletteAndVram);
    MenuGraphics_ReleaseSubBgPalette(&gAuctionSub->bgPaletteAlt, clearPaletteAndVram);
    MenuGraphics_ReleaseSubBgCharacters(&gAuctionSub->bgCharacters, 0, clearPaletteAndVram);
    MenuGraphics_ReleaseSubObjPalette(&gAuctionSub->objPalette, clearPaletteAndVram);
}
