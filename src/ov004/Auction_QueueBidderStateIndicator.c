#include "auction_state.h"

extern AuctionControl gAuction;
typedef struct { s16 x; } Arg;

extern u8 *Task_Create(int, void *, int, int);
extern void Auction_RunBidderStateIndicatorTask(void);

#pragma opt_propagation off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void Auction_QueueBidderStateIndicator(Arg *arg, int key, int c, int d)
{
    int i;
    int entryOffset;
    u8 *createdTask;

    i = 0;
    goto c1;
b1:
    if (*(u32 *)(((u8 *)gAuction.runtime) + i * 0x18 + 0xa58) != 0) {
        if (key == *(s32 *)(((u8 *)gAuction.runtime) + i * 0x18 + 0xa5c)) *(u32 *)(((u8 *)gAuction.runtime) + i * 0x18 + 0xa6c) = 1;
    }
    i++;
c1:
    if (i < 0x20) goto b1;
    i = 0;
    goto c2;
b2:
    if (*(u32 *)(((u8 *)gAuction.runtime) + i * 0x18 + 0xa58) == 0) goto d2;
    i++;
c2:
    if (i < 0x20) goto b2;
d2:
    entryOffset = i * 0x18;
    *(s32 *)(((u8 *)gAuction.runtime) + entryOffset + 0xa5c) = key;
    *(u32 *)(((u8 *)gAuction.runtime) + entryOffset + 0xa6c) = 0;
    createdTask = Task_Create(6, Auction_RunBidderStateIndicatorTask, 0x1000, arg->x);
    *(u8 **)(((u8 *)gAuction.runtime) + entryOffset + 0xa58) = createdTask;
    {
        u8 *q = ((u8 *)gAuction.runtime) + 0xa58;
        *(u8 **)(*(u8 **)(q + entryOffset) + 8) = q + entryOffset;
    }
    *(s32 *)(((u8 *)gAuction.runtime) + entryOffset + 0xa60) = c;
    *(s32 *)(((u8 *)gAuction.runtime) + entryOffset + 0xa64) = d;
}
