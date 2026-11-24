#include "types.h"

typedef struct { u32 a; u8 *p; } G;
extern G gAuction;
typedef struct { u8 pad[0xa1]; u8 lo : 4; u8 f : 1; } F;
typedef struct { u8 pad[0xc]; void (*cb)(int); } C;
extern F *func_020e89a0(void);
extern int MenuGraphics_FinishSpriteLoad(void *);
extern int MenuGraphics_FinishResourceLoad(void *);
extern void MenuGraphics_QueueSubObjTextures(void *);
extern void MenuGraphics_QueueSubObjPalette(void *);
extern int MenuGraphics_PollSpriteTextureTransfer(void *);
extern int MenuGraphics_PollPaletteTransfer(void *);

void Auction_FinishAuxGraphicsLoad(C *c)
{
    if (func_020e89a0()->f) return;
    {
        int one = 1;
        for (;;) {
            if (MenuGraphics_FinishSpriteLoad(gAuction.p) && MenuGraphics_FinishResourceLoad(gAuction.p + 0x28)) break;
            c->cb(one);
        }
    }
    MenuGraphics_QueueSubObjTextures(gAuction.p);
    MenuGraphics_QueueSubObjPalette(gAuction.p + 0x28);
    {
        int one = 1;
        for (;;) {
            if (MenuGraphics_PollSpriteTextureTransfer(gAuction.p) && MenuGraphics_PollPaletteTransfer(gAuction.p + 0x28)) break;
            c->cb(one);
        }
    }
}
