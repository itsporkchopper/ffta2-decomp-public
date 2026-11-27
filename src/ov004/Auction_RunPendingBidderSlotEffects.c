#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { s16 x; s16 pad; s32 p4; s32 p8; void (*cb)(int); } Arg;
typedef struct { s32 x; s32 y; s32 busy; s32 st; s32 idx; } E;

extern int Auction_GetBidderListCount(void);
extern u8 *Task_Create(int, void *, int, int);
extern void Auction_RunBidderSlotEffectTask(void);
extern void Auction_PlaySound(int);
extern void Auction_WriteBidderSlotTilemap(void);
extern void Auction_QueueMainTilemaps(void);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void Auction_RunPendingBidderSlotEffects(Arg *arg)
{
    E e[6];
    int any = 0;
    int busy;
    int i;

    i = 0;
    goto c1;
b1:
    e[i].busy = 0;
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    i = 0;
    goto c2;
b2:
    {
        s8 *flags = (s8 *)(gAuction.p + 0x208 + 0x800);
        if (flags[i] != 0) {
            u8 *r;
            flags[i] = 0;
            r = Task_Create(6, Auction_RunBidderSlotEffectTask, 0x800, arg->x);
            *(E **)(r + 8) = &e[i];
            e[i].busy = 1;
            e[i].st = 2;
            e[i].x = 0x30;
            e[i].y = i * 0x1a + 0xe;
            e[i].idx = i;
            any = 1;
        }
    }
    i++;
c2:
    if (i < Auction_GetBidderListCount()) goto b2;
    if (any) Auction_PlaySound(0x4006);
    for (;;) {
        busy = 0;
        i = 0;
        goto c3;
b3:
        if (e[i].busy != 0) busy = 1;
        i++;
c3:
        if (i < Auction_GetBidderListCount()) goto b3;
        if (busy == 0) break;
        arg->cb(1);
    }
    if (any) {
        Auction_WriteBidderSlotTilemap();
        Auction_QueueMainTilemaps();
    }
}
