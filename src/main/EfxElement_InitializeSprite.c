#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[6];
    u8 b8;
    u8 b9;
    u8 pad_a[6];
} Slot;

typedef struct {
    u8 pad0[0x10];
    u16 cnt;
    u8 pad12[6];
    Slot *slots;
} Lst;

typedef struct {
    u8 pad0[0x20];
    u32 w20;
} Sub;

typedef struct {
    u8 pad0[0x12c];
    u16 f0 : 2;
    u16 g : 1;
    u16 f : 1;
    u16 u4 : 2;
    u16 a : 2;
    u16 b : 2;
    u16 c : 1;
    u16 u11 : 1;
    u16 d : 1;
    u16 u13 : 1;
    u16 e : 1;
    u16 u15 : 1;
    u16 h12e;
    u8 pad130;
    u8 b131;
    u16 h132;
    Sub *w134;
    Lst *w138;
} P;

typedef struct {
    u8 pad0[0x10];
    P *p;
    u8 pad14[0x250 - 0x14];
    u32 w250;
    u16 h254;
    u8 b256;
    u8 b257;
    u8 b258;
    u8 b259;
    u8 b25a;
    u8 b25b;
    u8 b25c;
    u8 b25d;
} O;

typedef struct {
    u8 pad0[0x18];
    u32 w18;
} S0;

typedef struct {
    u8 pad0[0x18];
    u32 w18;
    u8 pad1c[0x108 - 0x1c];
    u8 x0 : 1;
    u8 x1 : 1;
} S;

extern s32 EfxElement_InitializeCommonState(O *, S *);
extern void EfxElement_UpdateSpriteCurvesAndTransform(O *);
extern s32 Rand_NextBelowForEffects(s32);
extern s32 FX_ModS32(u32, u32);
extern s32 Efx_GetNewSpriteTextureXFlipEnabled(void);

u32 EfxElement_InitializeSprite(O *o, S *s)
{
    P *p;
    Lst *l;
    u32 sum = 0;
    Slot *e;
    s32 i;
    s32 n;

    if (EfxElement_InitializeCommonState(o, s) == 0) {
        return sum;
    }
    o->w250 = 0;
    EfxElement_UpdateSpriteCurvesAndTransform(o);
    o->b256 = 0;
    o->b257 = 0;
    p = o->p;
    if (p->a == 1) {
        o->b256 = Rand_NextBelowForEffects(2);
    }
    if (p->b == 1) {
        o->b257 = Rand_NextBelowForEffects(2);
    }
    if (p->a == 2) {
        s->x0 = s->x0 ^ 1;
        o->b256 = s->x0;
    }
    if (p->b == 2) {
        s->x1 = s->x1 ^ 1;
        o->b257 = s->x1;
    }
    if (p->c) {
        if (p->b131 == 0) {
            o->b258 = Rand_NextBelowForEffects(p->w134->w20);
        } else {
            l = p->w138;
            i = 0;
            goto c1;
b1:
            e = &l->slots[i];
            i++;
            if (e->b8 == 0) {
                sum += e->b9;
            }
c1:
            if (i < l->cnt) goto b1;
            o->b25a = Rand_NextBelowForEffects(sum);
        }
    } else if (p->d) {
        if (p->b131 == 0) {
            o->b258 = FX_ModS32(s->w18, p->w134->w20);
        } else {
            l = p->w138;
            n = FX_ModS32(s->w18, l->cnt);
            i = 0;
            goto c2;
b2:
            e = &l->slots[i];
            if (e->b8 == 0) {
                if (--n < 0) goto out;
                sum += e->b9;
            }
            i++;
c2:
            if (i < l->cnt) goto b2;
out:
            o->b25a = sum;
        }
    } else {
        o->b258 = 0xff;
        o->b25a = 0;
    }
    if (p->e != 0) {
        o->h254 = Rand_NextBelowForEffects(p->h132);
    } else {
        o->h254 = 0;
    }
    o->b259 = 0;
    o->b25b = 0;
    if (p->f == 0 && p->g != 0) {
        o->b25c = 2;
    } else {
        o->b25c = p->f;
    }
    o->b25d = Efx_GetNewSpriteTextureXFlipEnabled() != 0;
    return 1;
}
