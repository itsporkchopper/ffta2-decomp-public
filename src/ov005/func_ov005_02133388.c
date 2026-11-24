#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(u32); } Obj;
extern u8 *gAuctionSub;
extern int MenuGraphics_FinishResourceLoad(u8 *);
extern int func_02101f58(u8 *);
extern int func_021022bc(u8 *);

void func_ov005_02133388(Obj *p)
{
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(gAuctionSub + 0x48)
            && MenuGraphics_FinishResourceLoad(gAuctionSub + 0x6c)
            && func_02101f58(gAuctionSub + 0x90)
            && func_021022bc(gAuctionSub + 0xb4)
            && func_021022bc(gAuctionSub + 0xdc)
            && func_021022bc(gAuctionSub + 0x104)
            && func_021022bc(gAuctionSub + 0x12c)) {
            return;
        }
        p->cb(1);
    }
}
