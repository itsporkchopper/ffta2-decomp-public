#include "types.h"
extern u8 *gAuction;
extern u8 gAuctionFirstBidderId[];
extern void MenuGraphics_QueueSubBgPalette(u8 *p);
extern void MenuGraphics_QueueSubBgCharacters(u8 *p, u32 a);
extern void MenuGraphics_QueueSubBgTilemap(u8 *p, u32 a);
extern BOOL MenuGraphics_PollPaletteTransfer(u8 *p);
extern BOOL MenuGraphics_PollCharacterTransfer(u8 *p);
extern BOOL MenuGraphics_PollTilemapTransfer(u8 *p);
extern s32 Auction_GetBidderListCount(void);
extern u32 Auction_CreateTextObject(u32 a, u32 b, u32 c);
#pragma opt_strength_reduction off
void Auction_UploadMainGraphicsAndCreateText(u8 *task) {
    s32 i;
    MenuGraphics_QueueSubBgPalette(gAuction);
    MenuGraphics_QueueSubBgCharacters(gAuction + 0x24, 0);
    MenuGraphics_QueueSubBgTilemap(gAuction + 0x48, 0);
    MenuGraphics_QueueSubBgTilemap(gAuction + 0x70, 2);
    for (;;) {
        if (MenuGraphics_PollPaletteTransfer(gAuction) != 0
            && MenuGraphics_PollCharacterTransfer(gAuction + 0x24) != 0
            && MenuGraphics_PollTilemapTransfer(gAuction + 0x48) != 0
            && MenuGraphics_PollTilemapTransfer(gAuction + 0x70) != 0) {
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
        *(u32 *)(gAuction + 0x98 + i * 4) = Auction_CreateTextObject(messageId, 2, i * 2 + 10);
    }
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}
