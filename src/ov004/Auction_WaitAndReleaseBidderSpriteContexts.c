#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { u32 pad[3]; void (*cb)(int); } A;
typedef struct {
    u16 a;
    u16 b;
    u8 c;
    u8 d;
    u16 pad;
    s32 e;
} E;

extern int func_020e8b6c(void);
extern int Auction_IsSpriteCommandQueueEmpty(s32);
extern void Auction_ReleaseSpriteContext(s32);

#pragma opt_strength_reduction off
void Auction_WaitAndReleaseBidderSpriteContexts(A *arg)
{
/*D*/
    u8 *q;
    u8 *q2;
    int done;
    int off;
    int cnt;
    E *e = (E *)(gAuction.p + 0xa10);
    int i;
/*E*/

    i = cnt = 0;
    goto c1;
b1:
    if (e[i].e != 0) cnt++;
    i++;
c1:
    if (i < func_020e8b6c()) goto b1;
    q = (u8 *)e + 8;
    for (;;) {
        done = 0;
        i = 0;
        goto c2;
b2:
        if (*(s32 *)(q + i * 12) != 0) {
            if (Auction_IsSpriteCommandQueueEmpty(*(s32 *)(q + i * 12)) == 1) done++;
        }
        i++;
c2:
        if (i < func_020e8b6c()) goto b2;
        if (done == cnt) break;
        arg->cb(1);
    }
    i = 0;
    q2 = (u8 *)e + 8;
    goto c3;
b3:
    off = i * 12;
    if (*(s32 *)(q2 + off) != 0) Auction_ReleaseSpriteContext(*(s32 *)(q2 + off));
    *(s32 *)(q2 + off) = 0;
    i++;
c3:
    if (i < func_020e8b6c()) goto b3;
}
