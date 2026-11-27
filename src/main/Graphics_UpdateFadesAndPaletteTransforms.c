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

extern G gGraphicsCurrentScreenFadeValues;
typedef s8 FadeByte;
extern FadeByte gGraphicsPreviousScreenFadeLevelsStorage[];
extern T gGraphicsFirstActorPaletteTransformBufferState[];
extern T gGraphicsMapPaletteTransformState[];
extern U gGraphicsBackdropPaletteTransformBuffers;
extern struct { u8 pad[0xb4]; u16 hb4; } data_0212ed3c;

extern u8 *Battle_GetContext(void);
extern u32 PaletteHeap_GetMappedAddress(u32 id);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32 a, u16 *p);
extern s32 Color_CalculateLumaFx32(s32 a, s32 b, s32 c);
extern u16 Color_ConvertLumaChromaToBgr555(s32 y, s32 u, s32 v, u8 *ro, u8 *go, u8 *bo);
extern s32 TransferQueue_Push(u32 a, u32 b, u16 *c, u32 size);
extern s32 Scene3D_HasWeatherResource(void);

#define CALC(t, vr, vg, vb) { \
    u16 p = (t)->pal[j]; \
    vb = (u8)((p & 0x7c00) >> 10); \
    vg = (u8)((p & 0x3e0) >> 5); \
    vr = p & 0x1f; \
    Color_ConvertLumaChromaToBgr555(Color_CalculateLumaFx32(vr, vg, vb), -11563, 0x1bbb, &cr, &cg, &cb); \
    (t)->r[j] = (((cr - vr) << 12) * gGraphicsCurrentScreenFadeValues.sc / data_0212ed3c.hb4) / 100; \
    (t)->g[j] = (((cg - vg) << 12) * gGraphicsCurrentScreenFadeValues.sc / data_0212ed3c.hb4) / 100; \
    (t)->b[j] = (((cb - vb) << 12) * gGraphicsCurrentScreenFadeValues.sc / data_0212ed3c.hb4) / 100; \
}
/* Each channel's extract (xr, xg, xb) and delta (dr, dg, db) is read once, so
 * expression propagation folds both into the sum, delta first. Summing into the
 * extract's own variable would keep red's extract a separate earlier statement:
 * r8's first clamp test shares the block, a second use. */
#define APPLY(t, jj, r8) { \
    u16 p = (t)->pal[jj]; \
    s32 dr, dg, db; \
    u8 xr, xg, xb; \
    xr = p & 0x1f; \
    xg = (p & 0x3e0) >> 5; \
    xb = (p & 0x7c00) >> 10; \
    dr = (gGraphicsCurrentScreenFadeValues.cnt * (t)->r[jj]) >> 12; \
    dg = (gGraphicsCurrentScreenFadeValues.cnt * (t)->g[jj]) >> 12; \
    db = (gGraphicsCurrentScreenFadeValues.cnt * (t)->b[jj]) >> 12; \
    r8 = dr + xr; \
    g8 = dg + xg; \
    b8 = db + xb; \
    if (r8 > 0x1f) r8 = 0x1f; \
    if (g8 > 0x1f) g8 = 0x1f; \
    if (b8 > 0x1f) b8 = 0x1f; \
    (t)->out[jj] = r8 | (g8 << 5) | (b8 << 10); \
}

void Graphics_UpdateFadesAndPaletteTransforms(void)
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
    U *u;
    u8 b;
    s32 r;
    s32 g;
    u8 b2;
    u8 cb;
    u8 ra, rb, rc;
    u8 g8, b8;

    i = 0;
    goto c0;
b0:
    if (gGraphicsCurrentScreenFadeValues.step[i] != 0) {
        gGraphicsCurrentScreenFadeValues.cur[i] = gGraphicsCurrentScreenFadeValues.cur[i] + gGraphicsCurrentScreenFadeValues.step[i];
        if ((gGraphicsCurrentScreenFadeValues.step[i] > 0 && gGraphicsCurrentScreenFadeValues.cur[i] >= gGraphicsCurrentScreenFadeValues.tgt[i])
            || (gGraphicsCurrentScreenFadeValues.step[i] < 0 && gGraphicsCurrentScreenFadeValues.cur[i] <= gGraphicsCurrentScreenFadeValues.tgt[i])) {
            gGraphicsCurrentScreenFadeValues.cur[i] = gGraphicsCurrentScreenFadeValues.tgt[i];
            gGraphicsCurrentScreenFadeValues.step[i] = 0;
        }
    }
    if (gGraphicsPreviousScreenFadeLevelsStorage[i] != (gGraphicsCurrentScreenFadeValues.cur[i] >> 12)) {
        gGraphicsPreviousScreenFadeLevelsStorage[i] = gGraphicsCurrentScreenFadeValues.cur[i] >> 12;
        if (i == 0 && gGraphicsCurrentScreenFadeValues.f2d0 == 0) {
            gGraphicsCurrentScreenFadeValues.f2c0 = 1;
            gGraphicsCurrentScreenFadeValues.f2c4 = gGraphicsPreviousScreenFadeLevelsStorage[0];
        } else if (i == 1) {
            gGraphicsCurrentScreenFadeValues.f2c8 = 1;
            gGraphicsCurrentScreenFadeValues.f2cc = gGraphicsPreviousScreenFadeLevelsStorage[1];
        }
    }
    i++;
c0:
    if (i < 2) goto b0;

    if (gGraphicsCurrentScreenFadeValues.cnt >= data_0212ed3c.hb4) {
        return;
    }
    node = *(Nd **)(Battle_GetContext() + 0xc358);
    *(volatile u32 *)&gGraphicsCurrentScreenFadeValues.cnt = gGraphicsCurrentScreenFadeValues.cnt + 1;
    if (node == 0) goto done1;
    i = 0;
    goto c1;
b1:
    if (node == 0) goto done1;
    t = &gGraphicsFirstActorPaletteTransformBufferState[i];
    if (t->b0 == 0 && GraphicsTransferQueue_ContainsTransfer(PaletteHeap_GetMappedAddress(t->id), t->pal) == 0) {
        t->b0 = 1;
        j = 0;
        goto cd1;
    bd1:
        CALC(t, r, g, b)
        j++;
    cd1:
        if (j < t->n / 2) goto bd1;
    } else if (t->b0 == 0) {
        goto skip1;
    }
    j = 0;
    goto cd2;
bd2:
    APPLY(t, j, ra)
    j++;
cd2:
    if (j < t->n / 2) goto bd2;
    TransferQueue_Push(1, t->id, t->out, t->n);
skip1:
    node = node->next;
    i++;
c1:
    if (i < gGraphicsCurrentScreenFadeValues.n) goto b1;
done1:
    k = 0;
    goto cd5;
bd5:
    if (k == 1 && Scene3D_HasWeatherResource() == 0) goto nx5;
    t2 = &gGraphicsMapPaletteTransformState[k];
    if (t2->b0 == 0 && GraphicsTransferQueue_ContainsTransfer(PaletteHeap_GetMappedAddress(t2->id), t2->pal) == 0) {
        t2->b0 = 1;
        j = 0;
        goto cd3;
    bd3:
        CALC(t2, r2, g2, b2)
        j++;
    cd3:
        if (j < t2->n / 2) goto bd3;
    }
    if (t2->b0 == 1) {
        j = 0;
        goto cd4;
    bd4:
        APPLY(t2, j, rb)
        j++;
    cd4:
        if (j < t2->n / 2) goto bd4;
        TransferQueue_Push(1, t2->id, t2->out, t2->n);
    }
nx5:
    k++;
cd5:
    if (k < 2) goto bd5;
    u = &gGraphicsBackdropPaletteTransformBuffers;
    i = 0;
    goto cd6;
bd6:
    APPLY(u, i, rc)
    i++;
cd6:
    if (i < u->n) goto bd6;
}
