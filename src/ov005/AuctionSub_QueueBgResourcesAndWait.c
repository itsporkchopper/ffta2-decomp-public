#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(u32); } Obj;
extern u8 *gAuctionSub;
extern void MenuGraphics_QueueSubBgPalette(u8 *);
extern void MenuGraphics_QueueSubBgCharacters(u8 *, u32);
extern void MenuGraphics_QueueSubBgTilemap(u8 *, u32);
extern int MenuGraphics_PollPaletteTransfer(u8 *);
extern int MenuGraphics_PollCharacterTransfer(u8 *);
extern int MenuGraphics_PollTilemapTransfer(u8 *);

void AuctionSub_QueueBgResourcesAndWait(Obj *p)
{
    MenuGraphics_QueueSubBgPalette(gAuctionSub + 0x48);
    MenuGraphics_QueueSubBgCharacters(gAuctionSub + 0x90, 0);
    MenuGraphics_QueueSubBgTilemap(gAuctionSub + 0xb4, 0);
    MenuGraphics_QueueSubBgTilemap(gAuctionSub + 0xdc, 2);
    for (;;) {
        if (MenuGraphics_PollPaletteTransfer(gAuctionSub + 0x48)
            && MenuGraphics_PollCharacterTransfer(gAuctionSub + 0x90)
            && MenuGraphics_PollTilemapTransfer(gAuctionSub + 0xb4)
            && MenuGraphics_PollTilemapTransfer(gAuctionSub + 0xdc)) {
            return;
        }
        p->cb(1);
    }
}
