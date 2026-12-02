#include "auction_state.h"

typedef struct { u8 pad[4]; s8 rankIndex; u8 tail[7]; } Row;
extern AuctionControl gAuction;
typedef struct { s16 taskOrderId; s16 pad; s32 p4; s32 p8; void (*yieldCallback)(int); } AuctionMainTaskAccess;

extern int Auction_GetBidderListCount(void);
extern u8 *Task_Create(int, void *, int, int);
extern void Auction_RunBidderSlotEffectTask(void);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Auction_RunBidderRankEffects(AuctionMainTaskAccess *task)
{
    int f;
    int i;
    u8 slotEffects[120];
    int effectId;
    int rankIndex;

    i = 0;
    goto c1;
b1:
    *(s32 *)((slotEffects + 8u) + i * 20u) = 0;
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    i = 0;
    goto c2;
b2:
    rankIndex = ((Row *)((s32)((u8 *)gAuction.runtime) + 0xa10))[i].rankIndex;
    effectId = -1;
    f = 0;
    if (rankIndex == 0) { effectId = 3; f = 1; }
    if (rankIndex == 1) effectId = 4;
    if (rankIndex == 2) effectId = 5;
    if (effectId >= 0) {
        u8 *createdTask = Task_Create(6, Auction_RunBidderSlotEffectTask, 0x800, task->taskOrderId);
        int off = (s32)(i * 20u);
        *(u8 **)(createdTask + 8) = slotEffects + off;
        *(s32 *)(slotEffects + 8u + off) = 1;
        *(s32 *)(slotEffects + 12u + off) = effectId;
        *(s32 *)(slotEffects + off) = 0x30;
        *(s32 *)(slotEffects + 4u + off) = (s32)(i * 0x1au + 0xeu);
        *(s32 *)(slotEffects + 16u + off) = i;
    }
    *(volatile u8 *)(((u8 *)gAuction.runtime) + 0x8cu + i) = 0;
    if (f) {
        gAuction.runtime->bidderState[i] = 3;
        gAuction.runtime->countdownReload[i] = 0x3c;
        gAuction.runtime->countdown[i] = 0x3c;
        gAuction.runtime->rankEffectPending[i] = 1;
    }
    i++;
c2:
    if (i < Auction_GetBidderListCount()) goto b2;
    for (;;) {
        f = 0;
        i = 0;
        goto c3;
b3:
        if (*(s32 *)((slotEffects + 8u) + i * 20u) != 0) f = 1;
        i++;
c3:
        if (i < Auction_GetBidderListCount()) goto b3;
        if (f == 0) return;
        task->yieldCallback(1);
    }
}
