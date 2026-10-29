#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct Slot {
    s16 h0;
    s16 h2;
    s32 f4, f8, fc, f10;
    u8 pad14[0x44 - 0x14];
    s32 f44, f48, f4c, f50, f54;
} Slot;

typedef struct G {
    u8 pad0[0xec];
    s32 fec, ff0;
    u8 pad1[0x110 - 0xf4];
    float f110;
    s32 f114;
    s32 f118, f11c;
    u8 pad2[0x128 - 0x120];
    s32 f128, f12c, f130, f134, f138;
    u8 pad3[0x1c0 - 0x13c];
    struct { u8 pad[0x10]; s32 f10; } *f1c0;
    u8 pad4[0x2d8 - 0x1c4];
    s32 f2d8, f2dc;
    Slot slots[32];
    u8 pad5[0x837c - 0x2e0 - 32 * 0x58];
    s16 h837c;
    u8 pad837e[2];
    s32 f8380, f8384;
} G;

extern G *data_ov003_0213f0a0;
extern void func_020d0f0c(s32, s32);
extern void func_020d0f1c(s32, s32);
extern void func_0200157c(void *);
extern void func_020015a4(void *, void *, s32, s32, s32);
extern void func_02001668(void *, void *, s32, s32, s32);
extern s32 func_0204d720(s32);
extern void func_0204c9c8(void *, s32, s32, s32);

void func_ov003_021372b8(void)
{
    s32 i;
    G *g;
    Slot *s;
    s32 x;
    s32 y;
    s32 sx;
    s32 sy;
    s32 gy;
    s32 oy;
    s32 ox;
    s32 n1;
    s32 n2;
    s32 gx;
    s32 id;

    g = data_ov003_0213f0a0;
    if (g == 0) return;
    if (g->f2d8 != g->f2dc) {
        g->f2dc = g->f2d8;
        func_020d0f0c(data_ov003_0213f0a0->f1c0->f10, data_ov003_0213f0a0->f2d8);
    }
    i = 0;
    goto cond;
body:
    s = (Slot *)((u8 *)data_ov003_0213f0a0 + 0x2e0 + i * 0x58);
    if (s->h0 == 0) goto next;
    func_020d0f1c(s->f10, s->f50);
    func_0200157c((u8 *)s + 0x14);
    switch (s->h2) {
    case 0: {
        G *h = data_ov003_0213f0a0;
        sx = s->f4;
        sy = s->f8;
        gx = h->f128;
        gy = h->f12c;
        sx = (s32)((u32)sx - (u32)gx);
        sy = (s32)((u32)sy - (u32)gy);
        ox = h->fec;
        oy = h->ff0;
        x = (s32)((float)sx * h->f110);
        y = (s32)((float)sy * h->f110);
        x = x + gx - ox;
        y = y + gy - oy;
        break;
    }
    case 1: {
        G *h = data_ov003_0213f0a0;
        sx = s->f4;
        n1 = (s32)(0u - (u32)h->f118);
        n2 = (s32)(0u - (u32)h->f11c);
        sy = s->f8;
        sx = (s32)((u32)sx - (u32)n1);
        sy = (s32)((u32)sy - (u32)n2);
        sx = (s32)((u32)sx - (u32)h->f130);
        sy = (s32)((u32)sy - (u32)h->f134);
        x = (s32)((u32)h->f130 + (u32)((s32)((u32)sx * (u32)h->f138) / 4096));
        y = (s32)((u32)h->f134 + (u32)((s32)((u32)sy * (u32)h->f138) / 4096));
        break;
    }
    case 2:
        x = ((volatile Slot *)s)->f4;
        y = ((volatile Slot *)s)->f8;
        break;
    }
    func_020015a4((u8 *)s + 0x14, (u8 *)s + 0x14, x / 100, (s32)(0u - ((u32)y + (u32)s->fc)) / 100, (s32)(0u - (u32)s->f48));
    func_02001668((u8 *)s + 0x14, (u8 *)s + 0x14, (s32)((u32)s->f54 * (u32)s->f44), s->f44, 0x1000);
next:
    i++;
cond:
    if (i < 0x20) goto body;
    g = data_ov003_0213f0a0;
    id = g->h837c;
    if (id == -1) return;
    ox = g->fec;
    oy = g->ff0;
    x = (s32)((u32)g->f8380 - (u32)(ox / 4096));
    y = (s32)((u32)g->f8384 - (u32)(oy / 4096));
    {
        u32 w = (u32)func_0204d720(id);
        if ((s32)((u32)x - (w >> 1)) < 5) {
            x = (w >> 1) + 5;
        } else if ((s32)(x + (w >> 1)) > 0xfb) {
            x = 0xfb - (w >> 1);
        }
    }
    func_0204c9c8(&data_ov003_0213f0a0->h837c, 1, (s16)x, (s16)y);
}
