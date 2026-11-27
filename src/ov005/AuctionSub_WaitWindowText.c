#include "types.h"

typedef struct S { u8 pad[0x34]; void *p; } S;
typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
extern S *gAuctionSub;
extern void Pad_ClearPressed(void);
extern u32 Pad_GetPressed(void);
extern s32 Obj_GetMessageTextStateById(void *);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, u8, u8);
extern void Touch_ClearFlags(void);
extern void Obj_FindById(void *);
extern void Obj_FastForwardMessageText(void);

void AuctionSub_WaitWindowText(C *c)
{
    u8 x, y;
    u32 r;
    Pad_ClearPressed();
    for (;;) {
        if (Obj_GetMessageTextStateById(gAuctionSub->p) == 8) {
            Pad_ClearPressed();
            return;
        }
        r = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&x, &y) != 0) {
                if (HitRects_HasOtherHitAt(0, x, y) == 0) {
                    Touch_ClearFlags();
                    r = 1;
                }
            }
        }
        if (r & 1) {
            Obj_FindById(gAuctionSub->p);
            Obj_FastForwardMessageText();
        }
        c->cb(1);
    }
}
