#include "types.h"
#pragma opt_loop_invariants off

typedef struct {
    u8 pad[0x2c];
    s32 f2c;
} T1;

typedef struct {
    s32 f0;
    u8 b4;
    u8 pad5[3];
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    u32 f30;
} T2;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} V;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} En;

typedef struct {
    u8 pad0;
    u8 b1;
    u16 h2;
    u16 h4;
    s16 h6;
    En e[1];
} Hd;

typedef struct {
    u32 *f0;
    u32 pad4;
    u32 pad8;
    s32 fc;
    u32 f10;
    u32 pad14;
    u32 (*f18)(void *, void *);
} B;

typedef struct {
    u32 bits;
} Bits;

typedef struct {
    Hd *f0;
    Bits *f4;
    B *f8;
    u8 padc[4];
    s32 f10;
    s32 f14;
    u16 h18;
} M;

typedef struct {
    u8 pad[0x10];
    u32 f10;
    u32 f14;
} X;

extern u32 Graphics_AdvancePolygonId(void);
extern s32 Texture_GetWidthCode(s32);
extern s32 Texture_GetHeightCode(s32 a);
extern void Graphics_QueueTexturedQuadWithMatrix43(T2 *a, T1 *b, s16 *c, s16 *d, V *e, u32 f);

#pragma opt_strength_reduction off
void Graphics_DrawDisplayNodeTextureRects(T1 *a, X *ctx, M *c)
{
    s32 i;
    s16 small[4];
    T2 t2;
    T1 t1;
    V v[4];
    s16 q[12];
    u32 ret0;
    B *w;
    u32 p11;
    s32 acc;
    s32 z;
    En *e;
    s16 xw;
    s16 yh;
    s32 ww;
    s32 hh;

    t1 = *a;
    t1.f2c = t1.f2c + c->f10;
    w = c->f8;
    if (c->f14 <= 1) return;
    if (((*w->f0) << 5) >> 31) return;
    if (c->f0 == 0) return;
    switch (c->f0->b1) {
    case 0:
        t2.fc = 2;
        t2.f24 = 1;
        break;
    case 1:
        t2.fc = 3;
        t2.f24 = 1;
        break;
    case 2:
        t2.fc = 4;
        t2.f24 = 1;
        break;
    case 3:
        t2.fc = 1;
        t2.f24 = 0;
        break;
    case 4:
        t2.fc = 6;
        t2.f24 = 0;
        break;
    }
    t2.f0 = 0;
    t2.f8 = 0;
    t2.b4 = c->f14;
    small[0] = c->h18;
    small[1] = c->h18;
    small[2] = c->h18;
    small[3] = c->h18;
    t2.f10 = 1;
    t2.f1c = 0;
    t2.f20 = 0;
    t2.f2c = t2.fc;
    if (w->fc != 0 && ((c->f4->bits << 23) >> 28) != 0) {
        t2.f30 = w->f10;
    } else {
        t2.f30 = (c->f0->h2 << 4) + ctx->f14;
    }
    if (w->f18 != 0) {
        p11 = w->f18(ctx, c);
    } else {
        p11 = (c->f0->h4 << 4) + ctx->f10;
    }
    acc = 0;
    ret0 = Graphics_AdvancePolygonId();
    i = z = acc;
    goto cond;
body:
    {
        e = &c->f0->e[i];
        t2.f28 = (s32)(p11 + acc);
        switch (c->f0->b1) {
        case 0:
            acc += (e->w * e->h) >> 2;
            break;
        case 1:
            acc += (e->w * e->h) >> 1;
            break;
        default:
            acc += (u32)e->w * e->h;
            break;
        }
        t2.f14 = Texture_GetWidthCode(e->w);
        t2.f18 = Texture_GetHeightCode(e->h);
        ww = e->w << 12;
        hh = e->h << 12;
        v[0].x = z;
        v[1].x = z;
        v[2].x = ww;
        v[3].x = ww;
        v[0].y = z;
        v[1].y = hh;
        v[2].y = hh;
        v[3].y = z;
        xw = e->x + e->w;
        yh = e->y + e->h;
        q[0] = e->x;
        q[1] = e->y;
        q[2] = z;
        ((s16 *)(u32)q)[3] = e->x;
        ((s16 *)(u32)q)[4] = yh;
        ((s16 *)(u32)q)[7] = yh;
        ((s16 *)(u32)q)[5] = z;
        ((s16 *)(u32)q)[6] = xw;
        ((s16 *)(u32)q)[9] = xw;
        ((s16 *)(u32)q)[8] = z;
        ((s16 *)(u32)q)[10] = e->y;
        ((s16 *)(u32)q)[11] = z;
        Graphics_QueueTexturedQuadWithMatrix43(&t2, &t1, ((s16 *)(u32)q), small, v, ret0);
        i++;
    }
cond:
    if (i < c->f0->h6) goto body;
}
