#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u8 pad2[1]; u8 fd; u8 pad3[2]; u8 e0[0x16]; u8 e1[0x16]; u8 e2[0x16]; u32 f54; s16 f58; s16 f5a; s16 f5c; u16 f5e; } O;
typedef struct { u32 pad; u32 pad2; O *o; } S;
extern void UnitActor_GetWorldPositionByUnit(u32 a, s16 *b, s16 *c, s16 *d);
extern void UnitActor_SetWorldPositionByUnit(u32 a, s32 b, s32 c, s32 d);
extern s32 FX_Sqrt(s32 a);
extern s32 _s32_div_f(s32 a, s32 b);
extern void LineStepper_Init(void *p, s32 a, s32 b, s32 c, s32 d);
extern void LineStepper_Step(void *p);
extern s32 LineStepper_IsDone(void *p);
extern void EventScript_FinalizeTaskContext(S *s);
void EventScript_UpdateUnitPositionTask(S *s)
{
    O *o = s->o;
    s16 x, y, z;
    if (o == 0) return;
    switch (o->fd) {
    case 0: {
        s16 tx, ty, tz;
        s16 d;
        UnitActor_GetWorldPositionByUnit(o->f8, &x, &y, &z);
        tx = x + o->f58;
        ty = y + o->f5a;
        tz = z + o->f5c;
        if (o->f54 == 0) {
            d = o->f5e;
        } else {
            s32 dist = FX_Sqrt(((tx - x) * (tx - x) + (ty - y) * (ty - y) + (tz - z) * (tz - z)) << 12);
            d = _s32_div_f(dist / 4096, o->f5e);
        }
        LineStepper_Init(o->e0, x, 0, tx, d);
        LineStepper_Init(o->e1, y, 0, ty, d);
        LineStepper_Init(o->e2, z, 0, tz, d);
        o->fd = 1;
        break;
    }
    case 1:
        LineStepper_Step(o->e0);
        LineStepper_Step(o->e1);
        LineStepper_Step(o->e2);
        UnitActor_SetWorldPositionByUnit(o->f8, *(s16 *)o->e0, *(s16 *)o->e1, *(s16 *)o->e2);
        if (LineStepper_IsDone(o->e0) == 0) return;
        if (LineStepper_IsDone(o->e1) == 0) return;
        if (LineStepper_IsDone(o->e2) != 0) o->fd = 2;
        break;
    case 2:
        EventScript_FinalizeTaskContext(s);
        break;
    }
}
