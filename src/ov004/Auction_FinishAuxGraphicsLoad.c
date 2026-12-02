#include "auction_state.h"

extern AuctionControl gAuction;
#include "save_data.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(int); } AuctionResourceLoaderTaskPrefixView;
extern SaveAuctionState *Auction_GetSavedState(void);
extern int MenuGraphics_FinishSpriteLoad(void *);
extern int MenuGraphics_FinishResourceLoad(void *);
extern void MenuGraphics_QueueSubObjTextures(void *);
extern void MenuGraphics_QueueSubObjPalette(void *);
extern int MenuGraphics_PollSpriteTextureTransfer(void *);
extern int MenuGraphics_PollPaletteTransfer(void *);

void Auction_FinishAuxGraphicsLoad(AuctionResourceLoaderTaskPrefixView *task)
{
    if (((u32)Auction_GetSavedState()->flagBytes[5] << 27) >> 31) return;
    {
        int one = 1;
        for (;;) {
            if (MenuGraphics_FinishSpriteLoad(&gAuction.auxGraphics->sprites) && MenuGraphics_FinishResourceLoad(&gAuction.auxGraphics->palette)) break;
            task->yieldCallback(one);
        }
    }
    MenuGraphics_QueueSubObjTextures(&gAuction.auxGraphics->sprites);
    MenuGraphics_QueueSubObjPalette(&gAuction.auxGraphics->palette);
    {
        int one = 1;
        for (;;) {
            if (MenuGraphics_PollSpriteTextureTransfer(&gAuction.auxGraphics->sprites) && MenuGraphics_PollPaletteTransfer(&gAuction.auxGraphics->palette)) break;
            task->yieldCallback(one);
        }
    }
}
