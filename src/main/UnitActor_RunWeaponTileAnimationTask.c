#include "types.h"

typedef struct W {
    u8 pad[0x4c4];
    u16 pad2;
} W;

typedef struct P {
    u8 pad[0xc4];
    struct Q *fc4;
} P;

typedef struct Q {
    u8 pad[0x12];
    u16 f12;
} Q;

typedef struct A {
    void *f0;
    P *f4;
    u16 f8;
    u8 fa;
    u8 fb;
} A;

typedef struct S {
    u8 pad[8];
    A *f8;
    void (*fc)(s32);
} S;

typedef struct G {
    u8 pad[0x3dd0];
    s32 f3dd0;
} G;

extern void UnitActor_GetTilePosition(void *, u8 *, u8 *);
extern s32 func_02048f74(s32, s32, s32, s32);
extern s32 Dir_FromDelta(s8, s8);
extern s32 func_02062ab4(void *, void *, u16, s32, s32, s32, s32, void *);
extern G *Battle_GetContext(void);
extern void *List_Remove(void *, void *);
extern void UnitActor_QueueAnimation(void *, void *, s32, s32, s32, s32, s32);
extern void *List_Append(void *, void *);
extern void Mem_Free(void *);

void UnitActor_RunWeaponTileAnimationTask(S *self)
{
    A *a = self->f8;
    u8 buf[2];
    s32 r4, r6, r7;
    Q *q;
    UnitActor_GetTilePosition(a->f4, &buf[1], &buf[0]);
    r4 = func_02048f74(buf[1], buf[0], a->fa, a->fb);
    r7 = Dir_FromDelta(a->fa - buf[1], a->fb - buf[0]);
    r6 = func_02062ab4(a->f0, a->f4, a->f8, 0, 0x31f, r4, 0, self);
    goto cond;
body:
    self->fc(1);
cond:
    if (Battle_GetContext()->f3dd0 != 0) goto body;
    a->f4->fc4->f12 = 0;
    a->f4->fc4 = List_Remove(a->f4->fc4, a->f4->fc4);
    q = a->f4->fc4;
    a->f4->fc4 = 0;
    UnitActor_QueueAnimation(a->f0, a->f4, r6, r7, 0, 0, 0);
    if (q != 0) {
        a->f4->fc4 = List_Append(a->f4->fc4, q);
    }
    Mem_Free(a);
}
