#include "types.h"

typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 b11;
    u8 b12;
    u8 b13;
    u8 b14;
    u8 b15;
    u8 b16;
    u8 b17;
} D;

typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
} E;

typedef struct {
    u8 pad0[4];
    u16 h4;
    u16 h6;
} X;

typedef struct {
    u8 pad0[6];
    u8 b6;
} P;

typedef struct {
    D *d;
    E *e;
    u32 f8lo : 8;
    u32 f8hi : 24;
    u8 padc[8];
    P *p14;
    u8 pad18[2];
    u8 b1a;
    u8 b1b;
    u8 b1c;
    u8 b1d;
    u16 h1e;
    u8 pad20;
    u8 b21;
} O;

extern P *func_020a3b8c(u32 a, u32 b);
extern X *UiTexture_GetRect(P *p, u32 b);
extern void func_020b0ba4(O *o, u32 a, u32 b, u32 c);

void UiImage_InitFromDescriptor(O *o, u32 a)
{
    D *d = o->d;
    u32 t = 0;
    X *x;

    o->p14 = func_020a3b8c(a, d->b14);
    o->b1a = d->b15;
    o->f8lo = d->b16;
    {
        u8 v;
        if (d->b12 == 0) {
            v = d->b17;
        } else {
            v = d->b12 - 1;
        }
        o->b1c = v;
    }
    o->b1d = 0;
    o->b1b = 0;
    o->b21 = (d->b13 >> 4) & 3;
    o->h1e = 0x7fff;
    func_020b0ba4(o, d->b10, d->b11, (u8)(d->b13 >> 2));
    if (o->b21 & 3) {
        o->e->f1c |= 4;
    }
    if (o->p14 != 0) {
        x = UiTexture_GetRect(o->p14, o->b1a);
        if (x != 0) {
            u32 h4 = x != 0 ? x->h4 : 0;
            u32 h6;
            if (h4 <= 1) {
                d->b13 &= ~1;
            }
            h6 = x != 0 ? x->h6 : 0;
            if (h6 <= 1) {
                d->b13 &= ~2;
            }
        }
        t = o->p14->b6;
    }
    if (o->f8lo != 0x1f) {
        o->b1b = 0x1c;
    }
    if (t == 1 || t == 6) {
        o->b1b = 0x1c;
    }
}
