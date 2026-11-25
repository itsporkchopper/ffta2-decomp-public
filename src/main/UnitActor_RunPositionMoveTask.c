#include "types.h"
typedef struct { s32 x, y, z; } V;
typedef struct { float a, b, c, d; } F4;
extern void *UnitActor_GetUnit(void *o);
extern u32 Unit_GetBattleSlotProperty(void *o, s32 n);
extern void UnitActor_SetAnimationPaused(void *o, s32 v);
extern void UnitActor_SetAnimationFrame(void *o, u32 v);
extern s32 VEC_Distance(V *a, V *b);
extern void VEC_Subtract(V *a, V *b, V *out);
extern void VEC_Normalize(V *a, V *out);
extern void VEC_MultAdd(s32 t, V *dir, V *base, V *out);
extern s32 func_02042924(s32 x, s32 y, u32 t);
extern s32 func_020429d8(s32 a, s32 b, s32 c, s32 d, u32 t);
extern BOOL Vector_TestEndpointDiameterDiskXZ(V *a, V *b, V *c);
extern s32 Vector_GetRemainingDistancePhaseXZ(s32 ang, V *a, V *b);
extern s32 FX_Div(s32 a, s32 b);
extern void Curve_EvaluatePointF32(F4 *out, F4 *p, s32 n, float t);
extern void Mem_Free(void *o);
extern BOOL UnitActor_IsWaitingForTask(void *o);
extern void *List_Remove(void *a, void *b);

typedef struct {
    u8 p0[0x30]; s16 x; s16 z; s16 y; u8 p1[0xc4 - 0x36]; struct { u8 p[0x12]; u16 f12; } *fc4;
} Obj;
typedef struct { s16 x, y; s32 step; s32 mode; Obj *obj; } St;
typedef struct { u8 p[0xc]; void (*yield)(s32); } Ctx;

static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }

typedef struct {
    F4 out;
    V v40, v4c, v58, v64, v70, v7c, v88, v94, va0;
    float p[12];
} W;

#pragma opt_common_subs off
void UnitActor_RunPositionMoveTask(Ctx *c)
{
    St *s = *(St **)((u8 *)c + 8);
    u32 t;
    W w;
    s32 dist, mul, ang0, n, flag;
    s32 x18, y14;
    s32 q;
    s32 qprev;
    s32 idx, tt;
    Obj *o;

    t = Unit_GetBattleSlotProperty(UnitActor_GetUnit(s->obj), 0x45);
    UnitActor_SetAnimationPaused(s->obj, 1);
    UnitActor_SetAnimationFrame(s->obj, 0);
    w.v94.x = s->obj->x << 12;
    w.v94.z = s->obj->y << 12;
    w.v88.x = s->x << 12;
    w.v88.z = s->y << 12;
    w.v88.y = 0;
    w.v94.y = 0;
    ang0 = VEC_Distance(&w.v94, &w.v88);
    VEC_Subtract(&w.v88, &w.v94, &w.v70);
    VEC_Normalize(&w.v70, &w.v7c);
    idx = 0;
    qprev = -1;
    flag = 0;
    tt = 0;
    for (;;) {
        if (tt > 0x1000) tt = 0x1000;
        VEC_MultAdd(tt, &w.v70, &w.v94, &w.va0);
        s->obj->x = w.va0.x >> 12;
        s->obj->z = func_02042924(s->obj->x, s->obj->y, t);
        s->obj->y = w.va0.z >> 12;
        if (flag == 0) {
            VEC_MultAdd(0x10000, &w.v7c, &w.va0, &w.v64);
            if (Vector_TestEndpointDiameterDiskXZ(&w.v94, &w.v88, &w.v64) == 0) w.v64 = w.v88;
            q = Vector_GetRemainingDistancePhaseXZ(ang0, &w.v94, &w.va0);
            if (qprev != q) idx = (idx + 1) & 3;
            x18 = w.v64.x >> 12;
            y14 = w.v64.z >> 12;
            func_02042924((s16)x18, (s16)y14, t);
            switch (s->mode) {
            case 1:
                o = s->obj;
                if (func_020429d8((s16)x18, (s16)y14, o->x, o->y, t) == 0) {
                    s32 xs;
                    VEC_MultAdd(0x20000, &w.v7c, &w.va0, &w.v64);
                    if (Vector_TestEndpointDiameterDiskXZ(&w.v94, &w.v88, &w.v64) == 0) w.v64 = w.v88;
                    w.v4c = w.va0; w.v4c.y = 0;
                    w.v40 = w.v64; w.v40.y = 0;
                    dist = VEC_Distance(&w.v4c, &w.v40);
                    flag = 1;
                    n = 3;
                    mul = 0x2000;
                    w.p[0] = (float)s->obj->x / 100.0f;
                    w.p[1] = (float)s->obj->z / 100.0f;
                    w.p[2] = (float)s->obj->z / 100.0f;
                    xs = w.v64.x;
                    w.p[8] = (float)xs / 4096.0f / 100.0f;
                    w.p[9] = (float)func_02042924((xs << 4) >> 16, (w.v64.z << 4) >> 16, t) / 100.0f;
                    w.p[10] = (float)w.v64.z / 4096.0f / 100.0f;
                    w.p[4] = (w.p[8] - w.p[0]) / 2.0f;
                    w.p[6] = (w.p[10] - w.p[2]) / 2.0f;
                    if (w.p[9] > w.p[1]) w.p[5] = 0.16f + w.p[9]; else w.p[5] = 0.16f + w.p[1];
                    if (qprev == q) idx++;
                    if ((idx & 1) == 0) idx++;
                    idx &= 3;
                }
                break;
            case 2:
                o = s->obj;
                if (func_020429d8((s16)x18, (s16)y14, o->x, o->y, t) == 0) {
                    s32 xs;
                    VEC_MultAdd(0x20000, &w.v7c, &w.va0, &w.v64);
                    if (Vector_TestEndpointDiameterDiskXZ(&w.v94, &w.v88, &w.v64) == 0) w.v64 = w.v88;
                    w.v4c = w.va0; w.v4c.y = 0;
                    w.v40 = w.v64; w.v40.y = 0;
                    dist = VEC_Distance(&w.v4c, &w.v40);
                    flag = 1;
                    n = 2;
                    mul = 0x1000;
                    w.p[0] = (float)s->obj->x / 100.0f;
                    w.p[1] = (float)s->obj->z / 100.0f;
                    w.p[2] = (float)s->obj->z / 100.0f;
                    xs = w.v64.x;
                    w.p[4] = (float)xs / 4096.0f / 100.0f;
                    w.p[5] = (float)func_02042924((xs << 4) >> 16, (w.v64.z << 4) >> 16, t) / 100.0f;
                    w.p[6] = (float)w.v64.z / 4096.0f / 100.0f;
                    if (qprev == q) idx++;
                    if ((idx & 1) == 0) idx++;
                    idx &= 3;
                }
                break;
            default:
                break;
            }
            qprev = q;
        }
        UnitActor_SetAnimationFrame(s->obj, (u16)(s16)idx);
        if (flag != 0) {
            if (Vector_TestEndpointDiameterDiskXZ(&w.v4c, &w.v40, &w.va0) == 0) {
                flag = 0;
                idx++;
            } else {
                s32 d;
                w.v58 = w.va0; w.v58.y = 0;
                d = VEC_Distance(&w.v58, &w.v4c);
                d = FX_Div(d, dist);
                Curve_EvaluatePointF32(&w.out, (F4 *)w.p, n, (float)fxm(d, mul) / 4096.0f);
                s->obj->z = (s16)(s32)(100.0f * w.out.b);
            }
        }
        c->yield(1);
        if (tt < 0x1000) { tt += s->step; continue; }
        break;
    }
    UnitActor_SetAnimationFrame(s->obj, 0);
    o = s->obj;
    Mem_Free(s);
    for (;;) {
        if (UnitActor_IsWaitingForTask(o) != 0) break;
        c->yield(1);
    }
    o->fc4->f12 = 0;
    o->fc4 = List_Remove(o->fc4, o->fc4);
}
