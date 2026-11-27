#include "types.h"

typedef struct {
    u8 pad[8];
    u16 h8[2];
    u16 hc;
    u16 he;
    u16 h10[1];
    u16 h12[3];
    u16 h18;
    u16 h1a[3];
    u16 h20[3];
    u16 h26;
    u16 h28[3];
    u16 h2e;
    u16 h30;
} T;

typedef struct {
    u32 f0, f4;
    u32 f8_0 : 22;
    u32 f8_22 : 1;
    u32 f8_r : 9;
    u8 pad_c[0x14 - 0xc];
    u32 f14;
    u8 pad_18[2];
    u8 b1a;
} P;

typedef struct {
    u8 pad[0x24];
    u8 f24[0x5c];
    s32 f80;
    u8 pad84;
    u8 b85;
    u8 pad86[0x90 - 0x86];
    u16 h90;
    u16 pad92;
    u16 h94;
    u16 h96;
    s32 a0 : 1;
    s32 a1 : 1;
    s32 a2 : 1;
    s32 a3 : 1;
    s32 a4 : 1;
    s32 a5 : 1;
    s32 a6 : 1;
    s32 rest : 25;
} O;

extern T gUiWindowUnitFaceTextVariantElementIds[];

extern u32 Unit_GetProperty(s32 h, s32 i);
extern P *UiElement_FindById(void *p, s32 v);
extern void UiImage_SetPaletteIndex(P *p, s32 v);
extern void UiImage_SetTextureRectIndex(P *p, s32 v);
extern void UiText_SetPaletteIndex(P *p, u8 v);
extern void UiNumber_UpdateDigitImages(P *p, s32 a, s32 b, s32 c, s32 d);
extern u32 BattleSlot_GetProperty(u32 h, s32 v);
extern u16 *UiTexture_GetRect(u32 a, u8 b);

static inline BOOL fl(s32 h, u32 m)
{
    return (Unit_GetProperty(h, 8) & m) != 0;
}

#pragma opt_lifetimes off
static inline void set458(P *p, O *o)
{
    UiText_SetPaletteIndex(p, o->a0 != 0 ? 0xd : 0);
}

#pragma opt_lifetimes off
void UiWindow_UpdateUnitFaceTextStats(O *o)
{
    P *p;
    u32 r5;
    s32 i;
    s32 n;
    T *t;
    s32 v;
    u16 *w;

    if (o->f80 == 0) {
        return;
    }
    o->a0 = 0;
    if (fl(o->f80, 1)) {
        o->a0 = 1;
    }
    o->a1 = 0;
    if (fl(o->f80, 4)) {
        o->a1 = 1;
    }
    o->a2 = 0;
    if (o->a0 != 0) {
        if (fl(o->f80, 2)) {
            o->a2 = 1;
        }
    }
    t = &gUiWindowUnitFaceTextVariantElementIds[o->b85];
    if (o->a0 != 0) {
        v = 3;
    } else {
        v = 0;
    }
    i = 0;
    goto c1;
b1:
    UiImage_SetPaletteIndex(UiElement_FindById(o->f24, t->h8[i]), v);
    i++;
c1:
    if (i < 2) goto b1;
    set458(UiElement_FindById(o->f24, t->h30), o);
    if (o->a0 != 0) {
        v = 1;
    } else {
        v = 0;
    }
    i = 0;
    goto c2;
b2:
    UiImage_SetPaletteIndex(UiElement_FindById(o->f24, ((u16 *)t)[7 + i]), v);
    i++;
c2:
    if (i < 2) goto b2;
    p = UiElement_FindById(o->f24, t->he);
    UiNumber_UpdateDigitImages(p, 0, 2, 0, Unit_GetProperty(o->f80, 0xe));
    n = Unit_GetProperty(o->f80, 0x1d);
    i = 0;
    goto c3;
b3:
    r5 = (u32)UiElement_FindById(o->f24, t->h12[i]);
    UiImage_SetPaletteIndex((P *)r5, v);
    if (n > 0x3e7) {
        UiImage_SetTextureRectIndex((P *)r5, 10);
        ((P *)r5)->f8_22 = 1;
    }
    i++;
c3:
    if (i < 3) goto b3;
    if (n <= 0x3e7) {
        p = UiElement_FindById(o->f24, t->h12[0]);
        UiNumber_UpdateDigitImages(p, 0, 3, 0, n);
    }
    UiImage_SetPaletteIndex(UiElement_FindById(o->f24, t->h18), v);
    n = Unit_GetProperty(o->f80, 0x1e);
    i = 0;
    goto c4;
b4:
    r5 = (u32)UiElement_FindById(o->f24, t->h1a[i]);
    UiImage_SetPaletteIndex((P *)r5, v);
    if (n > 0x3e7) {
        UiImage_SetTextureRectIndex((P *)r5, 0x16);
        ((P *)r5)->f8_22 = 1;
    }
    i++;
c4:
    if (i < 3) goto b4;
    if (n <= 0x3e7) {
        p = UiElement_FindById(o->f24, t->h1a[0]);
        UiNumber_UpdateDigitImages(p, 0xc, 3, 0, n);
    }
    i = 0;
    goto c5;
b5:
    UiImage_SetPaletteIndex(UiElement_FindById(o->f24, t->h20[i]), v);
    i++;
c5:
    if (i < 3) goto b5;
    p = UiElement_FindById(o->f24, t->h20[0]);
    UiNumber_UpdateDigitImages(p, 0, 3, 0, Unit_GetProperty(o->f80, 0x1f));
    UiImage_SetPaletteIndex(UiElement_FindById(o->f24, t->h26), v);
    i = 0;
    goto c6;
b6:
    UiImage_SetPaletteIndex(UiElement_FindById(o->f24, t->h28[i]), v);
    i++;
c6:
    if (i < 3) goto b6;
    p = UiElement_FindById(o->f24, t->h28[0]);
    UiNumber_UpdateDigitImages(p, 0xc, 3, 0, Unit_GetProperty(o->f80, 0x20));
    if (o->b85 == 1) {
        u32 k;
        if (o->a3 != 0) {
            k = 1;
        } else {
            k = 0;
        }
        p = UiElement_FindById(o->f24, 0x20);
        p->f8_22 = k;
        p = UiElement_FindById(o->f24, 0x21);
        p->f8_22 = k;
    }
    p = UiElement_FindById(o->f24, t->h2e);
    r5 = 1;
    if (o->a1 != 0) {
        UiImage_SetTextureRectIndex(p, 0x1d);
    } else if (o->a2 != 0) {
        UiImage_SetTextureRectIndex(p, 0x1c);
    } else {
        r5 = 0;
    }
    p->f8_22 = r5;
    n = Unit_GetProperty(o->f80, 1);
    if (n == 0) {
        r5 = 0;
    } else {
        r5 = BattleSlot_GetProperty(n, 0x35);
    }
    p = UiElement_FindById(o->f24, t->hc);
    w = UiTexture_GetRect(p->f14, p->b1a);
    {
        u32 a = o->h96;
        u16 k;
        u32 b;
        i = (a * r5) / 100;
        if (i == 0) {
            if (r5 != 0) {
                i = 1;
            }
        }
        b = a - i;
        k = i;
        *(u16 *)((u8 *)p + 0xe) = o->h90 + b;
        *(u16 *)((u8 *)p + 0x12) = k;
        w[1] = o->h94 + b;
        w[3] = k;
    }
}
