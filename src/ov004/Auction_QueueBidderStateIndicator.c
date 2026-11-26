#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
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
    int off;
    u8 *h;

    i = 0;
    goto c1;
b1:
    if (*(u32 *)(gAuction.p + i * 0x18 + 0xa58) != 0) {
        if (key == *(s32 *)(gAuction.p + i * 0x18 + 0xa5c)) *(u32 *)(gAuction.p + i * 0x18 + 0xa6c) = 1;
    }
    i++;
c1:
    if (i < 0x20) goto b1;
    i = 0;
    goto c2;
b2:
    if (*(u32 *)(gAuction.p + i * 0x18 + 0xa58) == 0) goto d2;
    i++;
c2:
    if (i < 0x20) goto b2;
d2:
    off = i * 0x18;
    *(s32 *)(gAuction.p + off + 0xa5c) = key;
    *(u32 *)(gAuction.p + off + 0xa6c) = 0;
    h = Task_Create(6, Auction_RunBidderStateIndicatorTask, 0x1000, arg->x);
    *(u8 **)(gAuction.p + off + 0xa58) = h;
    {
        u8 *q = gAuction.p + 0x258 + 0x800;
        *(u8 **)(*(u8 **)(q + off) + 8) = q + off;
    }
    *(s32 *)(gAuction.p + off + 0xa60) = c;
    *(s32 *)(gAuction.p + off + 0xa64) = d;
}
