#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
extern void Pad_ClearPressed(void);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, u8, u8);
extern void Touch_ClearFlags(void);

void AuctionSub_WaitKeyOrTouch(C *c)
{
    u8 x, y;
    u32 r;
    Pad_ClearPressed();
    Touch_ClearFlags();
    for (;;) {
        r = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&x, &y) != 0) {
                if (HitRects_HasOtherHitAt(0, x, y) == 0) {
                    Touch_ClearFlags();
                    r = 1;
                }
            }
        }
        if (r & 3) return;
        c->cb(1);
    }
}
