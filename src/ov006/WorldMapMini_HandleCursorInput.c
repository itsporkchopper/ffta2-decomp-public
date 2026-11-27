#include "types.h"
#pragma opt_propagation off

typedef struct P {
    u8 pad0[0x40];
    s32 x;
    s32 y;
} P;

typedef struct S4 {
    u8 pad[4];
    volatile u16 f4;
} S4;

typedef struct G {
    u8 pad0[0x2c];
    P *f2c;
    u8 pad30[0x100 - 0x30];
    s32 f100;
    volatile s32 f104;
    u8 pad108[0x24c - 0x108];
    volatile s32 f24c;
    u8 pad250[8];
    volatile s32 f258;
    u8 pad25c[0x444 - 0x25c];
    S4 *f444;
} G;

extern G *gWorldMapMiniRuntimeState;
extern volatile s8 gAuctionSelectedAreaId;
extern u8 *Auction_GetSavedState(void);
extern u16 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, u8, u8);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern s32 WorldMapMini_GetAreaAt(s32, s32);

void WorldMapMini_HandleCursorInput(void)
{
    P *pp = gWorldMapMiniRuntimeState->f2c;
    u8 *p = Auction_GetSavedState();
    u16 fl = Pad_GetHeld();
    s32 t;
    s32 i;
    G *gg;
    s32 j;
    S4 *q;
    u8 b[2];
    if (Touch_GetFlags() & 1) {
        if (Touch_GetPos(&b[1], &b[0]) != 0) {
            if (HitRects_HasOtherHitAt(0, b[1], b[0]) == 0) {
                s32 x = pp->x;
                s32 y = pp->y;
                s32 tx = b[1];
                s32 ty = b[0];
                s32 lx = (s32)((u32)x - 8);
                s32 ly = (s32)((u32)y - 8);
                s32 hx = (s32)((u32)lx + 16);
                s32 hy = (s32)((u32)ly + 16);
                s32 inside;
                if (tx < lx || tx > hx) {
                    inside = 0;
                } else if (ty < ly || ty > hy) {
                    inside = 0;
                } else {
                    inside = 1;
                }
                if (inside == 0) {
                    if (tx > x) fl |= 0x10;
                    else if (tx < x) fl |= 0x20;
                    if (ty > y) fl |= 0x80;
                    else if (ty < y) fl |= 0x40;
                }
            }
        }
    }
    if (fl & 0x40) pp->y = (s32)((u32)pp->y - 3);
    if (fl & 0x80) pp->y = (s32)((u32)pp->y + 3);
    if (fl & 0x10) pp->x = (s32)((u32)pp->x + 3);
    if (fl & 0x20) pp->x = (s32)((u32)pp->x - 3);
    if (pp->x > 0xf8) pp->x = 0xf8;
    if (pp->x < 8) pp->x = 8;
    if (pp->y < 0x14) pp->y = 0x14;
    if (pp->y > 0x78) pp->y = 0x78;
    gWorldMapMiniRuntimeState->f24c = 0;
    t = WorldMapMini_GetAreaAt(pp->x, pp->y);
    if (t <= 0) return;
    if (WorldMap_IsAreaEntryEnabled(t) == 0) return;
    gg = gWorldMapMiniRuntimeState;
    q = gg->f444;
    if (q != 0) {
        j = 0;
        i = j;
        goto cond;
    body:
        {
            s32 v = *(s8 *)(p + gg->f100 * 5 + 0x74 + i);
            if (v != 0 && t == v) goto done;
        }
        j++;
        i++;
    cond:
        if (i < 5) goto body;
    done:
        if (i == 5) return;
        q->f4 = j * 32 + 0x40;
        gAuctionSelectedAreaId = t;
        {
            s32 v = gAuctionSelectedAreaId;
            gWorldMapMiniRuntimeState->f24c = v;
            if (gWorldMapMiniRuntimeState->f258 == v) return;
            gWorldMapMiniRuntimeState->f258 = v;
            gWorldMapMiniRuntimeState->f104 = 0;
        }
    } else {
        s32 v;
        gAuctionSelectedAreaId = t;
        v = gAuctionSelectedAreaId;
        gg->f24c = v;
        if (gWorldMapMiniRuntimeState->f258 == v) return;
        gWorldMapMiniRuntimeState->f258 = v;
        gWorldMapMiniRuntimeState->f104 = 0;
    }
}
