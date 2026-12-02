#include "auction_state.h"
extern AuctionControl gAuction;
extern void Obj_DestroyById(void *objectIdAddress);
extern s32 Auction_GetBidderListCount(void);
extern void MenuGraphics_ReleaseSubBgPalette(MenuGraphicsPaletteResource *palette, u32 clearPalette);
extern void MenuGraphics_ReleaseSubBgCharacters(MenuGraphicsCharacterResource *characters, u32 bgIndex, u32 clearVram);
extern void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *tilemap, u32 bgIndex, u32 clearVram);
extern void Mem_Free(void *ptr);
#pragma opt_strength_reduction off
void Auction_ReleaseMainGraphics(void) {
    s32 i = 0;
    goto cond;
body:
    Obj_DestroyById(&gAuction.mainGraphics->bidderTextObjectIds[i]);
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
    if (gAuction.mainGraphics->recordTextObjectId != -1) {
        Obj_DestroyById(&gAuction.mainGraphics->recordTextObjectId);
    }
    MenuGraphics_ReleaseSubBgPalette(&gAuction.mainGraphics->palette, 1);
    MenuGraphics_ReleaseSubBgCharacters(&gAuction.mainGraphics->characters, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(&gAuction.mainGraphics->bg0Tilemap, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(&gAuction.mainGraphics->bg2Tilemap, 2, 1);
    Mem_Free(gAuction.mainGraphics);
    gAuction.mainGraphics = 0;
}
