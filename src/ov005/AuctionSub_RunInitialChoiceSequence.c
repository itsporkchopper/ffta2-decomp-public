#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct G { u8 pad[0x34]; void *h; } G;
extern G *gAuctionSub;
extern s32 AuctionSub_SelectInfoMessageId(void);
extern void *AuctionSub_PrepareInfoWindowsAndMessage(G *, s32, s32);
extern s32 Obj_GetStateById(void *);
extern void Pad_ClearPressed(void);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, u8, u8);
extern void Touch_ClearFlags(void);
extern void *AuctionSub_CreateThreeChoiceWindow(s32);
extern s32 AuctionSub_RunThreeChoiceWindow(C *, s32, void *);

s32 AuctionSub_RunInitialChoiceSequence(C *c, s32 a)
{
    u8 x, y;
    u32 r;
    s32 n = 0;
    void *p;
    gAuctionSub->h = AuctionSub_PrepareInfoWindowsAndMessage(gAuctionSub, AuctionSub_SelectInfoMessageId(), 1);
w1:
    if (Obj_GetStateById(gAuctionSub->h) != 3) {
        c->cb(1);
        goto w1;
    }
    Pad_ClearPressed();
    for (;;) {
        r = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&x, &y) != 0) {
                if (HitRects_HasOtherHitAt(0, x, y) == 0) {
                    r = 1;
                    Touch_ClearFlags();
                }
            }
        }
        if (r & 3) break;
        if (n++ >= 0x78) break;
        c->cb(1);
    }
    p = AuctionSub_CreateThreeChoiceWindow(a);
w2:
    if (Obj_GetStateById(p) != 3) {
        c->cb(1);
        goto w2;
    }
    return AuctionSub_RunThreeChoiceWindow(c, a, p);
}
