#include "types.h"

typedef struct {
    u8 pad0[0x10];
    s8 active;
    u8 pad11[7];
    struct { s8 used; u8 pad[15]; } slot[16];
} E;
typedef struct { u8 pad[0x114]; E ents[6]; } D;
typedef struct { u32 a; u32 b; D *d; } G;
extern G gAuction;

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
int Auction_HasPendingBidderNodeMotion(void)
{
    int i, j;
    D *d;
    i = 0;
    goto cond;
body:
    d = gAuction.d;
    {
        E *e = &d->ents[i];
        if (e->active != 0) {
            j = 0;
            goto jc;
jb:
            if (e->slot[j].used != 0) return 1;
            j++;
jc:
            if (j < 16) goto jb;
        }
    }
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}
