#include "types.h"
#pragma opt_lifetimes off

typedef struct V4 { s32 a, b, c, d; } V4;
typedef struct Gl { u8 pad[0x228]; u32 lo : 5; u32 b5 : 1; u32 b6 : 1; } Gl;
typedef struct T { u8 pad[0x10]; u32 w; u32 h; } T;
typedef struct K { u8 pad[0x150]; u8 f150; u8 pad2[3]; T *f154; } K;
typedef struct O {
    u8 f0; u8 pad1[0xf]; K *k; u8 pad2[0xe4];
    u32 f0f8; u32 padfc; s32 f100; s32 f104; u8 pad3[0xf0];
    s32 f1f8; s32 f1fc; u8 pad4[0x0c]; s32 f20c; s32 f210;
} O;

extern Gl *gEfxCurrentInstance;
extern const s16 gFxSinCosFirstQuadrantView[];
extern void G2x_SetBlendAlpha_(s32 a, s32 b, s32 c, s32 d, s32 e);
extern s32 Map_IsInitialized(void);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 DualScreen3D_GetSwapParity(void);
extern void Map_GetViewPosition(s16 *a, s16 *b);
extern s32 FX_Div(s32 a, s32 b);
extern void MTX_Scale22_(s32 *m, u32 a, u32 b);
extern void MTX_Concat22(void *a, void *b, void *c);
extern void Graphics_QueueBg3AffineUpdate(V4 v, s16 a, s16 b, s16 c, s16 d);

void EfxElement_ApplyBg3BlendAndQueueAffine(O *o)
{
    V4 v;
    T *t;
    s32 m[4];
    s32 cs;
    s32 b;
    s16 px;
    s16 r5;
    s32 a;
    s16 r6;
    s16 py;
    K *k;
    s32 sn;
    s16 r7;
    s16 r8;
    s32 idx;

    if (o->f0 == 0 || (k = o->k)->f150 == 0) return;
    G2x_SetBlendAlpha_(0x4000050, 8, 1, o->f20c, o->f210);
    a = o->f1f8 * 100;
    b = -o->f1fc * 100;
    r7 = -(s16)(a / 4096);
    r8 = -(s16)(b / 4096);
    r6 = r5 = 0;
    if (Map_IsInitialized() != 0 && DualScreen3D_IsEnabled() == 0) {
        Map_GetViewPosition(&px, &py);
        r7 = r7 + px;
        r8 = r8 + py;
    } else {
        r7 = r7 - 0x80;
        if (DualScreen3D_GetSwapParity() != 0) {
            r8 = r8 - 0x60;
        } else {
            r8 = r8 - 0x120;
        }
    }
    t = k->f154;
    if (t != 0) {
        u32 w = t->w;
        u32 h = t->h;
        r7 = r7 + (w >> 1);
        r8 = r8 + (h >> 1);
        r5 = w >> 1;
        r6 = h >> 1;
    }
    idx = ((u16)o->f0f8) >> 4;
    sn = gFxSinCosFirstQuadrantView[idx * 2];
    cs = gFxSinCosFirstQuadrantView[idx * 2 + 1];
    v.a = FX_Div(cs, o->f100);
    v.b = FX_Div(sn, o->f100);
    v.c = FX_Div(-sn, o->f104);
    v.d = FX_Div(cs, o->f104);
    {
        Gl *g = gEfxCurrentInstance;
        s32 e5;
        if (g != 0) {
            e5 = g->b5;
            if (e5 != 1 && g->b6 != 1) goto end;
            if (e5 == 1 && g->b6 == 1) {
                MTX_Scale22_(m, -0x1000, -0x1000);
                r7 = -0x80 - r7;
                r8 = -0x40 - r8;
            } else if (e5 == 1) {
                MTX_Scale22_(m, -0x1000, 0x1000);
                r7 = -0x80 - r7;
            } else if (g->b6 == 1) {
                MTX_Scale22_(m, 0x1000, -0x1000);
                r8 = -0x40 - r8;
            }
            MTX_Concat22(&v, m, &v);
        }
    }
end:
    Graphics_QueueBg3AffineUpdate(v, r5, r6, r7, r8);
}
