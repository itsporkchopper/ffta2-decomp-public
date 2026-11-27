#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct { u8 pad[0x80]; s8 np[6]; s8 op[6]; u8 pad2[0x98 - 0x8c]; s32 v[6]; s32 t[6]; u8 pad3[0x9a0 - 0xc8]; u32 f9a0; } P;
typedef struct { u32 a; u32 b; P *p; } G;
extern G gAuction;
typedef struct { u32 pad[3]; void (*cb)(int); } A;

extern int Auction_GetBidderListCount(void);
extern void Auction_QueueBidderStateIndicator(A *, int, int, int);
extern void Auction_ConfigureBidderAnimationRequest(int);


void Auction_ProcessBidderStateAndCountdownTask(A *arg)
{
    int i;
    int n;
    int st;
    int o;

    for (;;) {
        if (gAuction.p->f9a0 == 0) {
            i = 0;
            goto cond;
body:
            {
                P *p = gAuction.p;
                s8 *np = p->np;
                n = np[i];
                o = p->op[i];
                if (o != n) {
                    p->op[i] = n;
                    st = gAuction.p->op[i];
                    if (i == 0) {
                        if (st == 3) Auction_QueueBidderStateIndicator(arg, i, st, gAuction.p->v[i]);
                    } else if (st != 0) {
                        Auction_QueueBidderStateIndicator(arg, i, st, gAuction.p->v[i]);
                    }
                }
            }
            if (gAuction.p->t[i] != 0) {
                gAuction.p->t[i]--;
                if (gAuction.p->t[i] == 0) Auction_ConfigureBidderAnimationRequest(i);
            }
            i++;
cond:
            if (i < Auction_GetBidderListCount()) goto body;
        }
        arg->cb(1);
    }
}
