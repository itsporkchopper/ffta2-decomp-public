#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct G {
    u8 pad0[0x18];
    u32 cnt;
    u8 pad1[0x2b6 - 0x1c];
    u8 n;
    u8 b7;
    u8 sc;
    u8 pad2[0x2bc - 0x2b9];
    s32 f2bc;
} G;

typedef struct T {
    u32 n;
    u16 *pal;
    s32 *r;
    s32 *g;
    s32 *b;
    u16 *out;
    u32 id;
    u32 b0 : 1;
} T;

typedef struct U {
    u16 *pal;
    s32 *r;
    s32 *g;
    s32 *b;
    u16 *out;
    u8 n;
} U;

typedef struct Nd {
    struct Nd *next;
} Nd;

typedef struct A {
    u32 mode;
    u8 vol;
    u8 p5;
    u16 h6;
} A;

extern G data_0212eb3c;
extern T data_0212eb58[];
extern T data_0212ed98[];
extern U data_0212edd8;
extern u8 data_0212eb54[];
extern struct { u8 pad[0xb4]; u16 hb4; } data_0212ed3c;

extern u8 *func_020672ec(void);
extern void func_02030454(void *p);
extern void *func_02030214(u32 n, u32 z);
extern u32 func_020a2804(u32 id);
extern s32 func_020859f0(s32 a, s32 b, s32 c);
extern u16 func_02085a18(s32 y, s32 u, s32 v, u8 *ro, u8 *go, u8 *bo);
extern s32 func_020d6320(void);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_02009650(void *s, void *d, u32 n);
extern u32 func_0205eb7c(void *p, void *node, void *o);
extern u32 func_0205ebfc(void *node);
extern void func_0205ec60(void *node, u32 z);
extern void func_0208364c(u32 a, void *b, u32 c, u32 d);
extern void func_02090a4c(void *a, void *b);
extern void func_020d6364(void *a, void *b);
extern u8 *func_020a370c(void *a);
extern u32 func_020a37dc(void *a, u32 b);
extern u16 *func_020d62c4(void *a);

#define FREE5(t) { \
    if ((t)->pal != 0) func_02030454((t)->pal); \
    if ((t)->out != 0) func_02030454((t)->out); \
    if ((t)->r != 0) func_02030454((t)->r); \
    if ((t)->g != 0) func_02030454((t)->g); \
    if ((t)->b != 0) func_02030454((t)->b); \
}
#define ALLOC4(t) { \
    (t)->out = func_02030214((t)->n, 0); \
    (t)->r = func_02030214(((t)->n >> 1) << 2, 0); \
    (t)->g = func_02030214(((t)->n >> 1) << 2, 0); \
    (t)->b = func_02030214(((t)->n >> 1) << 2, 0); \
}
#define CALC(t, jj, vr, vg, vb) { \
    u16 p = (t)->pal[jj]; \
    vr = p & 0x1f; \
    vg = (u8)((p & 0x3e0) >> 5); \
    vb = (u8)((p & 0x7c00) >> 10); \
    func_02085a18(func_020859f0(vr, vg, vb), -11563, 0x1bbb, &cr, &cg, &cb); \
    (t)->r[jj] = ((((s32)cr - (s32)vr) * 4096) * a->vol / (a->h6 + 1)) / 100; \
    (t)->g[jj] = ((((s32)cg - (s32)vg) * 4096) * a->vol / (a->h6 + 1)) / 100; \
    (t)->b[jj] = ((((s32)cb - (s32)vb) * 4096) * a->vol / (a->h6 + 1)) / 100; \
}
#define STEP(t, jj, vr, vg, vb) { \
    u16 p = (t)->pal[jj]; \
    s32 hb = data_0212ed3c.hb4; \
    vr = p & 0x1f; \
    vg = (u8)((p & 0x3e0) >> 5); \
    vb = (u8)((p & 0x7c00) >> 10); \
    cr = vr + ((s32)((u32)hb * (u32)(t)->r[jj]) >> 12); \
    cg = vg + ((s32)((u32)hb * (u32)(t)->g[jj]) >> 12); \
    cb = vb + ((s32)((u32)hb * (u32)(t)->b[jj]) >> 12); \
    (t)->r[jj] = ((((s32)vr - (s32)cr) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100; \
    (t)->g[jj] = ((((s32)vg - (s32)cg) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100; \
    (t)->b[jj] = ((((s32)vb - (s32)cb) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100; \
    { u32 rr = cr; u32 gg = cg; u32 bb = cb; \
    if (rr > 0x1f) rr = 0x1f; \
    if (gg > 0x1f) gg = 0x1f; \
    if (bb > 0x1f) bb = 0x1f; \
    (t)->pal[jj] = rr | (gg << 5) | (bb << 10); } \
}

s32 func_02087060(A *a0)
{
    s32 j;
    s32 r;
    u8 g0;
    s32 j0;
    s32 i0;
    T *t0;
    s32 r2;
    T *t;
    Nd *node0;
    A *a;
    u8 b0;
    u8 b2;
    u8 *e;
    s32 r0;
    U *u0;
    u8 b;
    s32 i;
    u8 *s;
    u8 g2;
    U *u;
    u8 g;
    Nd *node1;
    u8 cr;
    u8 cg;
    u8 cb;
    u32 x;
    u32 sz;
    u8 buf[0x40];

    a = a0;
    {
        u32 v = a->vol;
        if (v > 100) {
            v = 100;
        }
        a->vol = v;
    }
    switch (a->mode) {
    case 1:
        if (data_0212eb3c.b7 == 1) {
            i = 0;
            goto cd1;
        bd1:
            t = &data_0212eb58[i];
            FREE5(t)
            i++;
        cd1:
            if (i < data_0212eb3c.n) goto bd1;
            i = 0;
            goto cd2;
        bd2:
            if (i == 1 && func_020d6320() == 0) goto nx2;
            t = &data_0212ed98[i];
            FREE5(t)
        nx2:
            i++;
        cd2:
            if (i < 2) goto bd2;
            u = &data_0212edd8;
            if (u->pal != 0) func_02030454(u->pal);
            if (u->r != 0) func_02030454(u->r);
            if (u->g != 0) func_02030454(u->g);
            if (u->b != 0) func_02030454(u->b);
            func_02009594(data_0212eb54, 0, 0x2a8);
            data_0212eb3c.f2bc = -1;
        }
        s = func_020672ec();
        node1 = *(Nd **)(s + 0xc358);
        data_0212eb3c.n = 0;
        goto wc;
    wb:
        data_0212eb3c.n++;
        node1 = node1->next;
    wc:
        if (node1 != 0) goto wb;
        node1 = *(Nd **)(s + 0xc358);
        i = 0;
        goto cd3;
    bd3:
        t = &data_0212eb58[i];
        t->n = func_0205eb7c(s + 0x1b8 + 0x9c00, node1, &x);
        t->id = func_0205ebfc(node1);
        t->pal = func_02030214(t->n, 0);
        func_0208364c(0x24, t->pal, func_020a2804(t->id), t->n);
        ALLOC4(t)
        func_0205ec60(node1, 0);
        node1 = node1->next;
        i++;
    cd3:
        if (i < data_0212eb3c.n) goto bd3;
        t = &data_0212ed98[0];
        func_02090a4c(&t->id, t);
        func_0208364c(0x24, t->pal = func_02030214(t->n, 0), t->id + 0x6894000, t->n);
        ALLOC4(t)
        if (func_020d6320() != 0) {
            sz = 0x40;
            func_020d6364(buf, &sz);
            t = &data_0212ed98[1];
            e = func_020a370c(buf);
            t->id = func_020a37dc(e, 0);
            t->n = *(u16 *)(e + 0x12);
            func_0208364c(0x24, t->pal = func_02030214(t->n, 0), t->id + 0x6894000, t->n);
            ALLOC4(t)
        }
        u = &data_0212edd8;
        u->out = func_020d62c4(&u->n);
        u->pal = func_02030214(u->n * 2, 0);
        func_02009650(u->out, u->pal, u->n * 2);
        u->r = func_02030214(u->n * 4, 0);
        u->g = func_02030214(u->n * 4, 0);
        u->b = func_02030214(u->n * 4, 0);
        j = 0;
        goto cd4;
    bd4:
        CALC(u, j, r, g, b)
        j++;
    cd4:
        if (j < u->n) goto bd4;
        break;
    case 0:
        if (data_0212eb3c.b7 == 0) {
            return 0;
        }
        node0 = *(Nd **)(func_020672ec() + 0xc358);
        i0 = 0;
        goto cd6;
    bd6:
        if (node0 == 0) goto ex6;
        t0 = &data_0212eb58[i0];
        j0 = 0;
        goto cd5;
    bd5:
        STEP(t0, j0, r0, g0, b0)
        j0++;
    cd5:
        if ((u32)j0 < t0->n / 2) goto bd5;
        node0 = node0->next;
        i0++;
    cd6:
        if (i0 < data_0212eb3c.n) goto bd6;
    ex6:
        i0 = 0;
        goto cd8;
    bd8:
        if (i0 == 1 && func_020d6320() == 0) goto nx8;
        t0 = &data_0212ed98[i0];
        j0 = 0;
        goto cd7;
    bd7:
        STEP(t0, j0, r0, g0, b0)
        j0++;
    cd7:
        if ((u32)j0 < t0->n / 2) goto bd7;
    nx8:
        i0++;
    cd8:
        if (i0 < 2) goto bd8;
        u0 = &data_0212edd8;
        i0 = 0;
        goto cd9;
    bd9:
        STEP(u0, i0, r2, g2, b2)
        i0++;
    cd9:
        if (i0 < u0->n) goto bd9;
        break;
    default:
        return 0;
    }
    data_0212eb3c.b7 = 1;
    data_0212ed3c.hb4 = a->h6 + 1;
    data_0212eb3c.sc = a->vol;
    data_0212eb3c.cnt = 0;
    return 1;
}
