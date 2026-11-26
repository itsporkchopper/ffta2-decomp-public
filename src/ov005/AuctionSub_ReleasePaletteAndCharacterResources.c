#include "types.h"

extern u8 *gAuctionSub;
extern void MenuGraphics_ReleaseSubBgPalette(u8 *, u32);
extern void MenuGraphics_ReleaseSubBgCharacters(u8 *, u32, u32);
extern void MenuGraphics_ReleaseSubObjPalette(u8 *, u32);

void AuctionSub_ReleasePaletteAndCharacterResources(u32 a)
{
    MenuGraphics_ReleaseSubBgPalette(gAuctionSub + 0x48, a);
    MenuGraphics_ReleaseSubBgPalette(gAuctionSub + 0x6c, a);
    MenuGraphics_ReleaseSubBgCharacters(gAuctionSub + 0x90, 0, a);
    MenuGraphics_ReleaseSubObjPalette(gAuctionSub + 0x188, a);
}
