#include "auction_state.h"

extern AuctionControl gAuction;
typedef struct { s16 taskOrderId; s16 pad; s32 p4; s32 p8; void (*yieldCallback)(int); } AuctionMainTaskAccess;
typedef struct { s32 x; s32 y; s32 busy; s32 effectId; s32 bidderIndex; } AuctionSlotEffectView;

extern int Auction_GetBidderListCount(void);
extern u8 *Task_Create(int, void *, int, int);
extern void Auction_RunBidderSlotEffectTask(void);
extern void Auction_PlaySound(int);
extern void Auction_WriteBidderSlotTilemap(void);
extern void Auction_QueueMainTilemaps(void);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void Auction_RunPendingBidderSlotEffects(AuctionMainTaskAccess *task)
{
    AuctionSlotEffectView slotEffects[6];
    int anyStarted = 0;
    int anyBusy;
    int i;

    i = 0;
    goto c1;
b1:
    slotEffects[i].busy = 0;
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    i = 0;
    goto c2;
b2:
    {
        s8 *pendingEffectFlags = (s8 *)(gAuction.runtime->pendingSlotEffects);
        if (pendingEffectFlags[i] != 0) {
            u8 *createdTask;
            pendingEffectFlags[i] = 0;
            createdTask = Task_Create(6, Auction_RunBidderSlotEffectTask, 0x800, task->taskOrderId);
            *(AuctionSlotEffectView **)(createdTask + 8) = &slotEffects[i];
            slotEffects[i].busy = 1;
            slotEffects[i].effectId = 2;
            slotEffects[i].x = 0x30;
            slotEffects[i].y = i * 0x1a + 0xe;
            slotEffects[i].bidderIndex = i;
            anyStarted = 1;
        }
    }
    i++;
c2:
    if (i < Auction_GetBidderListCount()) goto b2;
    if (anyStarted) Auction_PlaySound(0x4006);
    for (;;) {
        anyBusy = 0;
        i = 0;
        goto c3;
b3:
        if (slotEffects[i].busy != 0) anyBusy = 1;
        i++;
c3:
        if (i < Auction_GetBidderListCount()) goto b3;
        if (anyBusy == 0) break;
        task->yieldCallback(1);
    }
    if (anyStarted) {
        Auction_WriteBidderSlotTilemap();
        Auction_QueueMainTilemaps();
    }
}
