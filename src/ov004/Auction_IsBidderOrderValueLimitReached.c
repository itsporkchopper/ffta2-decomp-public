#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u8 pad0[0x12];
    s8 b12;
    u8 pad13;
    u8 arr14[4];
    struct {
        s8 a;
        u8 pad[3];
        s32 b;
        s32 c;
        s32 d;
    } e[16];
} Ent;

extern u8 gAuction[];
extern s32 Auction_GetBidderListCount(void);

s32 Auction_IsBidderOrderValueLimitReached(void)
{
    s32 i = 0;
    goto c;
b:
    {
        s32 j, n;
        Ent *p;
        p = (Ent *)(*(u8 **)(gAuction + 8) + 0x114 + i * 0x118);
        j = 0;
        n = p->b12;
        goto c2;
b2:
        if (p->e[j].a != 0) n++;
        j++;
c2:
        if (j < 16) goto b2;
        if (n >= 30) return 1;
        i++;
    }
c:
    if (i < Auction_GetBidderListCount()) goto b;
    return 0;
}
