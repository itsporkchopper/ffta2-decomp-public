#include "auction_sub_state.h"

typedef struct AuctionSubTaskView { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionSubTaskView;
extern AuctionSubState *gAuctionSub;
extern void Sound_PlayMenuEffect(s32);

void AuctionSub_ApplyDisplayedValueDeduction(AuctionSubTaskView *task, s32 remainingDeduction, s32 deductionPerStep)
{
w:
    if (remainingDeduction != 0) {
        s32 remainingAfterStep = remainingDeduction - deductionPerStep;
        if (remainingAfterStep >= 0) {
            gAuctionSub->availableBalance -= deductionPerStep;
            remainingDeduction = remainingAfterStep;
            task->yieldCallback(1);
            goto w;
        } else {
            gAuctionSub->availableBalance -= remainingDeduction;
            task->yieldCallback(1);
            remainingDeduction = 0;
            goto w;
        }
    }
    Sound_PlayMenuEffect(0x15);
    task->yieldCallback(8);
}
