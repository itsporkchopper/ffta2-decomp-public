#include "types.h"

typedef struct O {
    u8 pad[0xda];
    u16 fda;
    u8 pad3[0xf4 - 0xdc];
    u8 ff4;
} O;

typedef struct X {
    void *f0;
    O *f4;
    u8 pad[4];
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
} X;

typedef struct S {
    u8 pad[8];
    X *f8;
    void (*fc)(s32);
} S;

typedef struct Tk {
    u8 pad[8];
    X *f8;
} Tk;

extern void UnitActor_SetPivot(O *, s32, s32);
extern Tk *Task_Create(s32, void *, s32, s32);
extern void UnitActor_RunAnimationSwitchFadeTask(void);
extern void UnitActor_ApplyPaletteWhiteTint(O *, s32);
extern u8 UnitActor_GetDirection(O *);
extern void func_02063fd0(O *, s32);
extern s32 UnitActor_SwitchAnimation(void *, O *, s32, u8, s32, s32, s32);
extern void UnitActor_ApplyAnimationControlFlags(void *, O *, s32);
extern void UnitActor_PreparePaletteBuffer(void *, O *);
extern s32 UnitActor_PreparePaletteSource(void *, O *, s32);

#pragma opt_lifetimes off
void UnitActor_RunTintedAnimationSwitchTask(S *self)
{
    X *x;
    s32 flag;
    s32 i;
    u8 id;
    x = self->f8;
    flag = 0;
    if (x->f4->fda & 4) {
        UnitActor_SetPivot(x->f4, 0, -16);
        flag = 1;
        x->f4->ff4 |= 0x20;
    }
    if (flag != 0) {
        Tk *t = Task_Create(5, UnitActor_RunAnimationSwitchFadeTask, 0x1000, 0xa9);
        t->f8 = self->f8;
    }
    i = 0;
    do {
        UnitActor_ApplyPaletteWhiteTint(x->f4, i);
        self->fc(1);
        i++;
    } while (i <= 0x1f);
    if (flag != 0) {
        goto c1;
    b1:
        self->fc(1);
    c1:
        if (x->f18 == 0) goto b1;
    }
    x->f4->ff4 &= ~0x40;
    x->f4->fda &= ~0x100;
    if (x->f14 != 0) {
        x->f4->fda |= 0x100;
    }
    id = UnitActor_GetDirection(x->f4);
    func_02063fd0(x->f4, 0);
    x->f4->fda &= ~0x400;
w1:
    if (UnitActor_SwitchAnimation(x->f0, x->f4, 1, id, 0, 1, 0) == 0) {
        self->fc(1);
        goto w1;
    }
    UnitActor_ApplyAnimationControlFlags(x->f0, x->f4, 2);
w2:
    UnitActor_PreparePaletteBuffer(x->f0, x->f4);
    if ((x->f4->ff4 & 0x40) == 0) {
        self->fc(1);
        goto w2;
    }
    goto c3;
b3:
    self->fc(1);
c3:
    if (UnitActor_PreparePaletteSource(x->f0, x->f4, 1) == 0) goto b3;
    x->f18 = 0;
    x->fc = 1;
    i = 0x1f;
    do {
        UnitActor_ApplyPaletteWhiteTint(x->f4, i);
        self->fc(1);
    } while (--i >= 0);
    if (flag != 0) {
        goto c4;
    b4:
        self->fc(1);
    c4:
        if (x->f1c == 0) goto b4;
    }
    x->f4->ff4 &= ~0x40;
    x->f4->ff4 &= ~0x20;
    x->f4->ff4 &= ~8;
    UnitActor_SetPivot(x->f4, 0, 0);
    x->f10 = 1;
}
