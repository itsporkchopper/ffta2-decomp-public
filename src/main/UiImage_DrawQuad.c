#include "types.h"

typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 pad7[9];
    u8 b10;
    u8 b11;
} A;

typedef struct {
    u8 pad0[0x13];
    u8 b13;
} D;

typedef struct {
    u16 h0, h2, h4, h6;
} X;

typedef struct {
    D *d;
    u8 pad4[4];
    u32 lo : 28;
    u32 f28 : 1;
    u32 f29 : 1;
    u32 hi : 2;
    u16 h0c;
    u16 h0e;
    u16 h10;
    u16 h12;
    A *a;
    u8 pad18[2];
    u8 b1a;
    u8 b1b;
    u8 pad1c[2];
    u16 h1e;
} O;

typedef struct {
    u8 pad0[0x32];
    s16 s32;
    s32 f34;
    u8 pad38[6];
    u8 b3e;
    u8 b3f;
} B;

typedef struct {
    s32 f0;
    s32 f4;
    u16 h8;
    u16 ha;
    s32 fc;
    s32 f10;
    u16 h14;
    u16 h16;
    s32 f18;
    s32 f1c;
    u16 h20;
    u16 h22;
    s32 f24;
    s32 f28;
    u16 h2c;
    u16 h2e;
} W;

extern X *UiTexture_GetRect(A *a, u32 b);
extern u32 UiImage_GetTextureAddress(O *o);
extern u32 UiImage_GetPaletteAddress(O *o);
extern u16 UiColor_Get(s32 a);
extern u16 UiColor_ModulateRgb15(u16 a, u8 b, u16 c);

static inline void Tr(s32 x, s32 y, s32 z)
{
    *(vu32 *)0x04000470 = x;
    *(vu32 *)0x04000470 = y;
    *(vu32 *)0x04000470 = z;
}

void UiImage_DrawQuad(O *o, B *b, W *w)
{
    u8 b3f = b->b3f;
    D *d = o->d;
    A *a = o->a;
    u16 c1, c2, c3;
    u16 col;
    u16 h9;

    w->h16 = o->h12;
    w->h20 = o->h10;
    w->h22 = o->h12;
    w->h2c = o->h10;
    if (a != 0) {
        X *x = UiTexture_GetRect(a, o->b1a);
        u32 hh = x != 0 ? x->h0 : 0;
        u32 yy = x != 0 ? x->h2 : 0;
        u32 ww = x != 0 ? x->h4 : 0;
        u32 ll;
        if (o->f29) {
            ww = o->h10;
        }
        ll = x != 0 ? x->h6 : 0;
        w->f0 = hh << 12;
        w->f4 = yy << 12;
        w->fc = w->f0;
        w->f10 = (yy + ll) << 12;
        w->f18 = (hh + ww) << 12;
        w->f1c = w->f10;
        w->f24 = w->f18;
        w->f28 = w->f4;
        if (d->b13 & 1) {
            s32 t0 = w->f24;
            s32 t1 = w->f0;
            w->f0 = t0 - 0x800;
            w->f24 = t1 - 0x800;
            t0 = w->f18;
            t1 = w->fc;
            w->fc = t0 - 0x800;
            w->f18 = t1 - 0x800;
        }
        if (d->b13 & 2) {
            s32 t0 = w->f10;
            s32 t1 = w->f4;
            w->f4 = t0 - 0x800;
            w->f10 = t1 - 0x800;
            t0 = w->f28;
            t1 = w->f1c;
            w->f1c = t0 - 0x800;
            w->f28 = t1 - 0x800;
        }
        {
            u32 tex = UiImage_GetTextureAddress(o);
            u32 fl;
            switch (o->f28) {
            default:
                fl = 0;
                break;
            case 0:
                fl = 1;
            }
            *(vu32 *)0x040004a8 = (tex >> 3) | (a->b6 << 26) | (a->b10 << 20) | (a->b11 << 23) | (fl << 29);
        }
        {
            u32 t = a->b6;
            *(vu32 *)0x040004ac = UiImage_GetPaletteAddress(o) >> (4 - (t == 2));
        }
    } else {
        w->f0 = 0;
        w->f4 = 0;
        w->fc = 0;
        w->f10 = 0;
        w->f18 = 0;
        w->f1c = 0;
        w->f24 = 0;
        w->f28 = 0;
        *(vu32 *)0x040004a8 = 0x20000000;
    }
    *(vu32 *)0x040004a4 = (b->b3e << 16) | ((o->b1b << 24) | 0xc0);
    *(vu32 *)0x04000440 = 1;
    *(vu32 *)0x04000444 = 0;
    Tr((s16)o->h0c, b->s32 + (s16)o->h0e, -b->f34);
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x0400046c = 0x1000;
    h9 = o->h1e;
    c1 = UiColor_ModulateRgb15(UiColor_Get(((u8 *)o)[0x18]), b3f, h9);
    switch (((u8 *)o)[0x20]) {
    case 0:
    default:
        col = c1;
        c2 = c1;
        c3 = c1;
        break;
    case 1:
        c3 = c1;
        c2 = col = UiColor_ModulateRgb15(UiColor_Get(((u8 *)o)[0x19]), b3f, h9);
        break;
    case 2:
        c2 = c1;
        c3 = c1;
        c1 = col = UiColor_ModulateRgb15(UiColor_Get(((u8 *)o)[0x19]), b3f, h9);
        break;
    }
    *(vu32 *)0x04000500 = 1;
    *(vu32 *)0x04000480 = c3;
    *(vu32 *)0x04000488 = (u16)(s16)(w->f0 >> 8) | ((u16)(s16)(w->f4 >> 8) << 16);
    *(vu32 *)0x0400048c = w->h8 | (w->ha << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000480 = c2;
    *(vu32 *)0x04000488 = (u16)(s16)(w->fc >> 8) | ((u16)(s16)(w->f10 >> 8) << 16);
    *(vu32 *)0x0400048c = w->h14 | (w->h16 << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000480 = col;
    *(vu32 *)0x04000488 = (u16)(s16)(w->f18 >> 8) | ((u16)(s16)(w->f1c >> 8) << 16);
    *(vu32 *)0x0400048c = w->h20 | (w->h22 << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000480 = c1;
    *(vu32 *)0x04000488 = (u16)(s16)(w->f24 >> 8) | ((u16)(s16)(w->f28 >> 8) << 16);
    *(vu32 *)0x0400048c = w->h2c | (w->h2e << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000504 = 0;
    *(vu32 *)0x04000448 = 1;
}
