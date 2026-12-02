#include "pad.h"
#include "auction_sub_state.h"

typedef struct AuctionSubTaskView { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
extern AuctionSubState *gAuctionSub;
extern s32 AuctionSub_SelectInfoMessageId(void);
extern void *AuctionSub_PrepareInfoWindowsAndMessage(AuctionSubState *, s32, s32);
extern s32 Obj_GetStateById(void *);

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, u8, u8);
extern void Touch_ClearFlags(void);
extern void *AuctionSub_CreateThreeChoiceWindow(s32);
extern s32 AuctionSub_RunThreeChoiceWindow(AuctionSubTaskView *, s32, void *);

s32 AuctionSub_RunInitialChoiceSequence(AuctionSubTaskView *task, s32 a)
{
    u8 touchX, touchY;
    u32 pressedKeys;
    s32 elapsedPasses = 0;
    void *threeChoiceWindow;
    gAuctionSub->messageWindowId = AuctionSub_PrepareInfoWindowsAndMessage(gAuctionSub, AuctionSub_SelectInfoMessageId(), 1);
w1:
    if (Obj_GetStateById(gAuctionSub->messageWindowId) != 3) {
        task->yieldCallback(1);
        goto w1;
    }
    Pad_ClearPressed();
    for (;;) {
        pressedKeys = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&touchX, &touchY) != 0) {
                if (HitRects_HasOtherHitAt(0, touchX, touchY) == 0) {
                    pressedKeys = 1;
                    Touch_ClearFlags();
                }
            }
        }
        if (pressedKeys & 3) break;
        if (elapsedPasses++ >= 0x78) break;
        task->yieldCallback(1);
    }
    threeChoiceWindow = AuctionSub_CreateThreeChoiceWindow(a);
w2:
    if (Obj_GetStateById(threeChoiceWindow) != 3) {
        task->yieldCallback(1);
        goto w2;
    }
    return AuctionSub_RunThreeChoiceWindow(task, a, threeChoiceWindow);
}
