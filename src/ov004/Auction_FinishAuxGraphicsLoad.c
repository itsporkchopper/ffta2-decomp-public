#include "types.h"

typedef struct { u32 a; u8 *auxGraphics; } G;
extern G gAuction;
typedef struct { u8 pad[0xa1]; u8 lo : 4; u8 f : 1; } F;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(int); } C;
extern F *Auction_GetSavedState(void);
extern int MenuGraphics_FinishSpriteLoad(void *);
extern int MenuGraphics_FinishResourceLoad(void *);
extern void MenuGraphics_QueueSubObjTextures(void *);
extern void MenuGraphics_QueueSubObjPalette(void *);
extern int MenuGraphics_PollSpriteTextureTransfer(void *);
extern int MenuGraphics_PollPaletteTransfer(void *);

void Auction_FinishAuxGraphicsLoad(C *task)
{
    if (Auction_GetSavedState()->f) return;
    {
        int one = 1;
        for (;;) {
            if (MenuGraphics_FinishSpriteLoad(gAuction.auxGraphics) && MenuGraphics_FinishResourceLoad(gAuction.auxGraphics + 0x28)) break;
            task->yieldCallback(one);
        }
    }
    MenuGraphics_QueueSubObjTextures(gAuction.auxGraphics);
    MenuGraphics_QueueSubObjPalette(gAuction.auxGraphics + 0x28);
    {
        int one = 1;
        for (;;) {
            if (MenuGraphics_PollSpriteTextureTransfer(gAuction.auxGraphics) && MenuGraphics_PollPaletteTransfer(gAuction.auxGraphics + 0x28)) break;
            task->yieldCallback(one);
        }
    }
}
