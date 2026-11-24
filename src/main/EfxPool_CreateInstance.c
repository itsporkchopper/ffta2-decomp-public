#include "types.h"

typedef struct H {
    u32 idx : 6;
    u32 mid : 22;
    u32 f : 4;
} H;

typedef struct N {
    u32 w0;
    u32 w4;
    struct P *w8;
    u32 pad[2];
    u16 h14;
    u8 lo16 : 4;
    u8 hi16 : 4;
    u8 b17;
    struct N *next;
    struct N *prev;
    u8 b20;
    u8 pad21[3];
    u32 w24;
} N;

typedef struct {
    N t[16];
    N *first;
    N *last;
    N *free;
} G;

typedef struct {
    u8 b0;
    u8 pad1[3];
    u32 w4;
    u32 w8;
    u32 h;
    u32 w10;
    u32 w14;
    u32 w18;
    u32 w1c;
    u8 b20;
    u8 b21;
    u8 pad22[2];
    u32 w24;
    u32 w28;
    u32 w2c;
} Req;

typedef struct {
    u8 a;
    u8 b;
    u8 pad2[2];
    u32 h;
    u8 pad8[0x224];
} Q;

typedef struct P {
    u8 pad0[8];
    u8 b8;
    u8 pad9[7];
    u8 data[0x1a4];
    u32 w1b4;
    u32 w1b8;
    u32 w1bc;
    u8 pad1c0[4];
    u8 b1c4;
    u8 b1c5;
    u8 b1c6;
    u8 b1c7;
    u8 pad1c8[8];
    u32 w1d0;
    u8 pad1d4[0x18];
    u8 f1ec : 1;
    u8 g1ec : 7;
    u8 b1ed;
    u8 b1ee;
    u8 b1ef;
    u8 b1f0;
    u8 pad1f1;
    u16 h1f2;
    u8 pad1f4[0x10];
    u32 w204;
    u32 w208;
    u32 w20c;
    u32 w210;
    u32 w214;
    u32 w218;
    u8 b21c;
    u8 b21d;
    u8 pad21e[6];
    u32 w224;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
    u32 rest : 25;
} P;

extern G data_02128068;
extern void DualScreen3D_StartEffectTask(void);
extern void DualScreen3D_SetEffectRequest(Req *);
extern void MI_CpuFill8(void *, u32, u32);
extern P *Efx_CreateInstance(Q *);
extern void MI_CpuCopy8(u32, void *, u32);
extern void func_02026ec0(u32);

static inline N *find(u32 w)
{
    N *n;
    H *h = (H *)&w;
    if (h->idx >= 16) {
        n = 0;
    } else {
        n = &data_02128068.t[h->idx];
        if (n->w0 != w) {
            n = 0;
        }
    }
    return n;
}

u32 EfxPool_CreateInstance(Req *r)
{
    N *n;
    P *p;
    Q q;

    if (r->h == -1) {
        DualScreen3D_StartEffectTask();
        DualScreen3D_SetEffectRequest(r);
        return -1;
    }
    n = find(r->h);
    if (n == 0) {
        return 0;
    }
    if (n->lo16 != 5) {
        return 0;
    }
    MI_CpuFill8(&q, 0, 0x22c);
    q.a = 1;
    q.b = 1;
    q.h = r->h;
    p = Efx_CreateInstance(&q);
    if (p != 0) {
    n->w8 = p;
    n->lo16 = 6;
    p->b8 = r->b0;
    MI_CpuCopy8(r->w4, p->data, r->w8);
    p->b1ef = r->w8;
    p->w1b4 = 0x1000;
    p->w1b8 = 0x1000;
    p->w1bc = 0x1000;
    p->b1c4 = 0x1f;
    p->b1c5 = 0x1f;
    p->b1c6 = 0x1f;
    p->b1c7 = 0x1f;
    p->w1d0 = n->w4;
    p->b1ed = 2;
    p->b1ee = 1;
    p->f1ec = 1;
    p->h1f2 |= 0x100;
    p->b1f0 = n->b20;
    p->w204 = r->w10;
    p->w208 = r->w14;
    p->w20c = r->w18;
    p->w210 = r->w1c;
    p->w214 = 0;
    p->w218 = r->w2c;
    p->b21c = r->b20;
    p->b21d = r->b21;
    if (r->w24 & 1) {
        p->f0 = 1;
    } else {
        p->f0 = 0;
    }
    if (r->w24 & 2) {
        p->f1 = 1;
    } else {
        p->f1 = 0;
    }
    if (r->w24 & 4) {
        p->f2 = 1;
    } else {
        p->f2 = 0;
    }
    if (n->h14 == 0xa7 && n->b20 == 1 && p->f1 + p->f2 == 1) {
        p->f5 = 1;
    } else if (n->h14 == 0x7a || n->h14 == 0x16e) {
        p->f5 = p->f1;
        p->f6 = p->f2;
    } else {
        p->f5 = 0;
    }
    if (r->w24 & 8) {
        func_02026ec0(1);
    }
    p->w224 = r->w28;
    return n->w0;
    }
    return 0;
}
