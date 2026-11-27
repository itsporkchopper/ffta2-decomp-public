#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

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

extern G gGraphicsCurrentScreenFadeValues;
extern T gGraphicsFirstActorPaletteTransformBufferState[];
extern T gGraphicsMapPaletteTransformState[];
extern U gGraphicsBackdropPaletteTransformBuffers;
extern u8 gGraphicsPaletteTransformElapsedSteps[];
extern struct { u8 pad[0xb4]; u16 hb4; } data_0212ed3c;

extern u8 *Battle_GetContext(void);
extern void Mem_FreeAny(void *p);
extern void *Mem_AllocByCategory(u32 n, u32 z);
extern u32 PaletteHeap_GetMappedAddress(u32 id);
extern s32 Color_CalculateLumaFx32(s32 a, s32 b, s32 c);
extern u16 Color_ConvertLumaChromaToBgr555(s32 y, s32 u, s32 v, u8 *ro, u8 *go, u8 *bo);
extern s32 Scene3D_HasWeatherResource(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MI_CpuCopy8(void *s, void *d, u32 n);
extern u32 UnitActor_GetPaletteData(void *p, void *node, void *o);
extern u32 UnitActor_GetPaletteAddress(void *node);
extern void UnitActor_SetPaletteUpdatesEnabled(void *node, u32 z);
extern void TransferQueue_PushPriority(u32 a, void *b, u32 c, u32 d);
extern void Map_GetPaletteAddressAndSize(void *a, void *b);
extern void Scene3D_GetWeatherResourceName(void *a, void *b);
extern u8 *UiTexture_FindByName(void *a);
extern u32 UiTexture_GetPaletteAddress(void *a, u32 b);
extern u16 *Scene3D_GetBackdropGradientColors(void *a);


#define FREE5(t) { \
    if ((t)->pal != 0) Mem_FreeAny((t)->pal); \
    if ((t)->out != 0) Mem_FreeAny((t)->out); \
    if ((t)->r != 0) Mem_FreeAny((t)->r); \
    if ((t)->g != 0) Mem_FreeAny((t)->g); \
    if ((t)->b != 0) Mem_FreeAny((t)->b); \
}
#define ALLOC4(t) { \
    (t)->out = Mem_AllocByCategory((t)->n, 0); \
    (t)->r = Mem_AllocByCategory(((t)->n >> 1) << 2, 0); \
    (t)->g = Mem_AllocByCategory(((t)->n >> 1) << 2, 0); \
    (t)->b = Mem_AllocByCategory(((t)->n >> 1) << 2, 0); \
}

/* Locals are deliberately shared across unrelated roles (one counter j0 for every
 * outer loop, one T pointer t, reused channel/clamp temps): under opt_lifetimes off
 * this sharing reproduces the original register allocation. */
s32 Graphics_ConfigureScenePaletteTransform(A *a0)
{
    u8 b;
    T *t0;
    s32 n1;
    s32 j;
    s32 r;
    u8 y2;
    u32 x;
    u8 r0;
    Nd *node0;
    u32 bb9;
    s32 m;
    U *un;
    u8 *s;
    u8 b2;
    u32 x1;
    A *a;
    u8 cr;
    u8 buf[0x40];
    u8 cg;
    T *t;
    s32 i0;
    s32 w;
    s32 j0;
    u32 x2;
    u32 rr9;
    u16 p2;
    u8 *e;
    u32 q;
    u32 sz;
    u8 cb;
    u8 xr;
    Nd *node1;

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
        if (gGraphicsCurrentScreenFadeValues.b7 == 1) {
            j0 = 0;
            goto cd1;
        bd1:
            t0 = &gGraphicsFirstActorPaletteTransformBufferState[j0];
            FREE5(t0)
            j0++;
        cd1:
            if (j0 < gGraphicsCurrentScreenFadeValues.n) goto bd1;
            j0 = 0;
            goto cd2;
        bd2:
            if (j0 == 1 && Scene3D_HasWeatherResource() == 0) goto nx2;
            t = &gGraphicsMapPaletteTransformState[j0];
            FREE5(t)
        nx2:
            j0++;
        cd2:
            if (j0 < 2) goto bd2;
            t = (T *)&gGraphicsBackdropPaletteTransformBuffers;
            if (((U *)t)->pal != 0) Mem_FreeAny(((U *)t)->pal);
            if (((U *)t)->r != 0) Mem_FreeAny(((U *)t)->r);
            if (((U *)t)->g != 0) Mem_FreeAny(((U *)t)->g);
            if (((U *)t)->b != 0) Mem_FreeAny(((U *)t)->b);
            MI_CpuFill8(gGraphicsPaletteTransformElapsedSteps, 0, 0x2a8);
            gGraphicsCurrentScreenFadeValues.f2bc = -1;
        }
        s = Battle_GetContext();
        node1 = *(Nd **)(s + 0xc358);
        gGraphicsCurrentScreenFadeValues.n = 0;
        goto wc;
    wb:
        gGraphicsCurrentScreenFadeValues.n++;
        node1 = node1->next;
    wc:
        if (node1 != 0) goto wb;
        node1 = *(Nd **)(s + 0xc358);
        j0 = 0;
        goto cd3;
    bd3:
        t = &gGraphicsFirstActorPaletteTransformBufferState[j0];
        t->n = UnitActor_GetPaletteData(s + 0x1b8 + 0x9c00, node1, &x);
        t->id = UnitActor_GetPaletteAddress(node1);
        t->pal = Mem_AllocByCategory(t->n, 0);
        TransferQueue_PushPriority(0x24, t->pal, PaletteHeap_GetMappedAddress(t->id), t->n);
        ALLOC4(t)
        UnitActor_SetPaletteUpdatesEnabled(node1, 0);
        node1 = node1->next;
        j0++;
    cd3:
        if (j0 < gGraphicsCurrentScreenFadeValues.n) goto bd3;
        t = &gGraphicsMapPaletteTransformState[0];
        Map_GetPaletteAddressAndSize(&t->id, t);
        TransferQueue_PushPriority(0x24, t->pal = Mem_AllocByCategory(t->n, 0), t->id + 0x6894000, t->n);
        ALLOC4(t)
        if (Scene3D_HasWeatherResource() != 0) {
            sz = 0x40;
            Scene3D_GetWeatherResourceName(buf, &sz);
            t = &gGraphicsMapPaletteTransformState[1];
            e = UiTexture_FindByName(buf);
            t->id = UiTexture_GetPaletteAddress(e, 0);
            t->n = *(u16 *)(e + 0x12);
            TransferQueue_PushPriority(0x24, t->pal = Mem_AllocByCategory(t->n, 0), t->id + 0x6894000, t->n);
            ALLOC4(t)
        }
        un = &gGraphicsBackdropPaletteTransformBuffers;
        un->out = Scene3D_GetBackdropGradientColors(&un->n);
        un->pal = Mem_AllocByCategory(un->n * 2, 0);
        MI_CpuCopy8(un->out, un->pal, un->n * 2);
        un->r = Mem_AllocByCategory(un->n * 4, 0);
        un->g = Mem_AllocByCategory(un->n * 4, 0);
        un->b = Mem_AllocByCategory(un->n * 4, 0);
        j0 = 0;
        goto cd4;
    bd4:
        {
        i0 = un->pal[j0];
        j = i0 & 0x1f;
        y2 = (u8)((i0 & 0x3e0) >> 5);
        r = (u8)((i0 & 0x7c00) >> 10);
        Color_ConvertLumaChromaToBgr555(Color_CalculateLumaFx32(j, y2, r), -11563, 0x1bbb, &cr, &cg, &cb);
        un->r[j0] = ((((s32)cr - (s32)j) * 4096) * a->vol / (a->h6 + 1)) / 100;
        un->g[j0] = ((((s32)cg - (s32)y2) * 4096) * a->vol / (a->h6 + 1)) / 100;
        un->b[j0] = ((((s32)cb - (s32)r) * 4096) * a->vol / (a->h6 + 1)) / 100;
        }
        j0++;
    cd4:
        if (j0 < un->n) goto bd4;
        break;
    case 0:
        if (gGraphicsCurrentScreenFadeValues.b7 == 0) {
            return 0;
        }
        node0 = *(Nd **)(Battle_GetContext() + 0xc358);
        j0 = 0;
        goto cd6;
    bd6:
        if (node0 == 0) goto ex6;
        t = &gGraphicsFirstActorPaletteTransformBufferState[j0];
        i0 = 0;
        goto cd5;
    bd5:
        {
        m = t->pal[i0];
        x1 = data_0212ed3c.hb4;
        r0 = m & 0x1f;
        w = (u8)((m & 0x3e0) >> 5);
        p2 = (u8)((m & 0x7c00) >> 10);
        cr = r0 + ((s32)((u32)x1 * (u32)t->r[i0]) >> 12);
        cg = w + ((s32)((u32)x1 * (u32)t->g[i0]) >> 12);
        cb = p2 + ((s32)((u32)x1 * (u32)t->b[i0]) >> 12);
        t->r[i0] = ((((s32)r0 - (s32)cr) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100;
        t->g[i0] = ((((s32)w - (s32)cg) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100;
        t->b[i0] = ((((s32)p2 - (s32)cb) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100;
        { x2 = cb; b = cg; xr = cr;
        if (xr > 0x1f) xr = 0x1f;
        if (b > 0x1f) b = 0x1f;
        if (x2 > 0x1f) x2 = 0x1f;
        t->pal[i0] = xr | (b << 5) | (x2 << 10); }
        }
        i0++;
    cd5:
        if ((u32)i0 < t->n / 2) goto bd5;
        node0 = node0->next;
        j0++;
    cd6:
        if (j0 < gGraphicsCurrentScreenFadeValues.n) goto bd6;
    ex6:
        j0 = 0;
        goto cd8;
    bd8:
        if (j0 == 1 && Scene3D_HasWeatherResource() == 0) goto nx8;
        t = &gGraphicsMapPaletteTransformState[j0];
        r = 0;
        goto cd7;
    bd7:
        {
        m = t->pal[r];
        x1 = data_0212ed3c.hb4;
        y2 = m & 0x1f;
        w = (u8)((m & 0x3e0) >> 5);
        p2 = (u8)((m & 0x7c00) >> 10);
        cr = y2 + ((s32)((u32)x1 * (u32)t->r[r]) >> 12);
        cg = w + ((s32)((u32)x1 * (u32)t->g[r]) >> 12);
        cb = p2 + ((s32)((u32)x1 * (u32)t->b[r]) >> 12);
        t->r[r] = ((((s32)y2 - (s32)cr) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100;
        t->g[r] = ((((s32)w - (s32)cg) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100;
        t->b[r] = ((((s32)p2 - (s32)cb) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100;
        { x1 = cb; b2 = cg; r0 = cr;
        if (r0 > 0x1f) r0 = 0x1f;
        if (b2 > 0x1f) b2 = 0x1f;
        if (x1 > 0x1f) x1 = 0x1f;
        t->pal[r] = r0 | (b2 << 5) | (x1 << 10); }
        }
        r++;
    cd7:
        if ((u32)r < t->n / 2) goto bd7;
    nx8:
        j0++;
    cd8:
        if (j0 < 2) goto bd8;
        t0 = (T *)&gGraphicsBackdropPaletteTransformBuffers;
        j0 = 0;
        goto cd9;
    bd9:
        {
        n1 = ((U *)t0)->pal[j0];
        b2 = n1 & 0x1f;
        x1 = data_0212ed3c.hb4;
        w = (u8)((n1 & 0x3e0) >> 5);
        p2 = (u8)((n1 & 0x7c00) >> 10);
        cr = b2 + ((s32)((u32)x1 * (u32)((U *)t0)->r[j0]) >> 12);
        cg = w + ((s32)((u32)x1 * (u32)((U *)t0)->g[j0]) >> 12);
        cb = p2 + ((s32)((u32)x1 * (u32)((U *)t0)->b[j0]) >> 12);
        ((U *)t0)->r[j0] = ((((s32)b2 - (s32)cr) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100;
        ((U *)t0)->g[j0] = ((((s32)w - (s32)cg) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100;
        ((U *)t0)->b[j0] = ((((s32)p2 - (s32)cb) * 4096) * (100 - a->vol) / (a->h6 + 1)) / 100;
        { rr9 = cb; q = cg; bb9 = cr;
        if (bb9 > 0x1f) bb9 = 0x1f;
        if (q > 0x1f) q = 0x1f;
        if (rr9 > 0x1f) rr9 = 0x1f;
        ((U *)t0)->pal[j0] = bb9 | (q << 5) | (rr9 << 10); }
        }
        j0++;
    cd9:
        if (j0 < ((U *)t0)->n) goto bd9;
        break;
    default:
        return 0;
    }
    gGraphicsCurrentScreenFadeValues.b7 = 1;
    data_0212ed3c.hb4 = a->h6 + 1;
    gGraphicsCurrentScreenFadeValues.sc = a->vol;
    gGraphicsCurrentScreenFadeValues.cnt = 0;
    return 1;
}
