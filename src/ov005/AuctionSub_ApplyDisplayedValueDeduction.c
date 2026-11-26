#include "types.h"

typedef struct C { u8 pad[0xc]; void (*cb)(s32); } C;
typedef struct S { u8 pad[0x158]; s32 v; } S;
extern S *gAuctionSub;
extern void Sound_PlayMenuEffect(s32);

void AuctionSub_ApplyDisplayedValueDeduction(C *c, s32 a, s32 b)
{
w:
    if (a != 0) {
        s32 d = a - b;
        if (d >= 0) {
            gAuctionSub->v -= b;
            a = d;
            c->cb(1);
            goto w;
        } else {
            gAuctionSub->v -= a;
            c->cb(1);
            a = 0;
            goto w;
        }
    }
    Sound_PlayMenuEffect(0x15);
    c->cb(8);
}
