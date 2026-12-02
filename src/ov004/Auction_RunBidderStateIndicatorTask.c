#include "auction_state.h"

extern AuctionControl gAuction;
typedef struct { u32 pad[3]; void (*cb)(int); } A;
typedef struct { s32 indicatorTask; s32 slotIndex; s32 f8; s32 holdFrames; s32 f10; s32 stopRequested; } AuctionBidderIndicatorTaskRecordView;
typedef struct { u32 pad[2]; AuctionBidderIndicatorTaskRecordView *record; void (*yieldCallback)(int); } AuctionRecordTaskView;

#pragma opt_propagation off
extern int MenuGraphics_CreatePairedKeyVisualTask(s16, s16, s32);
extern int MenuGraphics_PollKeyedVisualPhaseComplete(int);
extern void MenuGraphics_StartKeyedVisualExitPhase(int);
extern void MenuGraphics_RequestKeyedVisualRemovalByKey(int);

void Auction_RunBidderStateIndicatorTask(AuctionRecordTaskView *task)
{
    AuctionBidderIndicatorTaskRecordView *record = task->record;
    int keyedVisualHandle;
    int i;

    {
    s32 k;
    s32 slotIndex;
    s32 b;
    s32 x;
    k = 0x1a;
    b = record->f8;
    x = (b == 3) ? 0x18 : 0x20;
    slotIndex = record->slotIndex;
    keyedVisualHandle = MenuGraphics_CreatePairedKeyVisualTask(x + ((u32)(slotIndex + 1) << 31 >> 28), slotIndex * k + 0x34, b);}
    for (;;) {
        if (MenuGraphics_PollKeyedVisualPhaseComplete(keyedVisualHandle) == 1) break;
        if (record->stopRequested != 0) break;
        task->yieldCallback(1);
    }
    if (gAuction.runtime->roundExitChoice == 0) {
        i = 0;
        goto cond;
body:
        if (record->stopRequested != 0) goto out;
        task->yieldCallback(1);
        i++;
cond:
        if (i < record->holdFrames) goto body;
out:
        MenuGraphics_StartKeyedVisualExitPhase(keyedVisualHandle);
        for (;;) {
            if (MenuGraphics_PollKeyedVisualPhaseComplete(keyedVisualHandle) == 1) break;
            if (record->stopRequested != 0) break;
            task->yieldCallback(1);
        }
    }
    MenuGraphics_RequestKeyedVisualRemovalByKey(keyedVisualHandle);
    record->indicatorTask = 0;
}
