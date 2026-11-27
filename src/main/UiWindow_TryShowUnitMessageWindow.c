#include "types.h"

typedef struct Opt {
    u16 h0;
    u8 b2;
    u8 b3;
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 f4 : 1;
    s32 f5 : 1;
} Opt;

typedef struct P {
    u8 pad[0x7c];
    s32 f7c;
    s32 f80;
    u8 f84;
    u8 f85;
    u16 f86;
    u8 f88;
    u8 pad89[0x0f];
    u32 pad98a : 3;
    u32 g3 : 1;
    u32 g4 : 1;
    u32 g5 : 1;
    u32 g6 : 1;
    u32 g7 : 1;
} P;

typedef struct T { u8 b[16]; } T;

extern T gUiWindowUnitFaceTextVariantZeroTransitionPreset[];
extern P *UiWindow_FindActiveSharedMessageWindow(void);
extern P *UiWindow_FindSharedMessageWindowWithoutPendingFaceLoad(s32 a);
extern void UiWindow_HideAndOptionallyClearSharedMessageWindow(P *p, s32 a);
extern s32 Unit_GetProperty(s32 o, s32 n);
extern s32 UiWindow_RefreshUnitFaceTexture(P *p);
extern void UiObj_ConfigureTransitionSlot(P *p, s32 a, void *t);
extern void UiObj_ShowTree(P *p);

static inline s32 g0(Opt *c) { if (c == 0) return 0; return c->f0; }
static inline s32 g1(Opt *c) { if (c == 0) return 0; return c->f1; }
static inline s32 g2(Opt *c) { if (c == 0) return 0; return c->f2; }
static inline s32 g3(Opt *c) { if (c == 0) return 0; return c->f3; }
static inline s32 g5(Opt *c) { if (c == 0) return 0; return c->f5; }

#pragma opt_lifetimes off
s32 UiWindow_TryShowUnitMessageWindow(s32 a, s32 b, Opt *c)
{
    s32 f2;
    s32 f5;
    P *p;
    s32 f3;
    s32 k;
    u32 h;
    s32 n = 0;
    volatile void *q = 0;

    if (b == 0) return 0;
    p = UiWindow_FindActiveSharedMessageWindow();
    if (c == 0 || (h = c->h0) == 0) h = (u16)Unit_GetProperty(b, 9);
    if (c) f2 = c->f2; else f2 = 0;
    if (c) f3 = c->f3; else f3 = 0;
    if (c) k = c->b2; else k = 0;
    k = (u8)k;
    if (c) f5 = c->f5; else f5 = 0;
    if (c) {
        if (c->f4) k = 1;
    }
    if (p) UiWindow_HideAndOptionallyClearSharedMessageWindow(p, 1);
    p = UiWindow_FindSharedMessageWindowWithoutPendingFaceLoad(a);
    if (p == 0) return 0;
    p->f7c = a;
    p->f80 = b;
    p->f86 = h;
    p->g3 = f2;
    p->g4 = f3;
    p->f88 = k;
    p->g5 = f5;
    if (UiWindow_RefreshUnitFaceTexture(p) == 0) return 0;
    {
        s32 z;
        if (c) z = c->f0; else z = 0;
        if (z == 0) n = (s32)&gUiWindowUnitFaceTextVariantZeroTransitionPreset[p->f85];
    }
    UiObj_ConfigureTransitionSlot(p, 0, (void *)n);
    {
        s32 z;
        if (c) z = c->f1; else z = 0;
        if (z == 0) q = (u8 *)&gUiWindowUnitFaceTextVariantZeroTransitionPreset[p->f85] + 8;
    }
    UiObj_ConfigureTransitionSlot(p, 1, q);
    UiObj_ShowTree(p);
    p->g7 = 0;
    return 1;
}
