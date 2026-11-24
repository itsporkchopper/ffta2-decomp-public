#include "types.h"
typedef struct { u8 pad[0x61]; s8 b61; } Q;
typedef struct { u8 pad[0x10]; Q *q; } R;
typedef struct { u8 pad[8]; u32 w8; } W;
typedef struct T {
    u8 pad[0x10];
    u8 b10;
    u8 b11;
    u16 h12;
    union {
        s32 f14;
        struct { u16 h14; u16 h16; } hh;
        u8 b14;
    } u;
    s32 f18;
    u16 h1c;
} T;
#define h14 u.hh.h14
#define h16_ u.hh.h16
#define b14 u.b14
#define f14 u.f14
typedef struct {
    u8 pad[0x74];
    R *p74;
    u8 pad2[0x4e];
    u16 hc2_;
} Odummy;
typedef struct {
    u8 pad0[0x74];
    R *p74;
    u8 pad1[0xc4 - 0x78];
    T *list;
    u8 pad2[0xda - 0xc8];
    u16 hda;
    u8 pad3[0xe4 - 0xdc];
    u32 we4;
    u8 pad4[0xec - 0xe8];
    u16 hec;
} O;
extern u32 UnitActor_GetUnit(O *);
extern u32 Unit_GetProperty(u32, u32);
extern u32 func_020624c8(O *);
extern void func_02064420(u32, O *, u32);
extern u32 func_0205f014(u32, O *, u32, u32, u32, u32, u32);
extern u32 UnitActor_PollPaletteReady(u32, O *);
extern void func_0205ba54(O *);
extern u32 UnitActor_IsAnimationLooping(O *);
extern void UnitActorManager_SetAnimationLooping(u32, O *, u32);
extern u32 UnitActor_IsAnimationPaused(O *);
extern u32 UnitActor_IsAnimationFinished(O *);
extern u8 *Battle_GetContext(void);
extern u32 func_0205d21c(u32, O *, u32);
extern void func_02059018(u32, O *, u32, u32);
extern void UnitActorManager_SetAnimationPaused(u32, O *, u32);
extern void func_02063e1c(O *, u32);
extern W *Task_Create(u32, u32, u32, u32);
extern u16 UnitActor_GetAnimationId(O *);
extern u8 UnitActor_GetDirection(O *);
extern void Sound_PlayBattleEffect(u32);
extern void Task_Pause(u32);
extern void Task_Resume(u32);
extern void UnitActor_SetPaletteUpdatesEnabled(O *, u32);
extern void UnitActor_ResetPaletteBuffer(O *);
extern void Palette_AddTint(u32, u32, u32, u32, u32);
extern void UnitActor_BindPaletteOverride(O *);
extern T *List_Remove(T *, T *);
void UnitActor_ProcessCommandQueue(u32 a, O *o)
{
    T *t;
    u32 x;
    Unit_GetProperty(UnitActor_GetUnit(o), 8);
    t = o->list;
    goto cond;
body:
    switch (t->b10) {
    case 16:
        x = func_020624c8(o);
        if (x != t->h14) {
            t->b10 = 0;
        } else {
            func_02064420(a, o, t->h12);
            t->b10 = 0xc;
        }
    case 0:
        if (t->b10 != 0xc) {
            u32 hh = t->h12;
            u32 f40, f80;
            f40 = (hh & 0x40) ? 1 : 0;
            f80 = (hh & 0x80) ? 1 : 0;
            if (func_0205f014(a, o, t->h14, t->b11, 0, f80, f40) == 0) return;
            func_02064420(a, o, t->h12);
        }
    case 12:
        t->b10 = 0xc;
        if ((t->h12 & 0x100) != 0 || t->b10 == 0xe) {
            if (UnitActor_PollPaletteReady(a, o) == 0) return;
        }
        break;
    case 14:
        func_0205ba54(o);
        break;
    case 1:
        if (UnitActor_IsAnimationLooping(o) != 0) UnitActorManager_SetAnimationLooping(a, o, 0);
        if (UnitActor_IsAnimationPaused(o) != 0) break;
        if (UnitActor_IsAnimationFinished(o) != 0) break;
        return;
    case 2:
        if (*(u32 *)(Battle_GetContext() + 0x3dd0) != 0) return;
        if (func_0205d21c(a, o, t->h14) != 0) break;
        {
            u32 hh = t->h12;
            u32 f40, f80;
            f40 = (hh & 0x40) ? 1 : 0;
            f80 = (hh & 0x80) ? 1 : 0;
            if (func_0205f014(a, o, t->h14, t->b11, 0, f80, f40) == 0) return;
        }
        func_02064420(a, o, t->h12);
        return;
    case 13:
        if (*(u32 *)(Battle_GetContext() + 0x3dd0) == 0) break;
        return;
    case 3:
        func_02059018(a, o, t->h14, 0);
        break;
    case 4:
        if (o->p74 == 0) return;
        if (UnitActor_IsAnimationFinished(o) == 0) {
            u32 r = UnitActor_IsAnimationPaused(o);
            u32 h = t->h12;
            if (r == 0) {
                if ((h & 2) != 0) {
                    if (o->p74->q->b61 != 0) return;
                    UnitActorManager_SetAnimationPaused(a, o, 1);
                }
            } else {
                if ((h & 2) == 0) {
                    UnitActorManager_SetAnimationPaused(a, o, 0);
                    return;
                }
            }
        }
        func_02063e1c(o, 0);
        UnitActorManager_SetAnimationPaused(a, o, 1);
        break;
    case 5: {
        s32 v = t->h14 - 1;
        if (v > 0) {
            t->h14 = v;
            return;
        }
        t->h14 = 0;
        break;
    }
    case 6: {
        W *w = Task_Create(5, t->f14, 0x1000, 0xa9);
        w->w8 = t->f18;
        break;
    }
    case 7:
        return;
    case 8: {
        u32 f1 = (o->hda & 0x100) != 0;
        u32 b = t->b14;
        if (b != 0 && f1) break;
        if (b == 0 && !f1) break;
        o->hda &= ~0x100;
        o->hda |= (t->b14 != 0) ? 0x100 : 0;
        t->b10 = 0;
        t->h14 = UnitActor_GetAnimationId(o);
        t->b11 = UnitActor_GetDirection(o);
        t->h12 = 1;
        t->h12 |= (UnitActor_IsAnimationLooping(o) != 0) ? 4 : 0;
        t->h12 |= (UnitActor_IsAnimationPaused(o) != 0) ? 2 : 0;
        return;
    }
    case 9:
        if (t->h14 != 0) {
            t->h14 = t->h14 - 1;
            return;
        }
        Sound_PlayBattleEffect(t->h16_);
        break;
    case 10:
        if (t->b14 != 0) {
            Task_Pause(*(u32 *)(Battle_GetContext() + 0xc90c));
        } else {
            Task_Resume(*(u32 *)(Battle_GetContext() + 0xc90c));
        }
        break;
    case 11:
        UnitActor_SetPaletteUpdatesEnabled(o, t->b14);
        break;
    case 15: {
        u32 r7 = (u16)(o->hec >> 1);
        if (r7 != 0) {
            UnitActor_ResetPaletteBuffer(o);
            Palette_AddTint(o->we4, o->we4, t->h1c, t->f14 >> 12, r7);
            UnitActor_BindPaletteOverride(o);
        }
        if (t->f18 == 0) break;
        if (t->f14 <= 0) break;
        t->f14 = t->f14 - t->f18;
        if (t->f14 < 0) t->f14 = 0;
        return;
    }
    default:
        return;
    }
    o->list = List_Remove(o->list, t);
    t->h12 = 0;
    t = o->list;
cond:
    if (t != 0) goto body;
}
