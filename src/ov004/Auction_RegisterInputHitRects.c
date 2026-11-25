#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u32 w[24]; } Blk;
extern u8 gAuction[];
extern Blk gAuctionInputHitRects;
extern void HitRects_Init(void *);
extern void HitRects_Add(void *, void *, s32);
extern void HitRects_Register(void *);

void Auction_RegisterInputHitRects(void)
{
    Blk hitRectsCopy = gAuctionInputHitRects;
    s32 i;
    HitRects_Init(*(u8 **)(gAuction + 8) + 0x1ac + 0x8c00);
    i = 0;
    goto c;
b:
    HitRects_Add(*(u8 **)(gAuction + 8) + 0x1ac + 0x8c00, (u8 *)&hitRectsCopy + i * 16, 4);
    i++;
c:
    if (i < 6) goto b;
    HitRects_Register(*(u8 **)(gAuction + 8) + 0x1ac + 0x8c00);
}
