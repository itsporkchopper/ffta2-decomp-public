#include "auction_state.h"
#pragma opt_strength_reduction off

typedef struct {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} AuctionInputHitRect;

typedef struct {
    AuctionInputHitRect rects[6];
} AuctionInputHitRectBlock;
extern AuctionControl gAuction;
const AuctionInputHitRectBlock gAuctionInputHitRects = {{
    { 128, 6, 206, 24 },
    { 128, 26, 158, 44 },
    { 176, 26, 206, 44 },
    { 152, 44, 182, 62 },
    { 136, 176, 240, 192 },
    { 215, 6, 235, 59 },
}};
extern void HitRects_Init(void *);
extern void HitRects_Add(void *, void *, s32);
extern void HitRects_Register(void *);

void Auction_RegisterInputHitRects(void)
{
    AuctionInputHitRectBlock hitRectsCopy = gAuctionInputHitRects;
    s32 i;
    HitRects_Init(gAuction.runtime->hitRects);
    i = 0;
    goto c;
b:
    HitRects_Add(gAuction.runtime->hitRects, &hitRectsCopy.rects[i], 4);
    i++;
c:
    if (i < 6) goto b;
    HitRects_Register(gAuction.runtime->hitRects);
}
