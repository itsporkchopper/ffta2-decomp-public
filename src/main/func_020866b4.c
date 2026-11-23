#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

typedef struct G {
    s32 cur[2];
    s32 tgt[2];
    s32 step[2];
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
    u32 f2d0 : 1;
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
typedef s8 FadeByte;
extern FadeByte data_0212ee18[];
extern T data_0212eb58[];
extern T data_0212ed98[];
extern U data_0212edd8;
extern struct { u8 pad[0xb4]; u16 hb4; } data_0212ed3c;

extern u8 *func_020672ec(void);
extern u32 func_020a2804(u32 id);
extern s32 func_020836e8(u32 a, u16 *p);
extern s32 func_020859f0(s32 a, s32 b, s32 c);
extern u16 func_02085a18(s32 y, s32 u, s32 v, u8 *ro, u8 *go, u8 *bo);
extern s32 func_020835a4(u32 a, u32 b, u16 *c, u32 size);
extern s32 func_020d6320(void);


void func_020866b4(void)
{
    T *t;
    s32 i;
    s32 k;
    u8 cr;
    u8 cg;
    u32 j;
    T *t2;
    s32 r2;
    s32 g2;
    Nd *node;
    u8 b;
    s32 r;
    s32 g;
    u8 b2;
    u8 cb;

    i = 0;
    goto c0;
b0:
    if (data_0212eb3c.step[i] != 0) {
        data_0212eb3c.cur[i] = data_0212eb3c.cur[i] + data_0212eb3c.step[i];
        if ((data_0212eb3c.step[i] > 0 && data_0212eb3c.cur[i] >= data_0212eb3c.tgt[i])
            || (data_0212eb3c.step[i] < 0 && data_0212eb3c.cur[i] <= data_0212eb3c.tgt[i])) {
            data_0212eb3c.cur[i] = data_0212eb3c.tgt[i];
            data_0212eb3c.step[i] = 0;
        }
    }
    if (data_0212ee18[i] != (data_0212eb3c.cur[i] >> 12)) {
        data_0212ee18[i] = data_0212eb3c.cur[i] >> 12;
        if (i == 0 && data_0212eb3c.f2d0 == 0) {
            data_0212eb3c.f2c0 = 1;
            data_0212eb3c.f2c4 = data_0212ee18[0];
        } else if (i == 1) {
            data_0212eb3c.f2c8 = 1;
            data_0212eb3c.f2cc = data_0212ee18[1];
        }
    }
    i++;
c0:
    if (i < 2) goto b0;

    if (data_0212eb3c.cnt >= data_0212ed3c.hb4) {
        return;
    }
    node = *(Nd **)(func_020672ec() + 0xc358);
    *(volatile u32 *)&data_0212eb3c.cnt = data_0212eb3c.cnt + 1;
    if (node == 0) goto done1;
    i = 0;
    goto c1;
b1:
    if (node == 0) goto done1;
    t = &data_0212eb58[i];
    if (t->b0 == 0 && func_020836e8(func_020a2804(t->id), t->pal) == 0) {
        t->b0 = 1;
        j = 0;
        goto cd1;
    bd1:
        {
            u16 p = t->pal[j];
            b = (u8)((p & 0x7c00) >> 10);
            g = (u8)((p & 0x3e0) >> 5);
            r = p & 0x1f;
            func_02085a18(func_020859f0(r, g, b), -11563, 0x1bbb, &cr, &cg, &cb);
            t->r[j] = (((cr - r) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
            t->g[j] = (((cg - g) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
            t->b[j] = (((cb - b) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
        }
        j++;
    cd1:
        if (j < t->n / 2) goto bd1;
    } else if (t->b0 == 0) {
        goto skip1;
    }
    j = 0;
    goto cd2;
bd2:
    {
        u8 r8, g8, b8;
        u16 p = t->pal[j];
        s32 dg, db;
        r8 = p & 0x1f;
        g8 = (u8)((p & 0x3e0) >> 5);
        b8 = (u8)((p & 0x7c00) >> 10);
        dg = (data_0212eb3c.cnt * t->g[j]) >> 12;
        db = (data_0212eb3c.cnt * t->b[j]) >> 12;
        b8 = db + b8;
        r8 = r8 + ((data_0212eb3c.cnt * t->r[j]) >> 12);
        g8 = g8 + dg;
        if (r8 > 0x1f) r8 = 0x1f;
        if (g8 > 0x1f) g8 = 0x1f;
        if (b8 > 0x1f) b8 = 0x1f;
        t->out[j] = r8 | (g8 << 5) | (b8 << 10);
    }
    j++;
cd2:
    if (j < t->n / 2) goto bd2;
    func_020835a4(1, t->id, t->out, t->n);
skip1:
    node = node->next;
    i++;
c1:
    if (i < data_0212eb3c.n) goto b1;
done1:
    k = 0;
    goto cd5;
bd5:
    if (k == 1 && func_020d6320() == 0) goto nx5;
    t2 = &data_0212ed98[k];
    if (t2->b0 == 0 && func_020836e8(func_020a2804(t2->id), t2->pal) == 0) {
        t2->b0 = 1;
        j = 0;
        goto cd3;
    bd3:
        {
            u16 p = t2->pal[j];
            b2 = (u8)((p & 0x7c00) >> 10);
            g2 = (u8)((p & 0x3e0) >> 5);
            r2 = p & 0x1f;
            func_02085a18(func_020859f0(r2, g2, b2), -11563, 0x1bbb, &cr, &cg, &cb);
            t2->r[j] = (((cr - r2) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
            t2->g[j] = (((cg - g2) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
            t2->b[j] = (((cb - b2) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
        }
        j++;
    cd3:
        if (j < t2->n / 2) goto bd3;
    }
    if (t2->b0 == 1) {
        j = 0;
        goto cd4;
    bd4:
        {
            u8 r8, g8, b8;
            u16 p = t2->pal[j];
            s32 dr, dg, db;
            r8 = p & 0x1f;
            g8 = (u8)((p & 0x3e0) >> 5);
            b8 = (u8)((p & 0x7c00) >> 10);
            dr = (data_0212eb3c.cnt * t2->r[j]) >> 12;
            dg = (data_0212eb3c.cnt * t2->g[j]) >> 12;
            db = (data_0212eb3c.cnt * t2->b[j]) >> 12;
            g8 = g8 + dg;
            b8 = b8 + db;
            r8 = dr + r8;
            if (r8 > 0x1f) r8 = 0x1f;
            if (g8 > 0x1f) g8 = 0x1f;
            if (b8 > 0x1f) b8 = 0x1f;
            t2->out[j] = r8 | (g8 << 5) | (b8 << 10);
        }
        j++;
    cd4:
        if (j < t2->n / 2) goto bd4;
        func_020835a4(1, t2->id, t2->out, t2->n);
    }
nx5:
    k++;
cd5:
    if (k < 2) goto bd5;
    i = 0;
    goto cd6;
bd6:
    {
        u8 r8, g8, b8;
        u16 p = data_0212edd8.pal[i];
        s32 db;
        r8 = p & 0x1f;
        g8 = (u8)((p & 0x3e0) >> 5);
        b8 = (u8)((p & 0x7c00) >> 10);
        db = (data_0212eb3c.cnt * data_0212edd8.b[i]) >> 12;
        r8 = r8 + ((data_0212eb3c.cnt * data_0212edd8.r[i]) >> 12);
        g8 = g8 + ((data_0212eb3c.cnt * data_0212edd8.g[i]) >> 12);
        b8 = db + b8;
        if (r8 > 0x1f) r8 = 0x1f;
        if (g8 > 0x1f) g8 = 0x1f;
        if (b8 > 0x1f) b8 = 0x1f;
        data_0212edd8.out[i] = r8 | (g8 << 5) | (b8 << 10);
    }
    i++;
cd6:
    if (i < data_0212edd8.n) goto bd6;
}
