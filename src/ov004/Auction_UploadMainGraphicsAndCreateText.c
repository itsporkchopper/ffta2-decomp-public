#include "auction_state.h"
extern AuctionControl gAuction;
extern u8 gAuctionFirstBidderId[];
extern void MenuGraphics_QueueSubBgPalette(MenuGraphicsPaletteResource *palette);
extern void MenuGraphics_QueueSubBgCharacters(MenuGraphicsCharacterResource *characters, u32 bgIndex);
extern void MenuGraphics_QueueSubBgTilemap(MenuGraphicsTilemapResource *tilemap, u32 bgIndex);
extern BOOL MenuGraphics_PollPaletteTransfer(MenuGraphicsPaletteResource *palette);
extern BOOL MenuGraphics_PollCharacterTransfer(MenuGraphicsCharacterResource *characters);
extern BOOL MenuGraphics_PollTilemapTransfer(MenuGraphicsTilemapResource *tilemap);
extern s32 Auction_GetBidderListCount(void);
extern u32 Auction_CreateTextObject(u32 messageSelector, u32 gridX, u32 gridY);
#pragma opt_strength_reduction off
void Auction_UploadMainGraphicsAndCreateText(u8 *task) {
    s32 i;
    MenuGraphics_QueueSubBgPalette(&gAuction.mainGraphics->palette);
    MenuGraphics_QueueSubBgCharacters(&gAuction.mainGraphics->characters, 0);
    MenuGraphics_QueueSubBgTilemap(&gAuction.mainGraphics->bg0Tilemap, 0);
    MenuGraphics_QueueSubBgTilemap(&gAuction.mainGraphics->bg2Tilemap, 2);
    for (;;) {
        if (MenuGraphics_PollPaletteTransfer(&gAuction.mainGraphics->palette) != 0
            && MenuGraphics_PollCharacterTransfer(&gAuction.mainGraphics->characters) != 0
            && MenuGraphics_PollTilemapTransfer(&gAuction.mainGraphics->bg0Tilemap) != 0
            && MenuGraphics_PollTilemapTransfer(&gAuction.mainGraphics->bg2Tilemap) != 0) {
            break;
        }
        (*(void (**)(u32))(task + 0xc))(1);
    }
    i = 0;
    goto cond;
body:
    {
        u32 messageSelector = gAuctionFirstBidderId[i];
        u32 messageId = (messageSelector == 0x20) ? 0x32e8 : messageSelector + 0x32c8;
        *(u32 *)(&gAuction.mainGraphics->bidderTextObjectIds[i]) = Auction_CreateTextObject(messageId, 2, i * 2 + 10);
    }
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}
