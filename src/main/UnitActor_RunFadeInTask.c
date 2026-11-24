#include "types.h"

typedef struct Q {
    u8 pad[0x12];
    u16 f12;
} Q;

typedef struct O {
    u8 pad[0x5a];
    u8 f5a;
    u8 pad2[0xc4 - 0x5b];
    Q *fc4;
} O;

typedef struct X {
    O *o;
    u32 cnt;
} X;

typedef struct S {
    u8 pad[8];
    X *f8;
    void (*fc)(s32);
} S;

extern void UnitActor_SetVisible(O *, s32);
extern void UnitActor_SetAnimationPaused(O *, s32);
extern void UnitActor_SetAlpha(O *, u8);
extern void *List_Remove(void *, void *);
extern void Mem_Free(void *);

void UnitActor_RunFadeInTask(S *self)
{
    X *x = self->f8;
    s32 v = x->o->f5a << 12;
    s32 step;
    u32 i;
    UnitActor_SetVisible(x->o, 1);
    if (x->cnt != 0 && v < 0x1f) {
        step = (0x1f000 - v) / x->cnt;
        if (step <= 0) step = 1;
        i = 0;
        goto lc;
    lb:
        {
            v += step;
            if (v > 0x1f000) v = 0x1f000;
            UnitActor_SetAlpha(x->o, v >> 12);
            self->fc(1);
            i++;
        }
    lc:
        if (i < x->cnt) goto lb;
    }
    UnitActor_SetAlpha(x->o, 0x1f);
    UnitActor_SetVisible(x->o, 1);
    UnitActor_SetAnimationPaused(x->o, 0);
    x->o->fc4->f12 = 0;
    x->o->fc4 = List_Remove(x->o->fc4, x->o->fc4);
    Mem_Free(x);
}
