#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad0[0x3dec]; u8 f3dec[0x10]; u8 pad[0xc000 + 0x90c - 0x3dfc]; T *f90c; } S;
typedef struct { u8 pad[0x1c]; u32 f1c; u8 pad2[0xc]; u16 f2c; u8 pad3[0xa]; u8 *f38; } A;
typedef struct { u8 pad[0x14]; u16 f14; } R;
typedef struct { u8 a[0xc]; u8 b[0xa0]; } W;
extern void func_02040350(void *, s32);
extern R *func_020cb14c(u32);
extern s32 Battle_GetContext(void);
extern void MI_CpuCopy8(void *, void *, s32);
extern void func_0205ea30(void *);
extern void MI_CpuFill8(void *, s32, s32);
extern void func_0207c7a0(S *, A *, void *);
extern s32 func_0207c5c4(A *);
extern void func_02080f38(S *, A *);
extern s32 func_0207c448(A *);
extern void BattleVisual_RunActionAnimationEffects(S *, A *, void *);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
extern void func_0207c410(void *);
extern void func_02080e44(S *, A *);
extern void func_0206dbec(void);
extern s32 func_0206ef30(void);
extern void func_0206ed84(void);
extern void func_0206e60c(void);
extern void func_020832e8(void);
extern s32 func_02083314(void);
extern void func_02042788(void);
extern void func_0206ed34(void *);
void BattleVisual_RunActionPresentation(S *s, A *a)
{
    W w;
    R *r;
    s32 v;
    func_02040350(s->f3dec, 0);
    r = func_020cb14c((u16)a->f1c);
    if (r->f14 != 0) {
        u8 *p = (u8 *)Battle_GetContext();
        *(s8 *)(p + 0xc93c) = *(s8 *)(p + 0xc93c) + 1;
    }
    if (a->f38 != 0) {
        MI_CpuCopy8(a->f38 + 0x44, &w.a, 10);
        if (a->f2c & 0x40) {
            func_0205ea30(a->f38);
        }
    }
    MI_CpuFill8(&w.b, 0, 0xa0);
    func_0207c7a0(s, a, &w.b);
    if (func_0207c5c4(a) != 0) {
        func_02080f38(s, a);
    } else if (func_0207c448(a) != 0) {
        BattleVisual_RunActionAnimationEffects(s, a, &w.b);
    }
    do {
        do {
            s->f90c->f0c(1);
        } while (*(s32 *)(Battle_GetContext() + 0x3dd0) != 0);
        if (Battle_GetContext() == 0) {
            v = 1;
        } else {
            v = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x9db8);
        }
    } while (v == 0);
    func_0207c410(&w.b[0xc]);
    func_02080e44(s, a);
    func_0206dbec();
    do {
        do {
            s->f90c->f0c(1);
        } while (*(s32 *)(Battle_GetContext() + 0x3dd0) != 0);
        if (Battle_GetContext() == 0) {
            v = 1;
        } else {
            v = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x9db8);
        }
    } while (v == 0);
    for (;;) {
        if (func_0206ef30() != 0) break;
        s->f90c->f0c(1);
    }
    func_0206ed84();
    if (a->f38 != 0 && (a->f2c & 0x40)) {
        MI_CpuCopy8(&w.a, a->f38 + 0x44, 10);
    }
    if (r->f14 != 0) {
        u8 *p = (u8 *)Battle_GetContext();
        *(s8 *)(p + 0xc93c) = *(s8 *)(p + 0xc93c) - 1;
    }
    func_02040350(s->f3dec, 1);
    goto c1;
b1:
    s->f90c->f0c(1);
c1:
    if (*(s32 *)(Battle_GetContext() + 0x3dd0) != 0) goto b1;
    func_0206e60c();
    func_020832e8();
    goto c2;
b2:
    s->f90c->f0c(1);
c2:
    if (func_02083314() == 0) goto b2;
    func_02042788();
    func_0206ed34(s->f90c);
}
