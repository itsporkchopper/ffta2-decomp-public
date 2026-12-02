#include "auction_sub_state.h"

typedef struct { u8 pad[0xc]; void (*yieldCallback)(u32); } AuctionSubTaskView;
extern AuctionSubState *gAuctionSub;
extern void MenuGraphics_QueueSubBgPalette(MenuGraphicsPaletteResource *);
extern void MenuGraphics_QueueSubBgCharacters(MenuGraphicsCharacterResource *, u32);
extern void MenuGraphics_QueueSubBgTilemap(MenuGraphicsTilemapResource *, u32);
extern int MenuGraphics_PollPaletteTransfer(MenuGraphicsPaletteResource *);
extern int MenuGraphics_PollCharacterTransfer(MenuGraphicsCharacterResource *);
extern int MenuGraphics_PollTilemapTransfer(MenuGraphicsTilemapResource *);

void AuctionSub_QueueBgResourcesAndWait(AuctionSubTaskView *task)
{
    MenuGraphics_QueueSubBgPalette(&gAuctionSub->bgPalette);
    MenuGraphics_QueueSubBgCharacters(&gAuctionSub->bgCharacters, 0);
    MenuGraphics_QueueSubBgTilemap(&gAuctionSub->bg0Tilemap, 0);
    MenuGraphics_QueueSubBgTilemap(&gAuctionSub->bg2Tilemap, 2);
    for (;;) {
        if (MenuGraphics_PollPaletteTransfer(&gAuctionSub->bgPalette)
            && MenuGraphics_PollCharacterTransfer(&gAuctionSub->bgCharacters)
            && MenuGraphics_PollTilemapTransfer(&gAuctionSub->bg0Tilemap)
            && MenuGraphics_PollTilemapTransfer(&gAuctionSub->bg2Tilemap)) {
            return;
        }
        task->yieldCallback(1);
    }
}
