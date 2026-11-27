#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off

typedef struct {
    u8 pad0[0x12];
    s8 b12;
    s8 b13;
    u8 arr14[4];
    struct {
        s8 a;
        u8 pad[3];
        s32 b;
        s32 c;
        s32 d;
    } e[16];
} Ent;

typedef struct { u8 pad[0xc]; void (*cb)(s32); } C;

extern u8 gAuction[];
extern s8 gAuctionSelectedAreaId;
extern s32 Auction_GetEffectiveAssignmentCode(s32);
extern s32 Auction_GetBidderListCount(void);
extern s32 Auction_HasPendingBidderNodeMotion(void);

void Auction_RunConfiguredBidderCountTransfer(C *a)
{
    s32 cnt = (*(u8 **)(*(u8 **)(gAuction + 8) + 0x964))[0x14];
    s32 want;
    s32 i;
    if (cnt == 0) return;
    want = Auction_GetEffectiveAssignmentCode(gAuctionSelectedAreaId);
    i = 0;
    goto c;
b:
    {
        Ent *p = (Ent *)(*(u8 **)(gAuction + 8) + 0x114 + i * 0x118);
        if (p->b13 == want) {
            s32 j;
            s32 zero;
            s32 k;
            s32 n = p->b12;
            i = 0;
            want = 1;
            if (n + cnt >= 0x22) cnt = 0x22 - n;
            zero = 0;
            k = zero;
            goto c3;
b3:
            j = k;
            goto c4;
b4:
            {
                if (p->e[j].a == 0) {
                    p->e[j].a = want;
                    p->e[j].b = 0x140000;
                    p->e[j].d = i * 4;
                    p->e[j].c = zero;
                    i++;
                    cnt--;
                    if (cnt == 0) goto c3;
                }
            }
            j++;
c4:
            if (j < 16) goto b4;
c3:
            if (cnt != 0) goto b3;
            goto out;
        }
    }
    i++;
c:
    if (i < Auction_GetBidderListCount()) goto b;
out:
    for (;;) {
        if (Auction_HasPendingBidderNodeMotion() == 0) return;
        a->cb(1);
    }
}
