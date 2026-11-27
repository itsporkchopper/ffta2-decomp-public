#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern s8 gAuctionSelectedAreaId;
typedef struct { u16 a; u16 b; } St;

extern int Auction_GetBidderListCount(void);
extern void Auction_BuildBidderOrderWithRandomTies(void);
extern int Auction_FindBidderOrderTieStart(int);

#define P (gAuction.p)

#pragma opt_strength_reduction off
void Auction_UpdateRankMatchedBidderRequests(u32 sel, St *s)
{
/*D*/
    u8 *ent;
    int r;
    int i;
    int t;
    int v;
    int flag;
    int j;
/*E*/

    ent = *(u8 **)(P + 0x954) + gAuctionSelectedAreaId * 0x1c;
    Auction_BuildBidderOrderWithRandomTies();
    i = 0;
    goto cond;
body:
    t = *(s8 *)(P + i * 8 + 0x924);
    r = Auction_FindBidderOrderTieStart(t) + 1;
    j = 0;
    goto c2;
b2:
    if ((s8)t == *(s8 *)(P + j * 0x118 + 0x127)) goto d2;
    j++;
c2:
    if (j < Auction_GetBidderListCount()) goto b2;
d2:
    *(u8 *)(P + j + 0xa08) = 0;
    *(u8 *)(P + j * 12 + 0xa14) = r - 1;
    flag = 0;
    switch (sel) {
    case 0: if (ent[0xa] != 0 && (v = ent[0x12]) != 0) { if (v == r) flag = 1; } break;
    case 1: if (ent[0xb] != 0 && (v = ent[0x13]) != 0) { if (v == r) flag = 1; } break;
    case 2: if (ent[0xc] != 0 && (v = ent[0x14]) != 0) { if (v == r) flag = 1; } break;
    case 3: if (ent[0xd] != 0 && (v = ent[0x15]) != 0) { if (v == r) flag = 1; } break;
    case 4: if (ent[0xe] != 0 && (v = ent[0x16]) != 0) { if (v == r) flag = 1; } break;
    case 5: if (ent[0xf] != 0 && (v = ent[0x17]) != 0) { if (v == r) flag = 1; } break;
    case 6: if (ent[0x10] != 0 && (v = ent[0x18]) != 0) { if (v == r) flag = 1; } break;
    case 7: if (ent[0x11] != 0 && (v = ent[0x19]) != 0) { if (v == r) flag = 1; } break;
    }
    if (flag == 0) goto next;
    if (j == 0 && *(s32 *)(P + 0x9f0) != 0) goto next;
    if (*(s32 *)(P + 0x9f0) != 0) {
        u8 *c = (u8 *)(j * 0x118); c = *(u8 **)((s32)P + 0x120 + (s32)c);
        v = *c + 1;
        if (v > 0xff) v = 0xff;
        *c = v;
    }
    *(u8 *)(P + j + 0xa08) = 1;
    if (j == 0 && s != 0) {
        s->b++;
        if (s->b > 999) s->b = 999;
    }
next:
    i++;
cond:
    if (i < Auction_GetBidderListCount()) goto body;
}
