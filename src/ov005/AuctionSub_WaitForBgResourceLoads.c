#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(u32); } Obj;
extern u8 *gAuctionSub;
extern int MenuGraphics_FinishResourceLoad(u8 *);
extern int MenuGraphics_FinishCharacterLoad(u8 *);
extern int MenuGraphics_FinishTilemapLoad(u8 *);

void AuctionSub_WaitForBgResourceLoads(Obj *p)
{
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(gAuctionSub + 0x48)
            && MenuGraphics_FinishResourceLoad(gAuctionSub + 0x6c)
            && MenuGraphics_FinishCharacterLoad(gAuctionSub + 0x90)
            && MenuGraphics_FinishTilemapLoad(gAuctionSub + 0xb4)
            && MenuGraphics_FinishTilemapLoad(gAuctionSub + 0xdc)
            && MenuGraphics_FinishTilemapLoad(gAuctionSub + 0x104)
            && MenuGraphics_FinishTilemapLoad(gAuctionSub + 0x12c)) {
            return;
        }
        p->cb(1);
    }
}
