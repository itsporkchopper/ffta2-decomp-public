#include "pad.h"
#include "auction_sub_state.h"
#include "obj_window.h"
typedef struct AuctionSubTaskView { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
extern AuctionSubState *gAuctionSub;

extern s32 Obj_GetMessageTextStateById(s32 windowId);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, u8, u8);
extern void Touch_ClearFlags(void);
extern ObjWindow *Obj_FindById(s32 objectId);
extern void Obj_FastForwardMessageText(ObjMessageWindow *window);

void AuctionSub_WaitWindowText(AuctionSubTaskView *task)
{
    u8 touchX, touchY;
    u32 pressedKeys;
    Pad_ClearPressed();
    for (;;) {
        if (Obj_GetMessageTextStateById((s32)gAuctionSub->messageWindowId) == 8) {
            Pad_ClearPressed();
            return;
        }
        pressedKeys = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&touchX, &touchY) != 0) {
                if (HitRects_HasOtherHitAt(0, touchX, touchY) == 0) {
                    Touch_ClearFlags();
                    pressedKeys = 1;
                }
            }
        }
        if (pressedKeys & 1) {
            Obj_FastForwardMessageText(
                (ObjMessageWindow *)Obj_FindById((s32)gAuctionSub->messageWindowId));
        }
        task->yieldCallback(1);
    }
}
