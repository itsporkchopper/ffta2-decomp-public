#include "types.h"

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
    void *f30;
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
    void *f10;
    u32 pad14;
    void *(*f18)(void *, void *);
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
    u8 *f10;
    u8 *f14;
} X;

extern u32 func_ov000_01ffcf68(void);
extern s32 func_02047600(void);
extern s32 func_020476b4(s32 a);
extern void func_ov000_01ffb8bc(T2 *a, T1 *b, s16 *c, s16 *d, V *e, u32 f);

#pragma opt_strength_reduction off
void func_020ea1f8(T1 *a, X *ctx, M *c)
{
    T2 t2;
    T1 t1;
    V v[4];
    s16 q[12];
    s16 small[4];
    u32 ret0;
    B *w;
    u8 *p11;
    s32 acc;
    s32 i;
    s32 z;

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
        t2.f30 = ctx->f14 + (c->f0->h2 << 4);
    }
    if (w->f18 != 0) {
        p11 = w->f18(ctx, c);
    } else {
        p11 = ctx->f10 + (c->f0->h4 << 4);
    }
    acc = 0;
    ret0 = func_ov000_01ffcf68();
    i = z = acc;
    goto cond;
body:
    {
        En *e;
        s16 xw;
        s16 yh;
        t2.f28 = (s32)(p11 + acc);
        e = &c->f0->e[i];
        switch (c->f0->b1) {
        case 0:
            acc += (e->w * e->h) >> 2;
            break;
        case 1:
            acc += (e->w * e->h) >> 1;
            break;
        default:
            acc += e->w * e->h;
            break;
        }
        t2.f14 = func_02047600();
        t2.f18 = func_020476b4(e->h);
        v[0].x = z;
        v[1].x = z;
        v[2].x = e->w << 12;
        v[3].x = e->w << 12;
        v[0].y = z;
        v[1].y = e->h << 12;
        v[2].y = e->h << 12;
        v[3].y = z;
        xw = e->x + e->w;
        yh = e->y + e->h;
        q[0] = e->x;
        q[1] = e->y;
        q[2] = z;
        q[3] = e->x;
        q[4] = yh;
        q[7] = yh;
        q[5] = z;
        q[6] = xw;
        q[9] = xw;
        q[8] = z;
        q[10] = e->y;
        q[11] = z;
        func_ov000_01ffb8bc(&t2, &t1, q, small, v, ret0);
        i++;
    }
cond:
    if (i < c->f0->h6) goto body;
}
