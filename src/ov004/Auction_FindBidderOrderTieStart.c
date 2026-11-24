#include "types.h"
#pragma opt_common_subs off

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern int func_020e8b6c(void);

#pragma opt_strength_reduction off
int Auction_FindBidderOrderTieStart(int v)
{
    int r = 0;
    int last;
    int i = 0;
    u8 *b;
    last = *(s32 *)(gAuction.p + 0x928);
    goto cond;
body:
    b = gAuction.p;
    {
        int cur = *(s32 *)(b + i * 8 + 0x928);
        if (last != cur) {
            last = cur;
            r = i;
        }
        if (v == *(s8 *)(b + i * 8 + 0x900 + 0x24)) return r;
    }
    i++;
cond:
    if (i < func_020e8b6c()) goto body;
    return -1;
}
