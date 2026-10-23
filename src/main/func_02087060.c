#include "types.h"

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
extern s32 _s32_div_f(s32 a, s32 b);
extern s32 func_020d6320(void);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_02009650(void *s, void *d, u32 n);
extern u32 func_0205eb7c(void *p, void *node, void *o);
extern u32 func_0205ebfc(void *node);
extern void func_0205ec60(void *node, u32 z);
extern void func_0208364c(u32 a, void *b, u32 c, u32 d);
extern void func_02090a4c(void *a, void *b);
extern void func_020d6364(void *a, void *b);
extern void *func_020a370c(void *a);
extern u32 func_020a37dc(void *a, u32 b);
extern u32 func_020d62c4(void *a);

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
#define CALC(t) { \
    u16 p = (t)->pal[j]; \
    s32 r = p & 0x1f; \
    s32 g = (p & 0x3e0) >> 5; \
    s32 b = (p & 0x7c00) >> 10; \
    func_02085a18(func_020859f0(r, g, b), -11563, 0x1bbb, &cr, &cg, &cb); \
    (t)->r[j] = (((cr - r) << 12) * a->vol / (a->h6 + 1)) / 100; \
    (t)->g[j] = (((cg - g) << 12) * a->vol / (a->h6 + 1)) / 100; \
    (t)->b[j] = (((cb - b) << 12) * a->vol / (a->h6 + 1)) / 100; \
}
#define STEP(t) { \
    u16 p = (t)->pal[j]; \
    s32 r = p & 0x1f; \
    s32 g = (p & 0x3e0) >> 5; \
    s32 b = (p & 0x7c00) >> 10; \
    u32 hb = data_0212ed3c.hb4; \
    cr = r + ((hb * (t)->r[j]) >> 12); \
    cg = g + ((hb * (t)->g[j]) >> 12); \
    cb = b + ((hb * (t)->b[j]) >> 12); \
    (t)->r[j] = (((100 - a->vol) * ((r - cr) << 12)) / (a->h6 + 1)) / 100; \
    (t)->g[j] = (((100 - a->vol) * ((g - cg) << 12)) / (a->h6 + 1)) / 100; \
    (t)->b[j] = (((100 - a->vol) * ((b - cb) << 12)) / (a->h6 + 1)) / 100; \
    if (cr > 0x1f) cr = 0x1f; \
    if (cg > 0x1f) cg = 0x1f; \
    if (cb > 0x1f) cb = 0x1f; \
    (t)->out[j] = cr | (cg << 5) | (cb << 10); \
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 func_02087060(A *a0)
{
    G *g;
    U *u;
    Nd *node;
    u8 *s;
    s32 i;
    T *t;
    s32 j;
    s32 k;
    u8 cr;
    u8 cg;
    u8 cb;
    u8 sp14[0x40];
    A *a;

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
        g = &data_0212eb3c;
        if (g->b7 == 1) {
            i = 0;
            goto cd1;
            bd1:
                t = &data_0212eb58[i];
                FREE5(t)
            
            nx1:
            i++;
            cd1:
            if (i < g->n) goto bd1;
            ex1:;
            k = 0;
            goto cd2;
            bd2:
                if (k == 1 && func_020d6320() == 0) {
                    goto nx2;
                }
                t = &data_0212ed98[k];
                FREE5(t)
            
            nx2:
            k++;
            cd2:
            if (k < 2) goto bd2;
            ex2:;
            u = &data_0212edd8;
            if (u->pal != 0) func_02030454(u->pal);
            if (u->r != 0) func_02030454(u->r);
            if (u->g != 0) func_02030454(u->g);
            if (u->b != 0) func_02030454(u->b);
            func_02009594(data_0212eb54, 0, 0x2a8);
            data_0212eb3c.f2bc = -1;
        }
        s = func_020672ec();
        node = *(Nd **)(s + 0xc358);
        data_0212eb3c.n = 0;
        while (node != 0) {
            data_0212eb3c.n++;
            node = node->next;
        }
        node = *(Nd **)(s + 0xc358);
        i = 0;
        goto cd3;
        bd3:
            t = &data_0212eb58[i];
            t->n = func_0205eb7c(s + 0x1b8 + 0x9c00, node, sp14);
            t->id = func_0205ebfc(node);
            t->pal = func_02030214(t->n, 0);
            func_0208364c(0x24, t->pal, func_020a2804(t->id), t->n);
            ALLOC4(t)
            func_0205ec60(node, 0);
            node = node->next;
        
        nx3:
        i++;
        cd3:
        if (i < data_0212eb3c.n) goto bd3;
        ex3:;
        t = &data_0212ed98[0];
        func_02090a4c(&t->id, t);
        t->pal = func_02030214(t->n, 0);
        func_0208364c(0x24, t->pal, t->id + 0x6894000, t->n);
        ALLOC4(t)
        if (func_020d6320() != 0) {
            u32 sz = 0x40;
            func_020d6364(sp14, &sz);
            {
                void *e = func_020a370c(sp14);
                t = &data_0212ed98[1];
                t->id = func_020a37dc(e, 0);
                t->n = *(u16 *)((u8 *)e + 0x12);
            }
            t->pal = func_02030214(t->n, 0);
            func_0208364c(0x24, t->pal, t->id + 0x6894000, t->n);
            ALLOC4(t)
        }
        u = &data_0212edd8;
        u->out = (u16 *)func_020d62c4(&u->n);
        u->pal = func_02030214(u->n * 2, 0);
        func_02009650(u->out, u->pal, u->n * 2);
        u->r = func_02030214(u->n * 4, 0);
        u->g = func_02030214(u->n * 4, 0);
        u->b = func_02030214(u->n * 4, 0);
        j = 0;
        goto cd4;
        bd4:
            CALC(u)
        
        nx4:
        j++;
        cd4:
        if (j < u->n) goto bd4;
        ex4:;
        break;
    case 0:
        if (data_0212eb3c.b7 == 0) {
            return 0;
        }
        node = *(Nd **)(func_020672ec() + 0xc358);
        i = 0;
        goto cd6;
        bd6:
            if (node == 0) {
                goto ex6;
            }
            t = &data_0212eb58[i];
            j = 0;
            goto cd5;
            bd5:
                STEP(t)
            
            nx5:
            j++;
            cd5:
            if ((u32)j < t->n / 2) goto bd5;
            ex5:;
            node = node->next;
        
        nx6:
        i++;
        cd6:
        if (i < data_0212eb3c.n) goto bd6;
        ex6:;
        k = 0;
        goto cd8;
        bd8:
            if (k == 1 && func_020d6320() == 0) {
                goto nx8;
            }
            t = &data_0212ed98[k];
            j = 0;
            goto cd7;
            bd7:
                STEP(t)
            
            nx7:
            j++;
            cd7:
            if ((u32)j < t->n / 2) goto bd7;
            ex7:;
        
        nx8:
        k++;
        cd8:
        if (k < 2) goto bd8;
        ex8:;
        u = &data_0212edd8;
        j = 0;
        goto cd9;
        bd9:
            STEP(u)
        
        nx9:
        j++;
        cd9:
        if (j < u->n) goto bd9;
        ex9:;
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
