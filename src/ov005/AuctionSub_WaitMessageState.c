#include "auction_sub_state.h"

typedef struct AuctionSubTaskView { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
extern AuctionSubState *gAuctionSub;
extern void Text_SetWindowResumeRequest(s32);
extern s32 Obj_GetStateById(void *);

void AuctionSub_WaitMessageState(AuctionSubTaskView *task, s32 targetState)
{
    Text_SetWindowResumeRequest(1);
    for (;;) {
        if (targetState == Obj_GetStateById(gAuctionSub->messageWindowId)) return;
        task->yieldCallback(1);
    }
}
