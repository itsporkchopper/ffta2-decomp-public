#include "types.h"

typedef struct G {
    s32 cur[2];
    s32 tgt[2];
    s32 step[2];
    u8 pad0[0x18 - 0x18];
    u32 cnt;
    u8 pad1[0x2b6 - 0x1c];
    u8 n;
    u8 p2b7;
    u8 sc;
    u8 pad2[0x2c0 - 0x2b9];
    s32 f2c0;
    s8 f2c4;
    u8 pad3[3];
    s32 f2c8;
    s8 f2cc;
    u8 pad4[3];
    u32 f2d0;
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

extern G data_0212eb3c;
extern s32 data_0212eb44[];
extern s32 data_0212eb4c[];
extern s8 data_0212ee18[];
extern T data_0212eb58[];
extern T data_0212ed98[];
extern U data_0212edd8;
extern struct { u8 pad[0xb4]; u16 hb4; } data_0212ed3c;

extern u8 *func_020672ec(void);
extern u32 func_020a2804(u32 id);
extern s32 func_020836e8(u32 a, u16 *p);
extern s32 func_020859f0(s32 a, s32 b, s32 c);
extern u16 func_02085a18(s32 y, s32 u, s32 v, u8 *ro, u8 *go, u8 *bo);
extern s32 _s32_div_f(s32 a, s32 b);
extern void func_020835a4(u32 a, u32 b, u16 *c);
extern s32 func_020d6320(void);

#define CALC(t) { \
    u16 p = (t)->pal[j]; \
    s32 r = p & 0x1f; \
    u8 g = (p & 0x3e0) >> 5; \
    u8 b = (p & 0x7c00) >> 10; \
    func_02085a18(func_020859f0(r, g, b), -11563, 0x1bbb, &cr, &cg, &cb); \
    (t)->r[j] = (((cr - r) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100; \
    (t)->g[j] = (((cg - g) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100; \
    (t)->b[j] = (((cb - b) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100; \
}
#define APPLY(t) { \
    u16 p = (t)->pal[j]; \
    u32 r = (p & 0x1f) + ((u32)(data_0212eb3c.cnt * (t)->r[j]) >> 12); \
    u32 g = ((p & 0x3e0) >> 5) + ((u32)(data_0212eb3c.cnt * (t)->g[j]) >> 12); \
    u32 b = ((p & 0x7c00) >> 10) + ((u32)(data_0212eb3c.cnt * (t)->b[j]) >> 12); \
    if ((u8)r > 0x1f) r = 0x1f; \
    if ((u8)g > 0x1f) g = 0x1f; \
    if ((u8)b > 0x1f) b = 0x1f; \
    (t)->out[j] = (u8)r | ((u8)g << 5) | ((u8)b << 10); \
}
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
void func_020866b4(void)
{
    s32 *step;
    s32 *tgt;
    G *g;
    s8 *last;
    s32 k;
    Nd *node;
    T *t;
    s32 j;
    s32 i;
    U *u;
    u8 cr;
    u8 cg;
    u8 cb;

    g = &data_0212eb3c;
    tgt = data_0212eb44;
    step = data_0212eb4c;
    last = data_0212ee18;
    i = 0;
    goto c0;
b0:
    if (step[i] != 0) {
        g->cur[i] += step[i];
        if ((step[i] > 0 && g->cur[i] >= tgt[i])
            || (step[i] < 0 && g->cur[i] <= tgt[i])) {
            g->cur[i] = tgt[i];
            step[i] = 0;
        }
    }
    if (last[i] != (g->cur[i] >> 12)) {
        last[i] = g->cur[i] >> 12;
        if (i == 0 && (g->f2d0 & 1) == 0) {
            g->f2c0 = 1;
            g->f2c4 = last[0];
        } else if (i == 1) {
            g->f2c8 = 1;
            g->f2cc = last[1];
        }
    }
    i++;
c0:
    if (i < 2) goto b0;

    if (data_0212eb3c.cnt >= data_0212ed3c.hb4) {
        return;
    }
    node = *(Nd **)(func_020672ec() + 0xc358);
    data_0212eb3c.cnt = data_0212eb3c.cnt + 1;
    if (node != 0) {
        i = 0;
        goto c1;
b1:
        if (node == 0) {
            goto done1;
        }
        t = &data_0212eb58[i];
        if (t->b0 == 0 && func_020836e8(func_020a2804(t->id), t->pal) == 0) {
            t->b0 = 1;
            j = 0;
            goto cd1;
            bd1:
                CALC(t)
            
            nx1:
            j++;
            cd1:
            if ((u32)j < t->n / 2) goto bd1;
            ex1:;
            goto l2;
        }
        if (t->b0 == 0) goto skip1;
l2:
        j = 0;
        goto cd2;
        bd2:
            APPLY(t)
        
        nx2:
        j++;
        cd2:
        if ((u32)j < t->n / 2) goto bd2;
        ex2:;
        func_020835a4(1, t->id, t->out);
skip1:
        node = node->next;
        i++;
c1:
        if (i < data_0212eb3c.n) goto b1;
    }
done1:
    k = 0;
    goto cd5;
    bd5:
        if (k == 1 && func_020d6320() == 0) {
            goto nx5;
        }
        t = &data_0212ed98[k];
        if (t->b0 == 0 && func_020836e8(func_020a2804(t->id), t->pal) == 0) {
            t->b0 = 1;
            j = 0;
            goto cd3;
            bd3:
                CALC(t)
            
            nx3:
            j++;
            cd3:
            if ((u32)j < t->n / 2) goto bd3;
            ex3:;
        }
        if (t->b0 == 1) {
            j = 0;
            goto cd4;
            bd4:
                APPLY(t)
            
            nx4:
            j++;
            cd4:
            if ((u32)j < t->n / 2) goto bd4;
            ex4:;
            func_020835a4(1, t->id, t->out);
        }
    
    nx5:
    k++;
    cd5:
    if (k < 2) goto bd5;
    ex5:;
    u = &data_0212edd8;
    j = 0;
    goto cd6;
    bd6:
        APPLY(u)
    
    nx6:
    j++;
    cd6:
    if (j < u->n) goto bd6;
    ex6:;
}
