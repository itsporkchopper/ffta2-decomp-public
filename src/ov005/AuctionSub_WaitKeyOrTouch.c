#include "pad.h"

typedef struct AuctionSubTaskView { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;


extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, u8, u8);
extern void Touch_ClearFlags(void);

void AuctionSub_WaitKeyOrTouch(AuctionSubTaskView *task)
{
    u8 touchX, touchY;
    u32 pressedKeys;
    Pad_ClearPressed();
    Touch_ClearFlags();
    for (;;) {
        pressedKeys = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&touchX, &touchY) != 0) {
                if (HitRects_HasOtherHitAt(0, touchX, touchY) == 0) {
                    Touch_ClearFlags();
                    pressedKeys = 1;
                }
            }
        }
        if (pressedKeys & 3) return;
        task->yieldCallback(1);
    }
}
