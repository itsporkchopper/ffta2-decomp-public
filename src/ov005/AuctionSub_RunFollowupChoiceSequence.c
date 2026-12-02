#include "auction_sub_state.h"

typedef struct AuctionSubTaskView { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
extern AuctionSubState *gAuctionSub;
extern void *AuctionSub_RunPendingOutcomeSequence(void);
extern void *AuctionSub_CreateThreeChoiceWindow(s32);
extern s32 AuctionSub_SelectInfoMessageId(void);
extern void *AuctionSub_PrepareInfoWindowsAndMessage(AuctionSubState *, s32, s32);
extern s32 Obj_GetStateById(void *);
extern s32 AuctionSub_RunThreeChoiceWindow(AuctionSubTaskView *, s32, void *);

s32 AuctionSub_RunFollowupChoiceSequence(AuctionSubTaskView *task, s32 a)
{
    void *threeChoiceWindow = AuctionSub_RunPendingOutcomeSequence();
    if (threeChoiceWindow == 0) {
        threeChoiceWindow = AuctionSub_CreateThreeChoiceWindow(a);
        gAuctionSub->messageWindowId = AuctionSub_PrepareInfoWindowsAndMessage(gAuctionSub, AuctionSub_SelectInfoMessageId(), 1);
    }
    for (;;) {
        if (Obj_GetStateById(gAuctionSub->messageWindowId) == 3 && Obj_GetStateById(threeChoiceWindow) == 3) break;
        task->yieldCallback(1);
    }
    return AuctionSub_RunThreeChoiceWindow(task, a, threeChoiceWindow);
}
