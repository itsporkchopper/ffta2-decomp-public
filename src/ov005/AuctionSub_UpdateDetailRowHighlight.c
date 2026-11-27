#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off

typedef struct G {
    u8 pad0[0xb4];
    u8 fb4[0x14];
    u32 fc8;
    void *fcc;
    u8 padd0[0x3e8 - 0xd0];
    s32 f3e8;
} G;

extern G *gAuctionSub;
extern u8 *Auction_GetSavedState(void);
extern s32 AuctionSub_GetCurrentAssignmentGroupFlagMaskOne(void);
extern s32 Auction_GetAssignedBidder(s32);
extern void AuctionSub_SetDetailRowPalette(void *, s32, s32);
extern void MenuGraphics_QueueSubBgTilemap(void *, s32);
extern void MenuGraphics_QueueSubBgTilemapUpdate(void *, s32);

void AuctionSub_UpdateDetailRowHighlight(s32 sel, s32 flag)
{
    void *h;
    s32 i;
    s32 n;
    G *g;
    s32 v;
    s32 r;
    s32 k;
    u8 *d;
    s32 c;

    g = gAuctionSub;
    d = Auction_GetSavedState();
    n = 0;
    h = g->fcc;
    r = AuctionSub_GetCurrentAssignmentGroupFlagMaskOne();
    i = 0;
    goto cond;
body:
    c = *(s8 *)(d + 0x74 + gAuctionSub->f3e8 * 5 + i);
    if (c == 0) goto next;
    v = 8;
    if (r != 0) {
        if (*(s8 *)((u8 *)gAuctionSub + i + 0x3d9) != 0) {
            if (Auction_GetAssignedBidder(c) == 0x20) v = 9;
        }
    } else {
        if (Auction_GetAssignedBidder(c) == 0x20) v = 9;
    }
    AuctionSub_SetDetailRowPalette(h, n, v);
    if (flag != 0) {
        if (sel == i) {
            AuctionSub_SetDetailRowPalette(h, n, 0xb);
        }
    }
    n++;
next:
    i++;
cond:
    if (i < 5) goto body;
    if (g->fc8 == 0) {
        MenuGraphics_QueueSubBgTilemap(g->fb4, 0);
        return;
    }
    MenuGraphics_QueueSubBgTilemapUpdate(g->fb4, 0);
}
