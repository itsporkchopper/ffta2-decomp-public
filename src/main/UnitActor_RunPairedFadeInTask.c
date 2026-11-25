#include "types.h"
#pragma opt_common_subs off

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

typedef struct A {
    void *f0;
    P *f4;
    O *f8;
    u8 fc[6];
    u8 f12;
} A;

typedef struct S {
    u8 pad[8];
    A *f8;
    void (*fc)(s32);
} S;

typedef struct V {
    u16 x, y, z;
} V;



extern void Dir_GetDelta(u8, s8 *, s8 *);
extern void UnitActor_SetVisible(O *, s32);
extern s32 UnitActor_SwitchAnimation(void *, O *, s32, u8, s32, s32, s32);
extern void UnitActor_GetTilePosition(P *, u8 *, u8 *);
extern void *UnitActor_GetUnit(O *);
extern s16 func_0205f3d4(void *, u8, u8);
extern void UnitActor_SetAlpha(O *, u8);
extern void *List_Remove(void *, void *);
extern void Mem_Free(void *);

#pragma opt_strength_reduction off
void UnitActor_RunPairedFadeInTask(S *self)
{
    s32 dx;
    V v2;
    s8 d[2];
    s32 z1;
    s32 x1;
    u8 e[2];
    s32 z2;
    s32 x2;
    V v1;
    A *a;
    s32 i;
    s32 dz;

    a = self->f8;
    Dir_GetDelta(a->f12, &d[1], &d[0]);
    UnitActor_SetVisible(a->f8, 0);
    goto cond;
body:
    self->fc(1);
cond:
    if (UnitActor_SwitchAnimation(a->f0, a->f8, 3, a->f12, 0, 0, 0) == 0) goto body;
    a->f8->f32 += 0x30;
    self->fc(1);
    a->f8->f30 = a->f4->f30 + d[1] * 8;
    a->f8->f34 = a->f4->f34 + d[0] * 8;
    v1 = *(V *)&a->f4->f30;
    UnitActor_GetTilePosition(a->f4, &e[1], &e[0]);
    a->f8->f32 = func_0205f3d4(UnitActor_GetUnit(a->f8), e[1], e[0]);
    v2 = *(V *)&a->f8->f30;
    UnitActor_SetVisible(a->f8, 1);
    UnitActor_SetAlpha(a->f8, 0);
    i = 0;
    x2 = (s16)v2.x;
    z2 = (s16)v2.z;
    x1 = (s16)v1.x;
    z1 = (s16)v1.z;
    goto lc;
lb:
    {
        UnitActor_SetAlpha(a->f8, i * 31 / 6);
        dx = d[0];
        a->f8->f30 = x2 + (6 - i) * dx * 2;
        dz = d[1];
        a->f8->f34 = z2 + (6 - i) * dz * 2;
        a->f4->f30 = x1 - (i * dz * 8) / 6;
        a->f4->f34 = z1 - (i * dx * 8) / 6;
        self->fc(1);
        i++;
    }
lc:
    if (i < 6) goto lb;
    UnitActor_SetAlpha(a->f8, 0x1f);
    *(V *)&a->f8->f30 = v2;
    a->f4->f30 = (s16)v1.x - d[1] * 8;
    a->f4->f34 = (s16)v1.z - d[0] * 8;
    a->f8->fc4->f12 = 0;
    a->f8->fc4 = List_Remove(a->f8->fc4, a->f8->fc4);
    Mem_Free(a);
}
