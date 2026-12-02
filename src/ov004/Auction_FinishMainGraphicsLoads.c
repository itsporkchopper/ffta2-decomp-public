#include "auction_state.h"
extern AuctionControl gAuction;
extern BOOL MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *p);
extern BOOL MenuGraphics_FinishCharacterLoad(MenuGraphicsCharacterResource *characters);
extern BOOL MenuGraphics_FinishTilemapLoad(MenuGraphicsTilemapResource *p);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
void Auction_FinishMainGraphicsLoads(u8 *task) {
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(&gAuction.mainGraphics->palette) != 0
            && MenuGraphics_FinishCharacterLoad(&gAuction.mainGraphics->characters) != 0
            && MenuGraphics_FinishTilemapLoad(&gAuction.mainGraphics->bg0Tilemap) != 0
            && MenuGraphics_FinishTilemapLoad(&gAuction.mainGraphics->bg2Tilemap) != 0) {
            break;
        }
        (*(void (**)(u32))(task + 0xc))(1);
    }
    MI_CpuFill8(gAuction.mainGraphics->bg2Tilemap.tilemapData, 0, gAuction.mainGraphics->bg2Tilemap.tilemapByteCount);
}
