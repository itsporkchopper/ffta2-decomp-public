#include "types.h"
#pragma opt_lifetimes off

extern s32 Auction_ScaleProgressThresholdPercentage(s32 a);

typedef struct {
    u8 pad0[0x64];
    s32 f64;
    u8 pad1[0x64];
    s32 cc;
    s32 d0[8];
    s32 f0[9];
} S;
typedef struct { u32 a; u32 b; S *p; } GG;
extern GG gAuction;

void Auction_LoadRecordProgressThresholds(s32 idx)
{
    s32 n;
    s32 v;
    s32 i;
    u8 *e = *(u8 **)((u8 *)gAuction.p + 0x954) + (u32)idx * 0x1c;
    gAuction.p->f64 = *(u16 *)(e + 8);
    gAuction.p->d0[0] = Auction_ScaleProgressThresholdPercentage(e[0xa]);
    gAuction.p->d0[1] = Auction_ScaleProgressThresholdPercentage(e[0xb]);
    gAuction.p->d0[2] = Auction_ScaleProgressThresholdPercentage(e[0xc]);
    gAuction.p->d0[3] = Auction_ScaleProgressThresholdPercentage(e[0xd]);
    gAuction.p->d0[4] = Auction_ScaleProgressThresholdPercentage(e[0xe]);
    gAuction.p->d0[5] = Auction_ScaleProgressThresholdPercentage(e[0xf]);
    gAuction.p->d0[6] = Auction_ScaleProgressThresholdPercentage(e[0x10]);
    gAuction.p->d0[7] = Auction_ScaleProgressThresholdPercentage(e[0x11]);
    gAuction.p->cc = 0;
    i = 0;
    goto c1;
b1:
    if (gAuction.p->d0[i] >= 0) gAuction.p->cc++;
    i++;
c1:
    if (i < 8) goto b1;
    i = 0;
    goto c2;
b2:
    gAuction.p->f0[i] = *(u16 *)(e + 8);
    i++;
c2:
    if (i < 9) goto b2;
    n = 0;
    v = e[0xa]; if (v != 0) gAuction.p->f0[n++] = v;
    v = e[0xb]; if (v != 0) gAuction.p->f0[n++] = v;
    v = e[0xc]; if (v != 0) gAuction.p->f0[n++] = v;
    v = e[0xd]; if (v != 0) gAuction.p->f0[n++] = v;
    v = e[0xe]; if (v != 0) gAuction.p->f0[n++] = v;
    v = e[0xf]; if (v != 0) gAuction.p->f0[n++] = v;
    v = e[0x10]; if (v != 0) gAuction.p->f0[n++] = v;
    v = e[0x11]; if (v != 0) gAuction.p->f0[n++] = v;
    i = 0;
    goto c3;
b3:
    gAuction.p->f0[i] = (*(u16 *)(e + 8) * gAuction.p->f0[i]) / 100;
    i++;
c3:
    if (i < n) goto b3;
}
