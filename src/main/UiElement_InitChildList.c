#include "types.h"

typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 pad7[9];
    u8 b10;
    u8 b11;
    u8 b12;
    u8 b13;
    u8 b14;
} D;

typedef struct {
    u8 pad0[4];
    s16 s4;
    s16 s6;
} E0;

typedef struct {
    E0 *e0;
} E;

typedef struct {
    u8 pad0[4];
    s16 s4;
    s16 s6;
    u16 h8;
    u16 ha;
} P;

typedef struct {
    u8 pad0[0x40];
    u32 f40;
    u8 pad44[0x24];
} Q;

typedef struct {
    u8 pad0[0x20];
    u16 h20;
    u16 h22;
    u8 pad24[0x58];
    Q *q7c;
    u8 pad80[0x10];
    u16 h90;
    u16 h92;
    u8 pad94[4];
    u16 h98;
    u16 h9a;
    u8 pad9c[0xe];
    u16 haa;
    u8 bac;
    u8 bad;
    u16 hae;
    u8 padb0[0x14];
    u32 fc4_lo : 2;
    u32 fc4_a : 5;
    u32 fc4_b : 1;
} X;

typedef struct {
    D *d;
    E *e;
    u8 pad8[0xc];
    X *x14;
} O;

typedef struct {
    u32 a;
    u32 b;
    P *p;
    u16 w0;
    u16 w1;
    u16 h8;
    u16 ha;
    u16 z;
    u32 z2;
} S;

extern P *func_020a3ad8(u32 a, u32 b);
extern X *UiList_Create(S *s);
extern void UiObj_SetRect(X *x, s32 a, s32 b, u32 c, u32 d);
extern void func_020b18dc(void *q, s32 a);
extern void UiElements_BuildFromLayout(void *q, u32 a, u32 b, u32 c);
extern void UiObj_AttachChild(void *a, X *x);

s32 UiElement_InitChildList(O *o, u32 a, u8 *arg)
{
    D *d = o->d;
    P *p = func_020a3ad8(a, d->b10);
    E *e = o->e;
    X *x;
    Q *q;
    S s;

    s.b = (u32)arg;
    s.h8 = p->h8;
    s.ha = p->ha;
    s.z2 = 0;
    s.a = (u32)arg;
    s.w0 = d->b12;
    s.w1 = d->b11;
    s.z = 0;
    s.p = p;
    x = o->x14 = UiList_Create(&s);
    UiObj_SetRect(x, (s16)(p->s4 - e->e0->s4), (s16)(p->s6 - e->e0->s6),
                  (u16)(p->h8 * d->b12), (u16)(p->ha * d->b11));
    x->h90 = x->h20;
    x->h92 = x->h22;
    x->h98 = d->b11;
    x->h9a = d->b12;
    x->fc4_b = ((d->b6 >> 5) & 1) != 0;
    x->bac = d->b13;
    x->bad = d->b14;
    x->haa = 0;
    x->fc4_lo = 0;
    x->hae = 0;
    q = x->q7c;
    q->f40 |= 2;
    ((u8 *)q)[0x34] = d->b11;
    ((u8 *)q)[0x35] = d->b12;
    func_020b18dc((u8 *)q + 0x24, (s8)arg[0x37]);
    UiElements_BuildFromLayout((u8 *)q + 0x24, a, d->b10, 0);
    if ((u8 *)q + 0x24 != 0) {
        q->f40 &= ~1;
    }
    UiObj_AttachChild(arg, x);
    return 0;
}
