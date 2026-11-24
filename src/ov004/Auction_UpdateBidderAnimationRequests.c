#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct {
    u16 a;
    u16 b;
    s8 c;
    s8 d;
    u16 pad;
    s32 e;
} E;

extern int func_020e8b6c(void);

#pragma opt_strength_reduction off
void Auction_UpdateBidderAnimationRequests(void)
{
    int i = 0;
    goto cond;
body:
    {
        E *e = (E *)(gAuction.p + 0xa10) + i;
        e->b = 0;
        if (e->c == 0) {
            e->b = 0x19;
        } else if (e->c < e->d) {
            e->b = 0x19;
        }
        i++;
        if (e->c > e->d) e->b = 4;
        e->d = e->c;
    }
cond:
    if (i < func_020e8b6c()) goto body;
}
