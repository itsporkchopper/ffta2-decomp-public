#include "auction_state.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct { s32 indicatorTask; s32 pad[4]; s32 stopRequested; } AuctionBidderIndicatorTaskRecordView;
typedef struct { u8 pad0[0x9a0]; s32 f9a0; u8 pad1[0xa58 - 0x9a4]; AuctionBidderIndicatorTaskRecordView bidderIndicatorTaskRecords[32]; } D0;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } AuctionTaskCallbackView;

extern AuctionControl gAuction;
extern void Auction_UnregisterInputHitRects(void);
extern void Auction_SetSpriteUpdatesPaused(s32);
extern void Task_Pause(s32);
extern void Task_Resume(s32);
extern void MenuGraphics_SetKeyedVisualTasksPaused(s32);
extern s32 Auction_ShowRoundExitChoiceMessage(AuctionTaskCallbackView *, s32, s32);
extern void Efx_RequestHandleRelease(s32);
extern void Auction_WaitForBidderTaskListEmpty(AuctionTaskCallbackView *);
extern void Auction_RegisterInputHitRects(void);

s32 Auction_HandleRoundExitChoiceInput(AuctionTaskCallbackView *task, u32 keys)
{
    s32 choiceResult;
    s32 i;
    if (!(keys & 8)) return 0;
    Auction_UnregisterInputHitRects();
    Auction_SetSpriteUpdatesPaused(1);
    gAuction.runtime->unk_09a0 = 1;
    Task_Pause(gAuction.runtime->effectUpdateTask);
    Task_Pause(gAuction.runtime->projectionTask);
    i = 0;
    goto c1;
b1:
    {
        s32 recordByteOffset = i * 0x18;
        AuctionBidderIndicatorTaskRecordView *taskRecords = ((D0 *)gAuction.runtime)->bidderIndicatorTaskRecords;
        s32 indicatorTask = ((AuctionBidderIndicatorTaskRecordView *)((u8 *)taskRecords + recordByteOffset))->indicatorTask;
        if (indicatorTask != 0) Task_Pause(indicatorTask);
    }
    i++;
c1:
    if (i < 32) goto b1;
    MenuGraphics_SetKeyedVisualTasksPaused(1);
    choiceResult = Auction_ShowRoundExitChoiceMessage(task, 0xabe5, 0x40);
    Auction_SetSpriteUpdatesPaused(0);
    gAuction.runtime->unk_09a0 = 0;
    Task_Resume(gAuction.runtime->effectUpdateTask);
    Task_Resume(gAuction.runtime->projectionTask);
    MenuGraphics_SetKeyedVisualTasksPaused(0);
    if (choiceResult != 0) {
        if (gAuction.runtime->rankEffectHandle != 0) {
            Efx_RequestHandleRelease(gAuction.runtime->rankEffectHandle);
            gAuction.runtime->rankEffectHandle = 0;
        }
        task->yieldCallback(2);
        i = 0;
        goto c2;
b2:
        {
            s32 recordByteOffset = i * 0x18;
            D0 *d = (D0 *)((u8 *)gAuction.runtime + recordByteOffset);
            if (d->bidderIndicatorTaskRecords[0].indicatorTask != 0) {
                d->bidderIndicatorTaskRecords[0].stopRequested = 1;
                Task_Resume(((D0 *)((u8 *)gAuction.runtime + recordByteOffset))->bidderIndicatorTaskRecords[0].indicatorTask);
            }
        }
        i++;
c2:
        if (i < 32) goto b2;
        Auction_WaitForBidderTaskListEmpty(task);
    } else {
        i = 0;
        goto c3;
b3:
        {
            s32 recordByteOffset = i * 0x18;
        AuctionBidderIndicatorTaskRecordView *taskRecords = ((D0 *)gAuction.runtime)->bidderIndicatorTaskRecords;
        s32 indicatorTask = ((AuctionBidderIndicatorTaskRecordView *)((u8 *)taskRecords + recordByteOffset))->indicatorTask;
            if (indicatorTask != 0) Task_Resume(indicatorTask);
        }
        i++;
c3:
        if (i < 32) goto b3;
    }
    *(s32 *)((u8 *)gAuction.runtime + 0x9f0) = choiceResult;
    Auction_RegisterInputHitRects();
    return choiceResult;
}
