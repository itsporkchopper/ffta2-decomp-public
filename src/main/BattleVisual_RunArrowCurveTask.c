#include "types.h"

typedef struct { float x, y, z, w; } V4;
typedef struct { s32 x, y, z; } I3;
typedef struct { u8 pad[0x3c]; float f3c; float f40; } Pd;
typedef struct { u8 pad[0x1b]; u8 b1b : 4; u8 pad1b : 4; u8 pad2[0x4e]; u16 h6a; } Ent;
typedef struct { u8 pad[0xc]; u32 f0c; u8 pad2[2]; } Dummy;
typedef struct { u8 pad[0x10]; u32 f10; u8 pad2[0x5a]; u16 h6a; } Q;
typedef struct { u8 pad[0x12]; u16 h12_0 : 3; u16 h12_3 : 5; u8 pad2[0x18]; u16 h2c; u16 h2e; } Fc;
typedef struct { u8 pad[8]; u8 *f08; Fc *f0c; Pd *f10; u8 *f14; u8 pad2[0x10]; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 brest : 28; } O6;
typedef struct { u8 pad[8]; O6 *f08; void (*f0c)(s32); } O;
typedef struct { u8 pad[8]; u16 h8; } Vv;

extern V4 Curve_EvaluatePointF32(void *obj, s32 mode, float t);
extern I3 *func_020eca98(I3 *a, I3 *b);
extern s32 func_020ecb28(s32 a, s32 b);
extern void Battle_ClearArrowCardInstances(void);
extern void func_0206dc48(s32 a, s32 b, s32 c, u32 d, u32 e, u32 f);
extern Ent *func_0207b998(Fc *f);
extern Ent *func_0207b9b0(Fc *f);
extern u32 UnitActor_FindByUnit(void *a, u32 b);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern void BattleVisual_PresentUnitActionStep(O6 *o, u32 id, u32 a, u32 b);
extern void UnitActor_QueueAnimationByUnit(u32 id, u32 a, u32 b, u32 c, u32 d);
extern void func_02021c9c(u32 v);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *a, u32 b);
extern u32 func_0205913c(void *a, u32 b);
extern s32 Array_ContainsS16(void *a, u32 b, u32 c);
extern Vv *BattleVisual_FindItemEffectResourceEntry(u32 a, u8 *b);
extern void Sound_PlayBattleEffect(u32 v);
extern void UnitActor_QueueAnimationWaitByUnit(u32 id);
extern s32 UnitActor_IsAnimationFinished(u32 a);

static inline s32 fxr(float *p) {
    float v;
    if (*p > 0.0f) v = 0.5f + 4096.0f * *p;
    else v = 4096.0f * *p - 0.5f;
    return (s32)v;
}


static inline void conv3(I3 *d, V4 *v) {
    s32 z = fxr(&v->z);
    s32 y = fxr(&v->y);
    d->x = fxr(&v->x);
    d->y = y;
    d->z = z;
}

#pragma opt_propagation off
void BattleVisual_RunArrowCurveTask(O *o) {
    V4 vb, va;
    I3 ia, ib;
    V4 sb, sa;
    u8 buf[0x20];
    O6 *s;
    float t;
    s32 sp8;
    s32 r8;
    Ent *e;
    u32 r8h;
    s32 r11;
    s32 i;
    s32 iy;
    u32 id;
    s32 ly, lz;
    s32 iz;

    s = o->f08;
    if (s->b0) o->f0c(3);
    va = Curve_EvaluatePointF32(s->f10, 3, 0.0f);
    vb = Curve_EvaluatePointF32(s->f10, 3, s->f10->f40);
    sb.x = 100.0f * vb.x;
    sb.y = 100.0f * vb.y;
    sb.z = 100.0f * vb.z;
    sa.x = 100.0f * va.x;
    sa.y = 100.0f * va.y;
    sa.z = 100.0f * va.z;
    conv3(&ia, &sa);
    conv3(&ib, &sb);
    r8 = (s32)func_020eca98(&ia, &ib);
    t = 0.0f;
    goto cond;
body:
    vb = Curve_EvaluatePointF32(s->f10, 3, t);
    conv3(&ia, &va);
    conv3(&ib, &vb);
    if (0.0f != t) {
        sp8 = (s32)func_020eca98(&ia, &ib);
        r8 = func_020ecb28(r8, sp8);
    }
    Battle_ClearArrowCardInstances();
    func_0206dc48((s16)(s32)(100.0f * vb.x), (s16)(s32)(100.0f * vb.y), (s16)(s32)(100.0f * vb.z), 0x1f, 0, r8);
    o->f0c(1);
    va = vb;
    t = t + s->f10->f40;
cond:
    if (t < s->f10->f3c) goto body;
    e = func_0207b998(s->f0c);
    if (s->f0c->h2c & 2) {
        if (!s->b3) {
            r8h = UnitActor_FindByUnit(s->f14 + 0x1b8 + 0x9c00, *(u32 *)((u8 *)e + 0x10));
            {
                Ent *e2 = func_0207b9b0(s->f0c);
                s->b3 = 1;
                *(u32 *)((u8 *)s + 0x10) = (u32)e2 + 0x1c;
                BattleVisual_PresentUnitActionStep(s, 0, Unit_GetProperty(*(u32 *)((u8 *)e2 + 0x10), 2) & 0xff, 0);
            }
            UnitActor_QueueAnimationByUnit(*(u32 *)((u8 *)e + 0x10), e->h6a, e->b1b, 0, 0);
            Battle_ClearArrowCardInstances();
            func_02021c9c(Unit_GetProperty(*(u32 *)((u8 *)e + 0x10), 2) & 0xff);
            do {
                o->f0c(1);
            } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, *(u32 *)((u8 *)e + 0x10)) == 0);
            {
                for (;;) {
                    if (Array_ContainsS16(buf, func_0205913c(buf, r8h), 0) != 0) {
                        Vv *v = BattleVisual_FindItemEffectResourceEntry(s->f0c->h2e, s->f08 + 0xc);
                        if (s->f0c->h12_3 == 0 && v != 0) Sound_PlayBattleEffect(v->h8);
                        UnitActor_QueueAnimationWaitByUnit(*(u32 *)((u8 *)e + 0x10));
                        break;
                    }
                    o->f0c(1);
                    if (UnitActor_IsAnimationFinished(r8h) != 0) break;
                }
            }
            s->b0 = 0;
            BattleVisual_RunArrowCurveTask(o);
            return;
        }
        e = func_0207b9b0(s->f0c);
    }
    if (*(u32 *)((u8 *)e + 0x10) != 0) {
        id = Unit_GetProperty(*(u32 *)((u8 *)e + 0x10), 2) & 0xff;
        BattleVisual_PresentUnitActionStep(s, id, 0, 0);
        Battle_ClearArrowCardInstances();
    } else {
        r11 = (r8 - sp8 >= 0) ? -1 : 1;
        Sound_PlayBattleEffect(0x20);
        i = 0;
        goto c2;
    b2:
        Battle_ClearArrowCardInstances();
        func_0206dc48((s16)(s32)(100.0f * vb.x), (s16)(s32)(100.0f * vb.y), (s16)(s32)(100.0f * vb.z), 0x1f, 0, r8 & 0xff);
        o->f0c(1);
        r8 = r8 + r11;
        if (r8 < 0) r8 = 15;
        if (r8 > 15) r8 = 0;
        i++;
    c2:
        if (i < 0xc) goto b2;
    }
    Battle_ClearArrowCardInstances();
    s->b2 = 0;
}
