#include "types.h"

typedef struct G {
    s32 cur[2];
    s32 tgt[2];
    s32 step[2];
    u8 pad0[0x18 - 0x18];
    s32 cnt;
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
extern s32 func_02019d3c(s32 a, s32 b);
extern void func_020835a4(u32 a, u32 b, u16 *c);
extern s32 func_020d6320(void);

void func_020866b4(void)
{
    s32 i;
    s32 j;
    u32 k;
    Nd *node;
    T *t;
    U *u;
    u8 cb[3];

    for (i = 0; i < 2; i++) {
        if (data_0212eb4c[i] != 0) {
            data_0212eb3c.cur[i] += data_0212eb4c[i];
            if ((data_0212eb4c[i] > 0 && data_0212eb3c.cur[i] >= data_0212eb44[i])
                || (data_0212eb4c[i] < 0 && data_0212eb3c.cur[i] <= data_0212eb44[i])) {
                data_0212eb3c.cur[i] = data_0212eb44[i];
                data_0212eb4c[i] = 0;
            }
        }
        if (data_0212ee18[i] != (data_0212eb3c.cur[i] >> 12)) {
            data_0212ee18[i] = data_0212eb3c.cur[i] >> 12;
            if (i == 0 && (data_0212eb3c.f2d0 & 1) == 0) {
                data_0212eb3c.f2c0 = 1;
                data_0212eb3c.f2c4 = data_0212ee18[0];
            } else if (i == 1) {
                data_0212eb3c.f2c8 = 1;
                data_0212eb3c.f2cc = data_0212ee18[1];
            }
        }
    }
    if (data_0212eb3c.cnt >= data_0212ed3c.hb4) {
        return;
    }
    node = *(Nd **)(func_020672ec() + 0xc358);
    data_0212eb3c.cnt = data_0212eb3c.cnt + 1;
    if (node != 0) {
        for (i = 0; i < data_0212eb3c.n; i++) {
            if (node == 0) {
                break;
            }
            t = &data_0212eb58[i];
            if (t->b0 == 0 && func_020836e8(func_020a2804(t->id), t->pal) == 0) {
                t->b0 = 1;
                for (j = 0; (u32)j < t->n / 2; j++) {
                    u16 p = t->pal[j];
                    u32 r = p & 0x1f;
                    u32 g = (p & 0x3e0) >> 5;
                    u32 b = (p & 0x7c00) >> 10;
                    func_02085a18(func_020859f0(r, g, b), -11563, 0x1bbb, &cb[0], &cb[1], &cb[2]);
                    t->r[j] = (((cb[0] - r) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
                    t->g[j] = (((cb[1] - g) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
                    t->b[j] = (((cb[2] - b) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
                }
            } else if (t->b0 == 0) {
                goto skip1;
            }
            for (j = 0; (u32)j < t->n / 2; j++) {
                u16 p = t->pal[j];
                u32 r = (p & 0x1f) + ((u32)(data_0212eb3c.cnt * t->r[j]) >> 12);
                u32 g = ((p & 0x3e0) >> 5) + ((u32)(data_0212eb3c.cnt * t->g[j]) >> 12);
                u32 b = ((p & 0x7c00) >> 10) + ((u32)(data_0212eb3c.cnt * t->b[j]) >> 12);
                if ((u8)r > 0x1f) r = 0x1f;
                if ((u8)g > 0x1f) g = 0x1f;
                if ((u8)b > 0x1f) b = 0x1f;
                t->out[j] = (u8)r | ((u8)g << 5) | ((u8)b << 10);
            }
            func_020835a4(1, t->id, t->out);
skip1:
            node = node->next;
        }
    }
    for (k = 0; (s32)k < 2; k++) {
        if (k == 1 && func_020d6320() == 0) {
            continue;
        }
        t = &data_0212ed98[k];
        if (t->b0 == 0 && func_020836e8(func_020a2804(t->id), t->pal) == 0) {
            t->b0 = 1;
            for (j = 0; (u32)j < t->n / 2; j++) {
                u16 p = t->pal[j];
                u32 r = p & 0x1f;
                u32 g = (p & 0x3e0) >> 5;
                u32 b = (p & 0x7c00) >> 10;
                func_02085a18(func_020859f0(r, g, b), -11563, 0x1bbb, &cb[0], &cb[1], &cb[2]);
                t->r[j] = (((cb[0] - r) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
                t->g[j] = (((cb[1] - g) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
                t->b[j] = (((cb[2] - b) << 12) * data_0212eb3c.sc / data_0212ed3c.hb4) / 100;
            }
        }
        if (t->b0 == 1) {
            for (j = 0; (u32)j < t->n / 2; j++) {
                u16 p = t->pal[j];
                u32 r = (p & 0x1f) + ((u32)(data_0212eb3c.cnt * t->r[j]) >> 12);
                u32 g = ((p & 0x3e0) >> 5) + ((u32)(data_0212eb3c.cnt * t->g[j]) >> 12);
                u32 b = ((p & 0x7c00) >> 10) + ((u32)(data_0212eb3c.cnt * t->b[j]) >> 12);
                if ((u8)r > 0x1f) r = 0x1f;
                if ((u8)g > 0x1f) g = 0x1f;
                if ((u8)b > 0x1f) b = 0x1f;
                t->out[j] = (u8)r | ((u8)g << 5) | ((u8)b << 10);
            }
            func_020835a4(1, t->id, t->out);
        }
    }
    u = &data_0212edd8;
    for (j = 0; j < u->n; j++) {
        u16 p = u->pal[j];
        u32 r = (p & 0x1f) + ((u32)(data_0212eb3c.cnt * u->r[j]) >> 12);
        u32 g = ((p & 0x3e0) >> 5) + ((u32)(data_0212eb3c.cnt * u->g[j]) >> 12);
        u32 b = ((p & 0x7c00) >> 10) + ((u32)(data_0212eb3c.cnt * u->b[j]) >> 12);
        if ((u8)r > 0x1f) r = 0x1f;
        if ((u8)g > 0x1f) g = 0x1f;
        if ((u8)b > 0x1f) b = 0x1f;
        u->out[j] = (u8)r | ((u8)g << 5) | ((u8)b << 10);
    }
}
