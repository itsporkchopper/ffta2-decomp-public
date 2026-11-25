#include "types.h"

typedef struct { u8 pad[4]; u16 h4; u8 pad6[4]; u16 h0a; u8 pad2[0x2c]; } It;
typedef struct {
    u8 pad[0x10]; u32 f10; u32 f14; u16 h18; u8 b1a : 4; u8 b1a_4 : 1; u8 b1a_r : 3; u8 b1b : 4; u8 b1b_4 : 2; u8 b1b_6 : 1; u8 b1b_7 : 1;
    u8 pad2[0x44];
    It it[1];
} E;
typedef struct {
    u8 pad[0x2c]; u16 h2c; u8 pad2[6]; u8 b34; u8 pad3[3]; u32 f38;
} F;
typedef struct {
    u8 pad[8]; u8 *f08; F *f0c; u32 f10; u32 f14; u32 f18; u8 pad2[4]; u16 h20; s8 b22; s8 b23; s16 h24; u8 pad3[2]; u32 f28;
} O;
typedef struct { u8 pad[0x16]; u8 pad16a : 4; u8 f16_4 : 1; } R;
typedef struct { u8 pad[8]; u16 h8; u16 ha; } V;

extern u32 Battle_GetUnitBySlotIndex(u32 v);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern E *BattleVisual_FindUnitLink(F *f, u32 id, s32 n);
extern E *func_0207b9a8(F *f);
extern u32 BattleVisual_GetEffectiveAbilityId(F *f);
extern R *func_020cb14c(u32 v);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern void BattleVisual_CreateTrackedUnitEffect(O *o, u32 id);
extern s32 func_0207dac8(void *it, s32 n);
extern void BattleVisual_QueueUnitValueIndicators(u32 a, void *b, u32 c);
extern s32 BattleVisual_ApplyUnitVisualStateRecord(u32 a, u32 b, u32 c, void *d, u32 e, void *f, u32 g, u32 h);
extern s32 func_02046fd8(u32 v);
extern void UnitActor_QueueFadeByUnit(u32 a, u32 b, u32 c);
extern void func_0206ee28(u32 a, u32 b);
extern void BattleVisual_StartItemEffectSequence(O *o, u32 a, u32 b, void *it);
extern V *BattleVisual_FindItemEffectResourceEntry(u32 a, u8 *b);
extern void Sound_PlayBattleEffect(u32 v);
extern void func_0206e334(u32 id);
extern void func_0206e20c(u32 id);
extern void UnitActor_QueueSoundEffectByUnit(u32 id, u32 a, u32 b);
extern void UnitActor_QueueDisplacementByUnit(u32 id, s32 a, s32 b, s32 c);
extern u32 *Mem_AllocHeap5Tail(u32 n);
extern void UnitActor_QueueDisplacementCallbackByUnit(u32 id, s32 a, s32 b, void *fn, void *arg);
extern void BattleVisual_ApplyDisplacementStepVisuals();
extern void func_0206ca10(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern void UnitActor_QueueAnimationWaitByUnit(u32 id);
extern void BattleVisual_QueueActorRenderCopyTransition(O *o, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void UnitActor_QueueAnimationByUnit(u32 id, u32 a, u32 b, u32 c, u32 d);
extern s32 func_0207da14(E *e);
extern void func_0206e668(u32 id, s32 b);
extern s32 func_0207da88(E *e);
extern void func_02021c9c(u32 v);
extern void func_0206deec(u32 a, s16 *b);
extern void Battle_StartFourPointCameraMove(s32 a, s32 b, u32 c);

static inline s32 lt255(u32 v) { return v < 0xff; }
static inline s32 tst400(u32 h) { return (Unit_GetProperty(h, 8) & 0x400) != 0; }

#pragma opt_loop_invariants off
#pragma opt_propagation off
s32 BattleVisual_PresentUnitActionStep(O *o, u32 id, u32 a, u32 b) {
    s32 arr[2];
    struct { u32 p0; u32 p1; } buf;
    s16 xy[4];
    s32 k;
    s32 s30;
    R *s2c;
    u32 s28;
    u8 s24;
    E *e;
    It *it1c;
    s32 flag18;
    s32 ret = -1;
    s32 r5;
    u32 h;
    u32 r7;
    It *it;
    u32 r9;
    u32 r11;

    if (id == 0) goto tail;
    h = Battle_GetUnitBySlotIndex(id);
    MI_CpuFill8(&buf, 0, 8);
    o->h24 = o->h24 + 1;
    e = BattleVisual_FindUnitLink(o->f0c, h, b);
    r7 = 0;
    if (e == 0) {
        if (!(o->f0c->h2c & 8)) return -1;
        e = func_0207b9a8(o->f0c);
        r7 = 1;
    }
    r11 = BattleVisual_GetEffectiveAbilityId(o->f0c);
    if (o->f0c->f38 == e->f10) o->f28 |= 0x10;
    if (!(e->b1a > o->b22)) goto after;
    s2c = func_020cb14c(r11);
    if (o->f0c->f38 != 0) s28 = Unit_GetProperty(o->f0c->f38, 2) & 0xff;
    s24 = Unit_GetProperty(h, 2);
    it = &e->it[o->b22];
    flag18 = e->b1a - 1 >= o->b22 ? 0 : (flag18 = 0, 1);
    r9 = it->h0a;
    it1c = it;
    switch (r9 < 0xff) { case 0: flag18 = 0; }
    if (e->b1b_6) {
        BattleVisual_CreateTrackedUnitEffect(o, h);
        s30 = 1;
        arr[0] = 1;
        k = 0;
        goto kcond;
    }
    {
        s32 rv = func_0207dac8(it, 1);
        k = 0;
        s30 = 1;
        if (rv != 0 && rv == 1) {
            arr[0] = 1;
            arr[1] = k;
        } else {
            arr[0] = 0;
            arr[1] = 1;
        }
    }
    goto kcond;
kbody:
    switch (arr[k]) {
    case 0:
        r5 = 0;
        goto c0;
    b0:
        if (!((o->f28 << 23) >> 31)) BattleVisual_QueueUnitValueIndicators(h, it, o->f0c->f38);
        if (BattleVisual_ApplyUnitVisualStateRecord(o->f14, h, o->f0c->f38, it, 0, &buf, o->f18, r9) != 0) r9 = 0xff;
        if (it->h4 & 0x4000) {
            if (r7 == 0 || func_02046fd8(r11) != 0) {
                if (!((o->f28 << 22) >> 31)) {
                    if (!tst400(h)) UnitActor_QueueFadeByUnit(h, 0x10, 1);
                }
            }
        }
        if (it->h4 & 0x2000) func_0206ee28(h, 3);
        if (it->h4 & 0x4002) {
            if (r7 == 0) BattleVisual_StartItemEffectSequence(o, s28, s24, it);
            ret = 0x12;
        } else if (it->h4 & 0x80) {
            V *v = BattleVisual_FindItemEffectResourceEntry(o->h20, o->f08 + 0xc);
            if (v != 0 && s2c->f16_4) Sound_PlayBattleEffect(v->ha);
            ret = 0x20;
        } else if (it->h4 & 4) {
            ret = 0x50;
        }
        r5++;
        it++;
    c0:
        if (r5 < 1) goto b0;
        func_0206e334(h);
        if (buf.p1 != 0) func_0206e20c(h);
        if (buf.p0 != 0) UnitActor_QueueSoundEffectByUnit(h, 0x4f, 0x18);
        break;
    case 1:
        if (it1c->h4 & 0x400) {
            if (*(s16 *)((u8 *)e + 0x100 + 0x4e) <= 0) {
                UnitActor_QueueDisplacementByUnit(h, *(s8 *)((u8 *)e + 0x100 + 0x74), *(s8 *)((u8 *)e + 0x100 + 0x75), *(s16 *)((u8 *)e + 0x100 + 0x4e));
            } else {
                u32 *q = Mem_AllocHeap5Tail(0xc);
                q[0] = (u32)o;
                q[1] = (u32)((u8 *)e + 0x140);
                q[2] = (u32)e;
                UnitActor_QueueDisplacementCallbackByUnit(h, *(s8 *)((u8 *)e + 0x100 + 0x74), *(s8 *)((u8 *)e + 0x100 + 0x75), BattleVisual_ApplyDisplacementStepVisuals, q);
                flag18 = 0;
            }
        } else {
            func_0206ca10(o->f0c->f38, h, e->f14, e->b1b, r9, r7, 0);
            switch (r9 < 0xff) { default: if (r7 != 0) o->f28 |= 0x10; case 0: break; }
        }
        break;
    }
    k++;
kcond:
    if (k <= s30) goto kbody;
    {
        u32 over;
        over = 0;
        if (it >= &e->it[e->b1a]) over = 1;
        if (e->f14 != 0) {
            if (over || e->b1b_6) {
                UnitActor_QueueAnimationWaitByUnit(h);
                BattleVisual_QueueActorRenderCopyTransition(o, o->f0c->f38, e->f14, h, 0, o->f0c->b34);
            }
        }
    }
    if (flag18 != 0) {
        switch (e->h18 < 0xff) {
        default:
            UnitActor_QueueAnimationWaitByUnit(h);
            UnitActor_QueueAnimationByUnit(h, e->h18, 0xff, 2, 1);
            break;
        case 0:
            UnitActor_QueueAnimationWaitByUnit(h);
        }
    }
    o->b23 = o->b23 + 1;
after:
    if (r11 < 0x289 || r11 > 0x289 + 0xc) ret = -1;
tail:
    if (a != 0) {
        u32 h2 = Battle_GetUnitBySlotIndex(a);
        E *e2 = BattleVisual_FindUnitLink(o->f0c, h2, b + 1);
        if (e2 == 0) return -1;
        if (func_0207da14(e2) == 0) {
            switch (e2->it[0].h0a < 0xff) { default: func_0206e668(h2, e2->it[0].h0a); case 0: break; }
        }
        if ((o->f28 << 24) >> 31) {
            if (e2->f14 != 0) {
                F *f = o->f0c;
                BattleVisual_QueueActorRenderCopyTransition(o, f->f38, e2->f14, h2, 1, f->b34);
            }
            if (func_0207da88(e2) != 0) func_02021c9c(Unit_GetProperty(e2->f10, 2) & 0xff);
            if (o->b22 == 0) {
                if (e2->b1a_4) {
                    func_0206deec(o->f0c->f38, xy);
                    Battle_StartFourPointCameraMove(xy[0] - 0x80, xy[1] - 0x78, 0x10);
                }
            }
        }
    }
    return ret;
}
