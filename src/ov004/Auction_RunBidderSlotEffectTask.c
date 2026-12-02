#include "auction_state.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off

extern AuctionControl gAuction;
typedef struct { s32 x; s32 y; s32 busy; s32 effectId; s32 bidderIndex; } AuctionSlotEffectView;
typedef struct { u32 pad[2]; AuctionSlotEffectView *effect; void (*yieldCallback)(int); } AuctionSlotEffectTaskView;

extern int Auction_CreateAndStartEffect(int, int);
extern s32 Thread_CallWithTemporaryStack(void *callback, u32 *stackBase, u32 stackBytes, u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void MTX_Identity43_(void *);
extern void MTX_TransApply43(void *, void *, int, int, int);
extern void MTX_ScaleApply43(void *, void *, int, int, int);
extern int Efx_GetHandleStatus(int);

void Auction_RunBidderSlotEffectTask(AuctionSlotEffectTaskView *task)
{
    u8 mat[48];
    int y;
    int x;
    int k;
    u8 *m;
    AuctionSlotEffectView *effect;
    int effectHandle;
    int one;
    int positionXFx12;
    int positionYFx12;
    effect = task->effect;
    effectHandle = Thread_CallWithTemporaryStack(Auction_CreateAndStartEffect, gAuction.runtime->effectStack, 0x2000, effect->effectId, (u32)mat, 0, 0);
    positionXFx12 = (s32)((u32)effect->x << 12);
    positionYFx12 = (s32)((u32)effect->y << 12);
    for (;;) {
        one = 1; m = mat; k = -100;
        x = positionXFx12 / 100;
        y = (s32)(0u - (u32)positionYFx12) / 100;
        MTX_Identity43_(m);
        MTX_TransApply43(m, m, x, y, k);
        MTX_ScaleApply43(m, m, 0x1000, 0x1000, 0x1000);
        if (Efx_GetHandleStatus(effectHandle) == 0) break;
        task->yieldCallback(one);
    }
    effect->busy = 0;
    if (effect->effectId == 2) {
        s32 n = effect->bidderIndex;
        u8 *c = (u8 *)(n * 0x118);
        int v;
        c = *(u8 **)((s32)((u8 *)gAuction.runtime) + 0x120 + (s32)c);
        v = *c + 1;
        if (v > 0xff) v = 0xff;
        *c = v;
    }
}
