#include "types.h"

typedef struct Q {
    u8 pad[0x12];
    u16 f12;
} Q;

typedef struct O {
    u8 pad[0x30];
    s16 f30;
    s16 f32;
    s16 f34;
    u8 pad2[0xc4 - 0x36];
    Q *fc4;
} O;

typedef struct P {
    u8 pad[0x30];
    s16 f30;
    s16 f32;
    s16 f34;
} P;

typedef struct V {
    u16 x; s16 y; u16 z;
} V;

typedef struct A {
    void *f0;
    P *f4;
    O *f8;
    V v;
    u8 f12;
    u8 f13;
} A;

typedef struct S {
    u8 pad[8];
    A *f8;
    void (*fc)(s32);
} S;

extern s32 func_0205f014(void *, O *, s32, u8, s32, s32, s32);
extern void func_0205e974(O *, u8);
extern void *func_020415ec(void *, void *);
extern void func_0201f188(void *);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void func_0205b37c(S *self)
{
    s32 z1;
    s32 dz;
    s32 dx;
    s32 x1;
    A *a;
    s32 i;
    s32 gx;
    s32 gz;
    V v1;

    a = self->f8;
    gx = (s16)(((s16)(a->f4->f30 / 32) * 32) + 0x10);
    gz = (s16)(((s16)(a->f4->f34 / 32) * 32) + 0x10);
    goto c1;
b1:
    self->fc(1);
c1:
    if (func_0205f014(a->f0, a->f8, 2, a->f12, 0, 0, 0) == 0) goto b1;
    v1 = *(V *)&a->f4->f30;
    x1 = (s16)v1.x;
    z1 = (s16)v1.z;
    dx = gx - x1;
    dz = gz - z1;
    i = 0;
    goto c2;
b2:
    func_0205e974(a->f8, (6 - i) * 31 / 6);
    a->f8->f32 += 5;
    a->f4->f30 = x1 + (i * dx) / 6;
    a->f4->f34 = z1 + (i * dz) / 6;
    self->fc(1);
    i++;
c2:
    if (i < 6) goto b2;
    a->f4->f30 = gx;
    a->f4->f34 = gz;
    func_0205e974(a->f8, 0);
    *(V *)&a->f8->f30 = a->v;
    goto c3;
b3:
    self->fc(1);
c3:
    if (func_0205f014(a->f0, a->f8, 2, a->f13, 0, 0, 0) == 0) goto b3;
    i = 0;
    goto c4;
b4:
    func_0205e974(a->f8, i * 31 / 6);
    a->f8->f32 = (s16)a->v.y + ((6 - i) * 32) / 6;
    self->fc(1);
    i++;
c4:
    if (i < 6) goto b4;
    a->f8->f32 = (s16)a->v.y;
    func_0205e974(a->f8, 0x1f);
    goto c5;
b5:
    self->fc(1);
c5:
    if (func_0205f014(a->f0, a->f8, 3, a->f13, 0, 0, 0) == 0) goto b5;
    a->f8->fc4->f12 = 0;
    a->f8->fc4 = func_020415ec(a->f8->fc4, a->f8->fc4);
    func_0201f188(a);
}
