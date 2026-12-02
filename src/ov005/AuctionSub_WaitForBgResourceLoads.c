#include "auction_sub_state.h"

typedef struct { u8 pad[0xc]; void (*yieldCallback)(u32); } AuctionSubTaskView;
extern AuctionSubState *gAuctionSub;
extern int MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *);
extern int MenuGraphics_FinishCharacterLoad(MenuGraphicsCharacterResource *);
extern int MenuGraphics_FinishTilemapLoad(MenuGraphicsTilemapResource *);

void AuctionSub_WaitForBgResourceLoads(AuctionSubTaskView *task)
{
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(&gAuctionSub->bgPalette)
            && MenuGraphics_FinishResourceLoad(&gAuctionSub->bgPaletteAlt)
            && MenuGraphics_FinishCharacterLoad(&gAuctionSub->bgCharacters)
            && MenuGraphics_FinishTilemapLoad(&gAuctionSub->bg0Tilemap)
            && MenuGraphics_FinishTilemapLoad(&gAuctionSub->bg2Tilemap)
            && MenuGraphics_FinishTilemapLoad(&gAuctionSub->bg2DetailTilemap)
            && MenuGraphics_FinishTilemapLoad(&gAuctionSub->bg0TilemapAlt)) {
            return;
        }
        task->yieldCallback(1);
    }
}
