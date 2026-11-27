#include "types.h"
typedef struct N {
    struct N *next;
    u32 f4;
    u32 f8;
    u32 fc;
    u8 p10[0xca];
    u16 hda;
    u8 pdc[0x13];
    u8 fef;
} N;
typedef struct {
    u8 p0[0x8];
    u8 f8;
    u8 p9[7];
    u8 f10[0x1db];
    u8 f1eb[4];
    u8 f1ef;
    u8 p1f0[2];
    struct { u16 lo : 9; u16 f9 : 1; } h1f2;
    u8 p1f4[0x34];
    struct { u32 f0 : 1; } f228;
} G;
typedef struct {
    u8 f0;
    u8 p1[3];
    u32 f4;
    u8 p8[0x2c];
    s8 f34;
} D;
typedef struct {
    u8 p0[0xfc];
    u8 ffc;
    u8 pfd;
    u8 fe;
    u8 ff0 : 1;
} R;
typedef struct {
    u8 p0[0x10];
    R *f10;
    u8 p14[0x208];
    u16 h21c;
    u8 p21e;
    u8 f21f;
    u16 h220;
    u8 p222;
    u8 f223;
    u16 h224;
    u8 f226;
    u8 f227;
} O;
typedef struct {
    u32 pad[0x39];
    u32 fe4;
    u8 pe8[0x100];
    s32 f1e8;
} Z;
extern u32 gEfxElementSceneOffsetAndCaptureControl[];
extern D gEfxSceneActorAlphaTransitionPhaseStorage;
extern u32 gEfxSceneActorAlphaExclusionsAndValueStorage[];
extern G *gEfxCurrentInstance;
extern Z data_0212876c;
extern u32 data_02128854[];
extern s32 EfxElement_InitializeCommonState(void *o);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u16 Map_GetLayerColor(s32 a);
extern u8 Map_GetLayerColorIntensity(s32 a);
extern u8 Map_GetEnvironmentLayerAlpha(s32 a);
extern void EfxElement_ApplySceneColorAndTransforms(void *o);
extern u32 Util_ZeroToOne(u32 a);
extern u32 Unit_GetByBattleSlot(u32 a);
extern u8 *Battle_GetContext(void);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
BOOL EfxElement_InitializeSceneColorAndTransforms(O *o)
{
    R *r;
    u8 n;
    G *g;
    N *p;
    u32 t;
    u32 k;
    if (EfxElement_InitializeCommonState(o) == 0) {
        return 0;
    }
    r = o->f10;
    MI_CpuFill8(&o->h21c, 0, 12);
    if (r->fe != 0) {
        o->h21c = Map_GetLayerColor(0);
        o->f21f = Map_GetLayerColorIntensity(0);
        o->h220 = Map_GetLayerColor(2);
        o->f223 = Map_GetLayerColorIntensity(2);
        o->h224 = Map_GetLayerColor(1);
        o->f226 = Map_GetEnvironmentLayerAlpha(1);
        o->f227 = Map_GetLayerColorIntensity(1);
    }
    EfxElement_ApplySceneColorAndTransforms(o);
    if (r->ff0 != 0) goto ret;
    if (gEfxElementSceneOffsetAndCaptureControl[1] == 0) goto ret;
    if (gEfxSceneActorAlphaTransitionPhaseStorage.f0 != 0) goto ret;
    if (gEfxSceneActorAlphaTransitionPhaseStorage.f34 != 0x1f) goto ret;
    n = 0;
    MI_CpuFill8(&gEfxSceneActorAlphaTransitionPhaseStorage, n, 0x38);
    gEfxSceneActorAlphaTransitionPhaseStorage.f0 = 1;
    gEfxSceneActorAlphaTransitionPhaseStorage.f34 = 0x1f;
    g = gEfxCurrentInstance;
    if (g->f228.f0) {
        if (g->h1f2.f9 == 0) {
            t = Util_ZeroToOne(g->f8);
        } else {
            t = Util_ZeroToOne(data_0212876c.fe4);
        }
        gEfxSceneActorAlphaTransitionPhaseStorage.f4 = Unit_GetByBattleSlot(t);
        g = gEfxCurrentInstance;
        n = 0;
        if (g->h1f2.f9 == 0) {
            goto c1;
        b1:
            t = Unit_GetByBattleSlot(Util_ZeroToOne(g->f10[n]));
            k = n + 1;
            gEfxSceneActorAlphaExclusionsAndValueStorage[k] = t;
            n = k;
        c1:
            g = gEfxCurrentInstance;
            if (n < g->f1ef) goto b1;
        } else {
            goto c2;
        b2:
            t = Unit_GetByBattleSlot(Util_ZeroToOne(data_02128854[n]));
            k = n + 1;
            gEfxSceneActorAlphaExclusionsAndValueStorage[k] = t;
            n = k;
        c2:
            if (n < data_0212876c.f1e8) goto b2;
        }
    }
    p = *(N **)(Battle_GetContext() + 0xc358);
    goto c3;
b3:
    if (p->fef <= 1) {
        if ((p->hda & 0x40) == 0) {
            t = p->fc;
            k = n + 1;
            gEfxSceneActorAlphaExclusionsAndValueStorage[n++] = t;
        }
    }
    p = p->next;
c3:
    if (p != 0) goto b3;
ret:
    return 1;
}
